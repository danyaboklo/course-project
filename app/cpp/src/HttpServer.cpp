#include "HttpServer.hpp"

#include <algorithm>
#include <charconv>
#include <cctype>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <sstream>
#include <string_view>
#include <system_error>
#include <utility>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <signal.h>
#endif

namespace geneapp
{
namespace
{
#ifdef _WIN32
using Socket = SOCKET;
constexpr Socket InvalidSocket = INVALID_SOCKET;
void Close(Socket socket) { closesocket(socket); }
struct Network
{
    Network() { WSADATA data{}; if (WSAStartup(MAKEWORD(2, 2), &data) != 0) throw std::runtime_error("Winsock initialization failed"); }
    ~Network() { WSACleanup(); }
};
#else
using Socket = int;
constexpr Socket InvalidSocket = -1;
void Close(Socket socket) { close(socket); }
struct Network { Network() { signal(SIGPIPE, SIG_IGN); } };
#endif
struct Connection
{
    Socket socket;
    explicit Connection(Socket fd) : socket(fd) {}
    ~Connection() { if (socket != InvalidSocket) Close(socket); }
    Connection(const Connection&) = delete;
    Connection& operator=(const Connection&) = delete;
};
struct Request
{
    std::string method, path, body;
    std::map<std::string, std::string> headers;
};
struct Response
{
    int status = 200;
    std::string mime = "application/json; charset=utf-8";
    std::string body;
};
Response Error(int status, const std::string& message)
{
    return {status, "application/json; charset=utf-8", Json(Json::Object{{"error", message}}).Dump()};
}
std::string Lower(std::string value)
{
    std::ranges::transform(value, value.begin(), [](unsigned char c) { return char(std::tolower(c)); });
    return value;
}
std::string Trim(std::string value)
{
    const auto first = value.find_first_not_of(" \t\r");
    if (first == std::string::npos) return {};
    return value.substr(first, value.find_last_not_of(" \t\r") - first + 1);
}
void Timeout(Socket fd)
{
#ifdef _WIN32
    const DWORD timeout = 3000;
    setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char*>(&timeout), sizeof(timeout));
    setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, reinterpret_cast<const char*>(&timeout), sizeof(timeout));
#else
    const timeval timeout{3, 0};
    setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
#endif
}
Request ReadRequest(Socket fd)
{
    constexpr std::size_t MaxHeader = 16384, MaxBody = 4 * 1024 * 1024;
    std::string raw;
    char buffer[8192];
    std::size_t pos;
    while ((pos = raw.find("\r\n\r\n")) == std::string::npos)
    {
        const int n = static_cast<int>(recv(fd, buffer, sizeof(buffer), 0));
        if (n <= 0) throw std::invalid_argument("Incomplete request");
        raw.append(buffer, n);
        if (raw.size() > MaxHeader && raw.find("\r\n\r\n") == std::string::npos) throw std::invalid_argument("Header too large");
    }
    if (pos > MaxHeader) throw std::invalid_argument("Header too large");
    std::istringstream lines(raw.substr(0, pos));
    std::string line, version;
    Request request;
    std::getline(lines, line);
    std::istringstream start(line);
    if (!(start >> request.method >> request.path >> version) || version != "HTTP/1.1")
        throw std::invalid_argument("Invalid HTTP request line");
    while (std::getline(lines, line))
    {
        const auto colon = line.find(':');
        if (colon == std::string::npos) throw std::invalid_argument("Invalid HTTP header");
        std::string key = Lower(Trim(line.substr(0, colon)));
        if (!request.headers.emplace(key, Trim(line.substr(colon + 1))).second) throw std::invalid_argument("Duplicate HTTP header");
    }
    if (request.headers.contains("transfer-encoding")) throw std::invalid_argument("Unsupported transfer encoding");
    std::size_t length = 0;
    if (const auto it = request.headers.find("content-length"); it != request.headers.end())
    {
        const auto& s = it->second;
        const auto parsed = std::from_chars(s.data(), s.data() + s.size(), length);
        if (parsed.ec != std::errc{} || parsed.ptr != s.data() + s.size() || length > MaxBody)
            throw std::invalid_argument("Invalid content length");
    }
    request.body = raw.substr(pos + 4);
    while (request.body.size() < length)
    {
        const int n = static_cast<int>(recv(fd, buffer, static_cast<int>(std::min(sizeof(buffer), length - request.body.size())), 0));
        if (n <= 0) throw std::invalid_argument("Incomplete request body");
        request.body.append(buffer, n);
    }
    request.body.resize(length);
    return request;
}
void SendAll(Socket fd, std::string_view text)
{
    while (!text.empty())
    {
        const int n = static_cast<int>(send(fd, text.data(), static_cast<int>(std::min(text.size(), std::size_t{65536})), 0));
        if (n <= 0) return;
        text.remove_prefix(n);
    }
}
void SendResponse(Socket fd, const Response& r)
{
    const char* reason = r.status == 200 ? "OK" : r.status == 400 ? "Bad Request" : r.status == 403 ? "Forbidden" :
        r.status == 404 ? "Not Found" : r.status == 405 ? "Method Not Allowed" : r.status == 422 ? "Unprocessable Entity" : "Internal Server Error";
    SendAll(fd, "HTTP/1.1 " + std::to_string(r.status) + " " + reason + "\r\nContent-Type: " + r.mime +
        "\r\nContent-Length: " + std::to_string(r.body.size()) +
        "\r\nConnection: close\r\nCache-Control: no-store\r\nX-Content-Type-Options: nosniff\r\nReferrer-Policy: no-referrer\r\nX-Frame-Options: DENY\r\n\r\n");
    SendAll(fd, r.body);
}
Response Route(Application& app, const Request& req, const std::filesystem::path& webRoot, const std::string& address)
{
    const auto host = req.headers.find("host");
    if (host == req.headers.end() || host->second != address) return Error(403, "Invalid host");
    if (req.method == "GET")
    {
        if (req.path == "/api/storage" || req.path == "/api/health")
        {
            if (!req.headers.contains("x-geneapp")) return Error(403, "Missing application header");
            return {200, "application/json; charset=utf-8", req.path == "/api/storage" ? app.Data().Dump() : "{\"ok\":true}"};
        }
        const std::map<std::string, std::pair<std::string, std::string>> assets{
            {"/", {"index.html", "text/html; charset=utf-8"}},
            {"/styles.css", {"styles.css", "text/css; charset=utf-8"}},
            {"/icons.js", {"icons.js", "application/javascript; charset=utf-8"}},
            {"/app.js", {"app.js", "application/javascript; charset=utf-8"}},
            {"/bridge.js", {"bridge.js", "application/javascript; charset=utf-8"}},
            {"/favicon.svg", {"favicon.svg", "image/svg+xml"}}};
        const auto file = assets.find(req.path);
        if (file == assets.end()) return Error(404, "Not found");
        std::ifstream input(webRoot / file->second.first, std::ios::binary);
        if (!input) return Error(404, "Missing application asset");
        return {200, file->second.second, std::string((std::istreambuf_iterator<char>(input)), {})};
    }
    if (req.method != "POST") return Error(405, "Method not allowed");
    const auto origin = req.headers.find("origin"), type = req.headers.find("content-type");
    if (origin == req.headers.end() || origin->second != "http://" + address ||
        type == req.headers.end() || !type->second.starts_with("application/json") ||
        !req.headers.contains("x-geneapp")) return Error(403, "Invalid request origin or format");
    const auto body = Json::Parse(req.body);
    Json output;
    if (req.path == "/api/storage") output = app.WriteStorage(body);
    else if (req.path == "/api/analyze") output = app.Analyze(body);
    else if (req.path == "/api/project/check") output = app.CheckProject(body);
    else return Error(404, "Unknown API route");
    return {200, "application/json; charset=utf-8", output.Dump()};
}
}
void Serve(Application& app, const std::filesystem::path& webRoot, unsigned short port)
{
    Network network;
    Connection listener(::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP));
    if (listener.socket == InvalidSocket) throw std::runtime_error("Cannot create socket");
