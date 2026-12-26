#pragma once
#include <cstddef>
#include <map>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <variant>
#include <vector>

namespace geneapp
{
// Small JSON value used at the UI and storage boundary; not part of the domain model.
class Json
{
public:
    using Array = std::vector<Json>;
    using Object = std::map<std::string, Json>;
    using Value = std::variant<std::nullptr_t, bool, double, std::string, Array, Object>;
    Json() : m_value(nullptr) {}
    Json(std::nullptr_t) : m_value(nullptr) {}
    Json(bool v) : m_value(v) {}
    Json(double v) : m_value(v) {}
    Json(int v) : m_value(double(v)) {}
    Json(std::size_t v) : m_value(double(v)) {}
    Json(std::string v) : m_value(std::move(v)) {}
    Json(const char* v) : m_value(std::string(v)) {}
    Json(Array v) : m_value(std::move(v)) {}
    Json(Object v) : m_value(std::move(v)) {}
    template<class T> bool Is() const { return std::holds_alternative<T>(m_value); }
    template<class T> const T& As() const { return std::get<T>(m_value); }
    const Json& At(std::string_view key) const;
    const Json* Find(std::string_view key) const;
    [[nodiscard]] std::string Dump() const;
    static Json Parse(std::string_view input);
private:
    Value m_value;
};
}
