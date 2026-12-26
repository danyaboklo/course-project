#include "Application.hpp"
#include "HttpServer.hpp"

#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>

namespace
{
std::filesystem::path DefaultData()
{
#ifdef _WIN32
    if (const auto* home = std::getenv("LOCALAPPDATA")) return std::filesystem::path(home) / "GeneApp" / "data.json";
#else
    if (const auto* xdg = std::getenv("XDG_DATA_HOME")) return std::filesystem::path(xdg) / "GeneApp" / "data.json";
    if (const auto* home = std::getenv("HOME")) return std::filesystem::path(home) / ".local/share/GeneApp/data.json";
#endif
    return "geneapp-data.json";
}
}
int main(int argc, char* argv[])
{
    try
    {
        auto web = std::filesystem::absolute(argv[0]).parent_path() / "web";
        auto data = DefaultData();
        unsigned short port = 8765;
        for (int i = 1; i < argc; ++i)
        {
            const std::string option = argv[i];
            if (option == "--help")
            {
                std::cout << "geneapp [--web PATH] [--data PATH] [--port 8765]\n";
                return 0;
            }
            if (i + 1 == argc) throw std::invalid_argument("Missing argument for " + option);
            const std::string value = argv[++i];
            if (option == "--web") web = std::filesystem::path(std::u8string(value.begin(), value.end()));
            else if (option == "--data") data = std::filesystem::path(std::u8string(value.begin(), value.end()));
            else if (option == "--port")
            {
                std::size_t parsed = 0;
                const auto number = std::stoul(value, &parsed);
                if (parsed != value.size() || number < 1024 || number > 65535) throw std::invalid_argument("Invalid port");
                port = static_cast<unsigned short>(number);
            }
            else throw std::invalid_argument("Unknown argument: " + option);
        }
        if (!std::filesystem::is_regular_file(web / "index.html")) throw std::runtime_error("Web assets not found. Use --web PATH.");
        geneapp::Application app(data);
        geneapp::Serve(app, web, port);
    }
    catch (const std::exception& e)
    {
        std::cerr << "GeneApp: " << e.what() << '\n';
        return 1;
    }
}
