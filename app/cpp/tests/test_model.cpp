#include "Application.hpp"
#include "Json.hpp"
#include "Model.hpp"

#include <chrono>
#include <filesystem>
#include <iostream>
#include <stdexcept>

using namespace geneapp;
namespace
{
void Check(bool condition, const char* message)
{
    if (!condition) throw std::runtime_error(message);
}
template<class F> void Reject(F operation, const char* message)
{
    try { operation(); }
    catch (const std::exception&) { return; }
    throw std::runtime_error(message);
}
class FailingMode final : public ISimulationMode
{
public:
    std::string Name() const override { return "failure"; }
    std::vector<AnalysisValue> Run(const std::vector<ComponentSummary>&, const SimulationParameters&) const override
    { throw GeneticRuleError("Test failure"); }
};
void ModelTests()
{
    Check(DnaSequence("ATGC").Validate(), "Valid input rejected");
    Check(!DnaSequence("").Validate() && !DnaSequence("ATGX").Validate(), "Invalid input accepted");
    Check(!DnaSequence(std::string(257, 'A')).Validate(), "Sequence length limit");
    const Part a{"gene", "A", "AT", ""}, b{"fragment", "B", "GC", ""};
    ComponentRegistry first;
    first.Add(a); first.Add(b);
    auto copy = first;
    copy.Move(0, 1);
    Check(first.Snapshot()[0] == a && copy.Snapshot()[1] == a, "Independent copy or reorder");
    copy.Replace(0, a);
    copy.Remove(1);
    Check(copy.Snapshot().size() == 1 && first.Snapshot().size() == 2, "Remove/replace");
    Reject([&] { copy.Move(0, 2); }, "Invalid move accepted");
    Reject([&] { copy.Add({"other", "", "", ""}); }, "Invalid type accepted");
    for (int i = 0; i < 7; ++i) copy.Add(a);
    Reject([&] { copy.Add(a); }, "Capacity exceeded");

    GeneticConstruction construction;
    Check(construction.Validate().HasBlockingIssues(), "Empty construction");
    construction.Synchronize({a,b});
    const auto version = construction.Version();
    construction.Synchronize({a,b});
    Check(construction.Version() == version, "Unchanged snapshot incremented version");
    Check(!construction.Validate().HasBlockingIssues() && construction.State() == ConstructionState::Ready, "Ready state");
    Check(construction.Validate(true).issues.size() == 2, "Optional order rule");
    Reject([&] { (void)construction.Simulate(SummarySimulation{}, {true, true}); }, "Strict schematic model accepted unordered draft");
    const auto result = construction.Simulate(DetailedSimulation{}, {});
    Check(result.AppliesTo(version) && result.values.size() == 8 && construction.State() == ConstructionState::Completed, "Detailed simulation");
    Check(result.values.back().value == 1, "Base count");
    Check(construction.Simulate(SummarySimulation{}, {}).values.size() == 4, "Summary mode");
    construction.MoveComponent(0,1);
    Check(!result.AppliesTo(construction.Version()) && construction.History().size() == 2 &&
        construction.State() == ConstructionState::Editing, "Stale results");
    Reject([&] { (void)construction.Simulate(FailingMode{}, {}); }, "Simulation exception not propagated");
    Check(construction.State() == ConstructionState::Ready, "Exception did not restore ready state");
    construction.Synchronize({{"gene","bad","AX?",""},{"promoter","blank","",""}});
    const auto report = construction.Validate();
    Check(report.issues.size() == 3 && report.issues[0].base == 1 && report.issues[2].index == 1, "All error positions");
    Reject([&] { (void)construction.Simulate(SummarySimulation{}, {}); }, "Invalid simulation executed");
}
void JsonTests()
{
    const auto value = Json::Parse(R"({"name":"ДНК \uD83E\uDDEC","a":[true,null,-12.5,1e2],"q":"\"\n"})");
    Check(Json::Parse(value.Dump()).Dump() == value.Dump(), "JSON roundtrip");
    Reject([] { (void)Json::Parse(R"({"x":1,"x":2})"); }, "Duplicate key accepted");
    Reject([] { (void)Json::Parse("[01]"); }, "Illegal number accepted");
    Reject([] { (void)Json::Parse(R"("\uD800")"); }, "Invalid Unicode accepted");
}
void StorageTests()
{
    const auto path = std::filesystem::temp_directory_path() /
        ("geneapp-test-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()) + ".json");
    try
    {
        const auto projects = Json::Parse(R"({"key":"geneapp-projects-v4","value":[{"id":"p1","name":"Мой проект","autoName":null,"view":"linear","parts":[{"type":"gene","name":"A","sequence":"ATGC"}]}]})");
        {
            Application app(path);
            (void)app.WriteStorage(projects);
            (void)app.WriteStorage(Json::Parse(R"({"key":"geneapp-prefs","value":{"theme":"dark","lang":"en","motion":"off"}})"));
            (void)app.WriteStorage(Json::Parse(R"({"key":"geneapp-section-tips-v6","value":["home","guide"]})"));
            (void)app.WriteStorage(Json::Parse(R"({"key":"geneapp-onboarding","value":true})"));
            Reject([&] { (void)app.WriteStorage(Json::Parse(R"({"key":"geneapp-projects-v4","value":[{"id":"p1","name":"bad","parts":[{"type":"gene","name":"","sequence":"AX"}]}]})")); }, "Invalid project stored");
            Reject([&] { (void)app.WriteStorage(Json::Parse(R"({"key":"unknown","value":10})")); }, "Unknown key stored");
            const auto request = Json::Parse(R"({"id":"p1","mode":"detailed","parts":[{"type":"gene","name":"A","sequence":"ATGC"}]})");
            const auto result = app.Analyze(request);
            Check(result.At("issues").As<Json::Array>().empty() && result.At("result").At("A").As<double>() == 1, "API result");
            Check(app.Analyze(request).At("history").As<Json::Array>().size() == 1, "Duplicate history on render");
        }
        Application restored(path);
        Check(restored.Data().At("geneapp-projects-v4").Dump() == projects.At("value").Dump(), "Restart persistence");
        Check(restored.Data().At("geneapp-prefs").At("theme").As<std::string>() == "dark", "Preferences persistence");
        (void)restored.WriteStorage(Json::Parse(R"({"key":"geneapp-projects-v4","value":[]})"));
        Check(Application(path).Data().At("geneapp-projects-v4").As<Json::Array>().empty(), "Delete persistence");
        std::filesystem::remove(path);
    }
    catch (...)
    {
        std::filesystem::remove(path);
        throw;
    }
}
}
int main()
{
    try { ModelTests(); JsonTests(); StorageTests(); std::cout << "GeneApp: model, JSON and persistence tests passed\n"; }
    catch (const std::exception& error) { std::cerr << error.what() << '\n'; return 1; }
}
