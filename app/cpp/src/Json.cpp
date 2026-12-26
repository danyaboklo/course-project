#include "Json.hpp"
#include <charconv>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <iomanip>
#include <sstream>
#include <system_error>

namespace geneapp
{
namespace
{
[[noreturn]] void Invalid() { throw std::invalid_argument("Invalid JSON"); }
void AppendUtf8(std::string& out, std::uint32_t cp)
{
    if (cp <= 0x7f) out += char(cp);
    else if (cp <= 0x7ff) { out += char(0xc0 | (cp >> 6)); out += char(0x80 | (cp & 63)); }
    else if (cp <= 0xffff) { out += char(0xe0 | (cp >> 12)); out += char(0x80 | ((cp >> 6) & 63)); out += char(0x80 | (cp & 63)); }
    else { out += char(0xf0 | (cp >> 18)); out += char(0x80 | ((cp >> 12) & 63)); out += char(0x80 | ((cp >> 6) & 63)); out += char(0x80 | (cp & 63)); }
}
class Parser
{
public:
    explicit Parser(std::string_view text) : m_text(text) {}
    Json Parse()
    {
        const auto result = Read(0);
        Space();
        if (m_pos != m_text.size()) Invalid();
        return result;
    }
private:
    std::string_view m_text;
    std::size_t m_pos = 0;
    void Space() { while (m_pos < m_text.size() && std::string_view(" \t\r\n").find(m_text[m_pos]) != std::string_view::npos) ++m_pos; }
    char Get() { if (m_pos >= m_text.size()) Invalid(); return m_text[m_pos++]; }
    bool Take(char c) { Space(); if (m_pos < m_text.size() && m_text[m_pos] == c) { ++m_pos; return true; } return false; }
    void Expect(char c) { if (!Take(c)) Invalid(); }
    std::uint32_t Hex()
    {
        std::uint32_t value = 0;
        for (int i = 0; i < 4; ++i)
        {
            char c = Get();
            unsigned int n = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : 99;
            if (n > 15) Invalid();
            value = value * 16 + n;
        }
        return value;
    }
    std::string String()
    {
        Expect('"');
        std::string out;
        for (;;)
        {
            unsigned char c = Get();
            if (c == '"') return out;
            if (c < 32) Invalid();
            if (c != '\\')
            {
                if (c < 128) { out += char(c); continue; }
                int count = c >= 0xc2 && c <= 0xdf ? 1 : c >= 0xe0 && c <= 0xef ? 2 : c >= 0xf0 && c <= 0xf4 ? 3 : 0;
                if (!count) Invalid();
                std::uint32_t cp = c & ((1 << (6 - count)) - 1);
                for (int i = 0; i < count; ++i) { const unsigned char b = Get(); if ((b & 0xc0) != 0x80) Invalid(); cp = (cp << 6) | (b & 63); }
                if ((count == 1 && cp < 0x80) || (count == 2 && cp < 0x800) || (count == 3 && cp < 0x10000) || (cp >= 0xd800 && cp <= 0xdfff) || cp > 0x10ffff) Invalid();
                AppendUtf8(out, cp);
                continue;
            }
            switch (Get())
            {
            case '"': out += '"'; break; case '\\': out += '\\'; break; case '/': out += '/'; break;
            case 'b': out += '\b'; break; case 'f': out += '\f'; break; case 'n': out += '\n'; break;
            case 'r': out += '\r'; break; case 't': out += '\t'; break;
            case 'u':
            {
                auto cp = Hex();
                if (cp >= 0xd800 && cp <= 0xdbff)
                {
                    if (Get() != '\\' || Get() != 'u') Invalid();
                    auto low = Hex(); if (low < 0xdc00 || low > 0xdfff) Invalid();
                    cp = 0x10000 + ((cp - 0xd800) << 10) + low - 0xdc00;
                }
                else if (cp >= 0xdc00 && cp <= 0xdfff) Invalid();
                AppendUtf8(out, cp);
                break;
            }
            default: Invalid();
            }
        }
    }
    bool Digit() const { return m_pos < m_text.size() && m_text[m_pos] >= '0' && m_text[m_pos] <= '9'; }
    Json Number()
    {
        const auto start = m_pos;
        if (m_text[m_pos] == '-') ++m_pos;
        if (!Digit()) Invalid();
        if (m_text[m_pos] == '0') ++m_pos;
        else while (Digit()) ++m_pos;
        if (m_pos < m_text.size() && m_text[m_pos] == '.') { ++m_pos; if (!Digit()) Invalid(); while (Digit()) ++m_pos; }
        if (m_pos < m_text.size() && (m_text[m_pos] == 'e' || m_text[m_pos] == 'E'))
        {
            ++m_pos;
            if (m_pos < m_text.size() && (m_text[m_pos] == '+' || m_text[m_pos] == '-')) ++m_pos;
            if (!Digit()) Invalid();
            while (Digit()) ++m_pos;
        }
        double value;
        const auto p = m_text.data();
        const auto parsed = std::from_chars(p + start, p + m_pos, value);
        if (parsed.ec != std::errc{} || parsed.ptr != p + m_pos || !std::isfinite(value)) Invalid();
        return Json(value);
    }
    Json Read(int depth)
    {
        Space();
        if (depth > 40 || m_pos >= m_text.size()) Invalid();
        char c = m_text[m_pos];
        if (c == '"') return String();
        if (c == '[')
        {
            ++m_pos; Json::Array a;
            if (!Take(']')) { do { a.push_back(Read(depth + 1)); } while (Take(',')); Expect(']'); }
            return a;
        }
        if (c == '{')
        {
            ++m_pos; Json::Object o;
            if (!Take('}')) { do { auto key = String(); Expect(':'); if (!o.emplace(std::move(key), Read(depth + 1)).second) Invalid(); } while (Take(',')); Expect('}'); }
            return o;
        }
        for (const auto& [token, value] : std::vector<std::pair<std::string_view, Json>>{{"true", true}, {"false", false}, {"null", nullptr}})
            if (m_text.substr(m_pos).starts_with(token)) { m_pos += token.size(); return value; }
        return Number();
    }
};
std::string Quote(std::string_view s)
{
    std::string out = "\"";
    for (unsigned char c : s)
    {
        switch (c)
        {
        case '"': out += "\\\""; break; case '\\': out += "\\\\"; break;
        case '\n': out += "\\n"; break; case '\r': out += "\\r"; break; case '\t': out += "\\t"; break;
        default:
            if (c < 32) { char b[7]; std::snprintf(b, sizeof(b), "\\u%04x", unsigned(c)); out += b; }
            else out += char(c);
        }
    }
    return out + '"';
}
}
const Json* Json::Find(std::string_view key) const
{
    if (!Is<Object>()) return nullptr;
    const auto& o = As<Object>();
    const auto i = o.find(std::string(key));
    return i == o.end() ? nullptr : &i->second;
}
const Json& Json::At(std::string_view key) const
{
    const auto* value = Find(key);
    if (!value) throw std::invalid_argument("Missing field: " + std::string(key));
    return *value;
}
Json Json::Parse(std::string_view input) { return Parser(input).Parse(); }
std::string Json::Dump() const
{
    if (Is<std::nullptr_t>()) return "null";
    if (Is<bool>()) return As<bool>() ? "true" : "false";
    if (Is<double>())
    {
        char buf[64]; const auto result = std::to_chars(buf, buf + sizeof(buf), As<double>());
        if (result.ec != std::errc{} || !std::isfinite(As<double>())) Invalid();
        return {buf, result.ptr};
    }
    if (Is<std::string>()) return Quote(As<std::string>());
    bool first = true;
    std::string out = Is<Array>() ? "[" : "{";
    if (Is<Array>()) for (const auto& v : As<Array>()) { if (!first) out += ','; first = false; out += v.Dump(); }
    else for (const auto& [key, value] : As<Object>()) { if (!first) out += ','; first = false; out += Quote(key) + ':' + value.Dump(); }
    return out + (Is<Array>() ? ']' : '}');
}
}
