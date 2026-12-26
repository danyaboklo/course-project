#include "Application.hpp"

#include <algorithm>
#include <fstream>
#include <initializer_list>
#include <iterator>
#include <set>
#include <sstream>
#include <system_error>
#include <utility>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

namespace geneapp
{
namespace
{
using Object = Json::Object;
using Array = Json::Array;
using namespace std::string_literals;
constexpr std::size_t MaxStorage = 4 * 1024 * 1024;

std::string String(const Json& value, std::size_t max)
{
    const auto& s = value.As<std::string>();
    if (s.size() > max) throw GeneticRuleError("Text field exceeds limit");
    return s;
}
std::string Field(const Json& o, std::string_view key, std::size_t max)
{
    return String(o.At(key), max);
}
std::string Optional(const Json& o, std::string_view key, std::size_t max)
{
    const auto* v = o.Find(key);
    return (!v || v->Is<std::nullptr_t>()) ? "" : String(*v, max);
}
bool In(std::string_view value, std::initializer_list<std::string_view> choices)
{
    return std::ranges::find(choices, value) != choices.end();
}
bool KnownReference(const std::string& value)
{
    // References are display-only identifiers. No sequence retrieval takes place.
    return In(value, {"HBB", "INS", "HBA1", "ACTB", "ALB", "LCT", "BRCA1", "DMD", "TTN"});
}
std::vector<Part> Parts(const Json& value, bool strict)
{
    const auto& a = value.As<Array>();
    if (a.size() > ComponentRegistry::Capacity) throw GeneticRuleError("Component capacity exceeded");
    std::vector<Part> out;
    for (const auto& p : a)
    {
        Part part{Field(p, "type", 20), Field(p, "name", 256), Field(p, "sequence", strict ? 256 : 1024), Optional(p, "reference", 32)};
        (void)CreateComponent(part);
        if (strict && !part.sequence.empty() && !DnaSequence(part.sequence).Validate()) throw GeneticRuleError("Invalid sequence");
        if (!part.reference.empty() && (part.type != "gene" || !KnownReference(part.reference))) throw GeneticRuleError("Invalid reference");
        out.push_back(std::move(part));
    }
    return out;
}
void ValidateProject(const Json& p)
{
    const auto id = Field(p, "id", 160);
    const auto name = Field(p, "name", 256);
    if (id.empty() || name.find_first_not_of(" \t\r\n") == std::string::npos) throw GeneticRuleError("Missing project name or identifier");
    (void)Parts(p.At("parts"), true);
    if (const auto* autoName = p.Find("autoName"); autoName && !autoName->Is<std::nullptr_t>() &&
        !In(String(*autoName, 20), {"construction", "untitled"})) throw GeneticRuleError("Invalid default name");
    if (const auto* v = p.Find("view"); v && String(*v, 20) != "linear") throw GeneticRuleError("Invalid view");
    (void)Optional(p, "note", 4096);
    if (const auto* k = p.Find("kind"); k && !In(String(*k, 20), {"component", "preset"})) throw GeneticRuleError("Invalid library kind");
}
void ValidateStorage(const std::string& key, const Json& value)
{
    if (key == "geneapp-projects-v4" || key == "geneapp-own-v8")
    {
        std::set<std::string> ids;
        const auto& items = value.As<Array>();
        if (items.size() > 500) throw GeneticRuleError("Too many saved items");
        for (const auto& p : items)
        {
            ValidateProject(p);
            if (!ids.insert(p.At("id").As<std::string>()).second) throw GeneticRuleError("Duplicate identifier");
            if (key == "geneapp-own-v8" && p.At("parts").As<Array>().empty()) throw GeneticRuleError("Empty library item");
        }
    }
    else if (key == "geneapp-prefs")
    {
        if (!In(Field(value, "theme", 10), {"light", "dark"}) ||
            !In(Field(value, "lang", 5), {"ru", "en"}) || !In(Field(value, "motion", 10), {"on", "off"}))
            throw GeneticRuleError("Invalid preferences");
    }
    else if (key == "geneapp-section-tips-v6")
    {
        const auto& a = value.As<Array>();
        if (a.size() > 16) throw GeneticRuleError("Too many tips");
        for (const auto& v : a)
            if (!In(String(v, 30), {"home", "editor", "library", "analysis", "guide", "settings", "gene-demo"}))
                throw GeneticRuleError("Unknown section");
    }
    else if (key == "geneapp-onboarding")
    {
        if (!value.Is<bool>()) throw GeneticRuleError("Invalid onboarding state");
    }
    else if (key == "geneapp-catalog-v9")
    {
        for (const auto& group : {"geneEdits", "componentEdits"})
        {
            const auto& edits = value.At(group).As<Object>();
            if (edits.size() > 128) throw GeneticRuleError("Too many catalog entries");
            for (const auto& [id, entry] : edits)
            {
                if (std::string_view(group) == "geneEdits" ? !KnownReference(id) : !In(id, {"gene", "promoter", "terminator", "fragment"}))
                    throw GeneticRuleError("Unknown catalog entry");
                for (const auto& [field, v] : entry.As<Object>())
                {
                    if (!In(field, {"ru", "en", "ruNote", "enNote", "sequence"})) throw GeneticRuleError("Unknown catalog field");
                    const auto text = String(v, field == "sequence" ? 256 : 4096);
                    if (field == "sequence" && !text.empty() && !DnaSequence(text).Validate()) throw GeneticRuleError("Invalid catalog sequence");
                }
            }
        }
        for (const auto& group : {"hiddenGenes", "hiddenComponents"})
        {
            const auto& a = value.At(group).As<Array>();
            if (a.size() > 128) throw GeneticRuleError("Too many hidden entries");
            for (const auto& v : a)
            {
                auto id = String(v, 32);
                if (std::string_view(group) == "hiddenGenes" ? !KnownReference(id) : !In(id, {"gene", "promoter", "terminator", "fragment"}))
                    throw GeneticRuleError("Unknown hidden entry");
            }
        }
        const auto& presets = value.At("presets").As<Array>();
        if (presets.size() > 128) throw GeneticRuleError("Too many presets");
        for (const auto& p : presets)
        {
            (void)Field(p, "ru", 256); (void)Field(p, "en", 256);
            (void)Optional(p, "noteRu", 4096); (void)Optional(p, "noteEn", 4096);
            if (Parts(p.At("parts"), true).empty()) throw GeneticRuleError("Empty preset");
        }
    }
    else throw GeneticRuleError("Unknown storage key");
}
void ReplaceFile(const std::filesystem::path& from, const std::filesystem::path& to)
{
#ifdef _WIN32
    if (!MoveFileExW(from.c_str(), to.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        throw std::runtime_error("Cannot replace data file");
#else
    std::filesystem::rename(from, to);
#endif
}
std::string StateName(ConstructionState state)
{
    switch (state)
    {
    case ConstructionState::Editing: return "editing";
    case ConstructionState::Ready: return "ready";
    case ConstructionState::Simulating: return "simulating";
    case ConstructionState::Completed: return "completed";
    }
    return "editing";
}
}
Storage::Storage(std::filesystem::path path) : m_path(std::move(path))
{
    if (std::filesystem::exists(m_path))
    {
        if (std::filesystem::file_size(m_path) > MaxStorage) throw std::runtime_error("Data file too large");
        std::ifstream file(m_path, std::ios::binary);
        if (!file) throw std::runtime_error("Cannot read data file");
        std::string text((std::istreambuf_iterator<char>(file)), {});
        auto data = Json::Parse(text);
        for (const auto& [key, value] : data.As<Object>()) ValidateStorage(key, value);
        m_data = std::move(data);
    }
}
const Json& Storage::Data() const noexcept { return m_data; }
void Storage::Put(const std::string& key, const Json& value)
{
    ValidateStorage(key, value);
    auto next = m_data.As<Object>();
    if (const auto existing = m_data.Find(key); existing && existing->Dump() == value.Dump()) return;
    next[key] = value;
    Json newData(std::move(next));
    const auto text = newData.Dump();
    if (text.size() > MaxStorage) throw GeneticRuleError("Storage limit exceeded");
    if (!m_path.parent_path().empty()) std::filesystem::create_directories(m_path.parent_path());
    auto temporary = m_path;
    temporary += ".tmp";
    try
    {
        { std::ofstream file(temporary, std::ios::binary | std::ios::trunc);
          file << text << '\n'; file.close();
          if (!file) throw std::runtime_error("Cannot write data file"); }
        ReplaceFile(temporary, m_path);
    }
    catch (...) { std::error_code ignored; std::filesystem::remove(temporary, ignored); throw; }
    m_data = std::move(newData);
}
Application::Application(std::filesystem::path dataPath) : m_storage(std::move(dataPath)) {}
const Json& Application::Data() const noexcept { return m_storage.Data(); }
Json Application::WriteStorage(const Json& request)
{
    m_storage.Put(Field(request, "key", 64), request.At("value"));
    return Object{{"ok", true}};
}
Json Application::CheckProject(const Json& request) const
{
    ValidateProject(request);
    return Object{{"ok", true}};
}
Json Application::Analyze(const Json& request)
{
    auto& construction = m_project.Construction(Field(request, "id", 160));
    construction.Synchronize(Parts(request.At("parts"), false));
    SimulationParameters parameters{};
    if (const auto* rule = request.Find("requireOrder")) parameters.requireOrder = rule->As<bool>();
    const auto report = construction.Validate(parameters.requireOrder);
    const auto snapshot = construction.Snapshot();
    const auto metrics = Measure(snapshot);
    Object counts;
    for (const auto& [key, value] : metrics.counts) counts.emplace(key, value);
    Array issues;
    for (const auto& e : report.issues)
    {
        Object i{{"i", e.index}, {"code", e.code}, {"blocking", e.blocking}};
        if (e.base >= 0) i["base"] = e.base;
        if (!e.symbol.empty()) i["symbol"] = static_cast<unsigned char>(e.symbol[0]) < 128 ? e.symbol : "?";
        issues.emplace_back(std::move(i));
    }
    Object result;
    const auto mode = Optional(request, "mode", 32);
    if (!mode.empty() && !In(mode, {"summary", "detailed"})) throw GeneticRuleError("Unknown analysis mode");
    if (!report.HasBlockingIssues() && !mode.empty())
    {
        SummarySimulation summary;
        DetailedSimulation detailed;
        const ISimulationMode& selected = mode == "summary" ? static_cast<const ISimulationMode&>(summary) : static_cast<const ISimulationMode&>(detailed);
        const auto& history = construction.History();
        const auto existing = std::ranges::find_if(history.rbegin(), history.rend(), [&](const auto& item)
        { return item.AppliesTo(report.version) && item.mode == mode && item.parameters.requireOrder == parameters.requireOrder; });
        const auto analysis = existing == history.rend() ? construction.Simulate(selected, parameters) : *existing;
        for (const auto& v : analysis.values) result[v.key] = v.value;
    }
    Array history;
    for (const auto& item : construction.History())
    {
        Object values;
        for (const auto& v : item.values) values[v.key] = v.value;
        history.emplace_back(Object{{"version", item.version}, {"mode", item.mode}, {"current", item.AppliesTo(report.version)}, {"values", values}});
    }
    return Object{{"version", report.version}, {"state", StateName(construction.State())}, {"issues", issues},
        {"metrics", Object{{"components", metrics.components}, {"types", metrics.types}, {"filled", metrics.filled}, {"symbols", metrics.symbols}, {"counts", counts}}},
        {"result", result}, {"history", history}};
}
}