#ifdef _WIN32
    const BOOL exclusive = TRUE;
    setsockopt(listener.socket, SOL_SOCKET, SO_EXCLUSIVEADDRUSE, reinterpret_cast<const char*>(&exclusive), sizeof(exclusive));
#else
    const int reuse = 1;
    setsockopt(listener.socket, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
#endif
    sockaddr_in endpoint{};
    endpoint.sin_family = AF_INET;
    endpoint.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    endpoint.sin_port = htons(port);
    if (::bind(listener.socket, reinterpret_cast<const sockaddr*>(&endpoint), sizeof(endpoint)) != 0 ||
        ::listen(listener.socket, 16) != 0) throw std::runtime_error("Cannot listen: port may already be in use");
    const auto address = "127.0.0.1:" + std::to_string(port);
    std::cout << "READY http://" << address << "/" << std::endl;
    for (;;)
    {
        Connection client(accept(listener.socket, nullptr, nullptr));
        if (client.socket == InvalidSocket) continue;
        Timeout(client.socket);
        try { SendResponse(client.socket, Route(app, ReadRequest(client.socket), webRoot, address)); }
        catch (const GeneticRuleError& e) { SendResponse(client.socket, Error(422, e.what())); }
        catch (const std::invalid_argument& e) { SendResponse(client.socket, Error(400, e.what())); }
        catch (const std::bad_variant_access&) { SendResponse(client.socket, Error(400, "Unexpected JSON field type")); }
        catch (const std::exception& e)
        {
            std::cerr << e.what() << '\n';
            SendResponse(client.socket, Error(500, "Operation failed"));
        }
    }
}
}
