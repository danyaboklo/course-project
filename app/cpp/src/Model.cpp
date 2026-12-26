#include "Model.hpp"

#include <algorithm>
#include <iterator>
#include <numeric>
#include <string_view>
#include <utility>

namespace geneapp
{
DnaSequence::DnaSequence(std::string sequence) : m_sequence(std::move(sequence)) {}
const std::string& DnaSequence::Text() const noexcept { return m_sequence; }
std::size_t DnaSequence::Length() const noexcept { return m_sequence.size(); }
bool DnaSequence::Validate() const noexcept
{
    return !m_sequence.empty() && m_sequence.size() <= 256 &&
        std::ranges::all_of(m_sequence, [](char base) { return base == 'A' || base == 'T' || base == 'G' || base == 'C'; });
}
BaseDnaComponent::BaseDnaComponent(const Part& part)
    : m_name(part.name), m_sequence(part.sequence), m_reference(part.reference) {}
std::string BaseDnaComponent::Describe() const { return Type() + ": " + m_name; }
Part BaseDnaComponent::Snapshot() const { return {Type(), m_name, m_sequence.Text(), m_reference}; }
std::string Gene::Type() const { return "gene"; }
std::string Promoter::Type() const { return "promoter"; }
std::string Terminator::Type() const { return "terminator"; }
std::string DnaFragment::Type() const { return "fragment"; }
std::unique_ptr<BaseDnaComponent> Gene::Clone() const { return std::make_unique<Gene>(*this); }
std::unique_ptr<BaseDnaComponent> Promoter::Clone() const { return std::make_unique<Promoter>(*this); }
std::unique_ptr<BaseDnaComponent> Terminator::Clone() const { return std::make_unique<Terminator>(*this); }
std::unique_ptr<BaseDnaComponent> DnaFragment::Clone() const { return std::make_unique<DnaFragment>(*this); }

std::unique_ptr<BaseDnaComponent> CreateComponent(const Part& part)
{
    using Factory = std::unique_ptr<BaseDnaComponent>(*)(const Part&);
    static const std::map<std::string, Factory> constructors{
        {"gene", MakeComponent<Gene>}, {"promoter", MakeComponent<Promoter>},
        {"terminator", MakeComponent<Terminator>}, {"fragment", MakeComponent<DnaFragment>}};
    const auto it = constructors.find(part.type);
    if (it == constructors.end()) throw GeneticRuleError("Unknown component type");
    return it->second(part);
}

ComponentRegistry::ComponentRegistry(const ComponentRegistry& other)
{
    for (const auto& component : other.m_components) m_components.push_back(component->Clone());
}
ComponentRegistry& ComponentRegistry::operator=(const ComponentRegistry& other)
{
    if (this != &other)
    {
        ComponentRegistry copy(other);
        m_components.swap(copy.m_components);
    }
    return *this;
}
void ComponentRegistry::Add(const Part& part) { Insert(m_components.size(), part); }
void ComponentRegistry::Insert(std::size_t index, const Part& part)
{
    if (index > m_components.size() || m_components.size() >= Capacity)
        throw GeneticRuleError("Invalid insertion position or capacity");
    m_components.insert(m_components.begin() + static_cast<std::ptrdiff_t>(index), CreateComponent(part));
}
void ComponentRegistry::Replace(std::size_t index, const Part& part)
{
    if (index >= m_components.size()) throw GeneticRuleError("Invalid component index");
    m_components[index] = CreateComponent(part);
}
void ComponentRegistry::Remove(std::size_t index)
{
    if (index >= m_components.size()) throw GeneticRuleError("Invalid component index");
    m_components.erase(m_components.begin() + static_cast<std::ptrdiff_t>(index));
}
void ComponentRegistry::Move(std::size_t from, std::size_t to)
{
    if (from >= m_components.size() || to >= m_components.size()) throw GeneticRuleError("Invalid component index");
    auto begin = m_components.begin();
    if (from < to) std::rotate(begin + from, begin + from + 1, begin + to + 1);
    else if (to < from) std::rotate(begin + to, begin + from, begin + from + 1);
}
std::vector<ComponentSummary> ComponentRegistry::Snapshot() const
{
    std::vector<ComponentSummary> result;
    result.reserve(m_components.size());
    std::ranges::transform(m_components, std::back_inserter(result), [](const auto& component) { return component->Snapshot(); });
    return result;
}
bool ValidationReport::HasBlockingIssues() const
{
    return std::ranges::any_of(issues, [](const auto& issue) { return issue.blocking; });
}
bool AnalysisResult::AppliesTo(std::size_t revision) const noexcept { return revision == version; }

Metrics Measure(const std::vector<ComponentSummary>& snapshot)
{
    Metrics result;
    result.components = snapshot.size();
    std::ranges::for_each(snapshot, [&](const auto& part)
    {
        ++result.counts[part.type];
        if (DnaSequence(part.sequence).Validate()) ++result.filled;
        result.symbols += part.sequence.size();
    });
    result.types = result.counts.size();
    return result;
}
std::string SummarySimulation::Name() const { return "summary"; }
std::vector<AnalysisValue> SummarySimulation::Run(const std::vector<ComponentSummary>& snapshot, const SimulationParameters&) const
{
    const auto m = Measure(snapshot);
    return {{"components", double(m.components)}, {"types", double(m.types)}, {"filled", double(m.filled)},
        {"symbols", double(m.symbols)}};
}
std::string DetailedSimulation::Name() const { return "detailed"; }
std::vector<AnalysisValue> DetailedSimulation::Run(const std::vector<ComponentSummary>& snapshot, const SimulationParameters& parameters) const
{
    auto result = SummarySimulation().Run(snapshot, parameters);
    if (parameters.includeComposition)
    {
        for (const char base : std::string("ATGC"))
        {
            const auto count = std::accumulate(snapshot.begin(), snapshot.end(), std::size_t{0},
                [base](std::size_t total, const auto& part)
                { return total + std::ranges::count(part.sequence, base); });
            result.push_back({std::string(1, base), double(count)});
        }
    }
    return result;
}
void GeneticConstruction::EnsureEditable() const
{
    if (m_state == ConstructionState::Simulating) throw GeneticRuleError("Simulation in progress");
}
void GeneticConstruction::MarkChanged() { ++m_version; m_state = ConstructionState::Editing; }
void GeneticConstruction::Synchronize(const std::vector<Part>& parts)
{
    EnsureEditable();
    if (parts == Snapshot()) return;
    ComponentRegistry next;
    for (const auto& part : parts) next.Add(part);
    m_registry = std::move(next);
    MarkChanged();
}
void GeneticConstruction::AddComponent(const Part& part) { EnsureEditable(); m_registry.Add(part); MarkChanged(); }
void GeneticConstruction::MoveComponent(std::size_t from, std::size_t to)
{
    EnsureEditable();
    m_registry.Move(from, to);
    if (from != to) MarkChanged();
}
void GeneticConstruction::RemoveComponent(std::size_t index) { EnsureEditable(); m_registry.Remove(index); MarkChanged(); }
void GeneticConstruction::ReplaceComponent(std::size_t index, const Part& part)
{
    EnsureEditable();
    m_registry.Replace(index, part);
    MarkChanged();
}
ValidationReport GeneticConstruction::Validate(bool requireOrder)
{
    EnsureEditable();
    ValidationReport report{m_version, {}};
    const auto parts = Snapshot();
    if (parts.empty()) report.issues.push_back({-1, "empty", -1, {}, true});
    for (std::size_t i = 0; i < parts.size(); ++i)
    {
        const auto& part = parts[i];
        const auto index = static_cast<int>(i);
        if (part.sequence.empty())
            report.issues.push_back({index, "missing", -1, {}, true});
        for (std::size_t base = 0; base < part.sequence.size(); ++base)
        {
            const auto symbol = part.sequence[base];
            if (std::string_view("ATGC").find(symbol) == std::string_view::npos)
                report.issues.push_back({index, "base", int(base), std::string(1, symbol), true});
        }
        if (part.sequence.size() > 256)
            report.issues.push_back({index, "length", 256, {}, true});
    }
    // Optional schematic ordering rule from the target UML. It is not a
    // biological prediction and is disabled for standalone component exercises.
    if (requireOrder)
    {
        for (std::size_t i = 0; i < parts.size(); ++i)
        {
            if (parts[i].type != "gene") continue;
            const auto at = parts.begin() + static_cast<std::ptrdiff_t>(i);
            if (std::none_of(parts.begin(), at, [](const auto& p) { return p.type == "promoter"; }))
                report.issues.push_back({int(i), "start", -1, {}, true});
            if (std::none_of(at + 1, parts.end(), [](const auto& p) { return p.type == "terminator"; }))
                report.issues.push_back({int(i), "end", -1, {}, true});
        }
    }
    if (report.HasBlockingIssues()) m_state = ConstructionState::Editing;
    else if (m_state != ConstructionState::Completed) m_state = ConstructionState::Ready;
    return report;
}
AnalysisResult GeneticConstruction::Simulate(const ISimulationMode& mode, const SimulationParameters& parameters)
{
    if (Validate(parameters.requireOrder).HasBlockingIssues()) throw GeneticRuleError("Construction has unresolved issues");
    const auto snapshot = Snapshot();
    m_state = ConstructionState::Simulating;
    try
    {
        AnalysisResult result{m_version, mode.Name(), parameters, mode.Run(snapshot, parameters)};
        m_history.push_back(result);
        if (m_history.size() > 100) m_history.erase(m_history.begin());
        m_state = ConstructionState::Completed;
        return result;
    }
    catch (...)
    {
        m_state = ConstructionState::Ready;
        throw;
    }
}
std::size_t GeneticConstruction::Version() const noexcept { return m_version; }
ConstructionState GeneticConstruction::State() const noexcept { return m_state; }
std::vector<ComponentSummary> GeneticConstruction::Snapshot() const { return m_registry.Snapshot(); }
const std::vector<AnalysisResult>& GeneticConstruction::History() const noexcept { return m_history; }

GeneticConstruction& Project::Construction(const std::string& id)
{
    if (id.empty() || id.size() > 160) throw GeneticRuleError("Invalid construction identifier");
    auto found = m_constructions.find(id);
    if (found != m_constructions.end()) return found->second;
    if (m_constructions.size() >= 128) m_constructions.erase(m_constructions.begin());
    return m_constructions.try_emplace(id).first->second;
}
}
