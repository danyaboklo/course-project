#pragma once

#include "Json.hpp"
#include "Model.hpp"

#include <filesystem>

namespace geneapp
{
class Storage
{
public:
    explicit Storage(std::filesystem::path path);
    [[nodiscard]] const Json& Data() const noexcept;
    void Put(const std::string& key, const Json& value);
private:
    std::filesystem::path m_path;
    Json m_data{Json::Object{}};
};
class Application
{
public:
    explicit Application(std::filesystem::path dataPath);
    [[nodiscard]] const Json& Data() const noexcept;
    [[nodiscard]] Json WriteStorage(const Json& request);
    [[nodiscard]] Json Analyze(const Json& request);
    [[nodiscard]] Json CheckProject(const Json& request) const;
private:
    Storage m_storage;
    Project m_project;
};
}
