#pragma once

#include <cstddef>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace geneapp
{
class GeneticRuleError : public std::runtime_error
{
public:
    using std::runtime_error::runtime_error;
};

struct Part
{
    std::string type, name, sequence, reference;
    bool operator==(const Part&) const = default;
};

class DnaSequence
{
public:
    explicit DnaSequence(std::string sequence);
    [[nodiscard]] const std::string& Text() const noexcept;
    [[nodiscard]] bool Validate() const noexcept;
    [[nodiscard]] std::size_t Length() const noexcept;
private:
    std::string m_sequence;
};

class BaseDnaComponent
{
public:
    explicit BaseDnaComponent(const Part& part);
    virtual ~BaseDnaComponent() = default;
    [[nodiscard]] virtual std::string Type() const = 0;
    [[nodiscard]] virtual std::unique_ptr<BaseDnaComponent> Clone() const = 0;
    [[nodiscard]] virtual std::string Describe() const;
    [[nodiscard]] Part Snapshot() const;
protected:
    std::string m_name;
    DnaSequence m_sequence;
    std::string m_reference;
};

class Gene final : public BaseDnaComponent
{
public:
    using BaseDnaComponent::BaseDnaComponent;
    std::string Type() const override;
    std::unique_ptr<BaseDnaComponent> Clone() const override;
};
class Promoter final : public BaseDnaComponent
{
public:
    using BaseDnaComponent::BaseDnaComponent;
    std::string Type() const override;
    std::unique_ptr<BaseDnaComponent> Clone() const override;
};
class Terminator final : public BaseDnaComponent
{
public:
    using BaseDnaComponent::BaseDnaComponent;
    std::string Type() const override;
    std::unique_ptr<BaseDnaComponent> Clone() const override;
};
class DnaFragment final : public BaseDnaComponent
{
public:
    using BaseDnaComponent::BaseDnaComponent;
    std::string Type() const override;
    std::unique_ptr<BaseDnaComponent> Clone() const override;
};

template<class T>
std::unique_ptr<BaseDnaComponent> MakeComponent(const Part& part)
{
    return std::make_unique<T>(part);
}

[[nodiscard]] std::unique_ptr<BaseDnaComponent> CreateComponent(const Part& part);

using ComponentSummary = Part;

class ComponentRegistry
{
public:
    static constexpr std::size_t Capacity = 8;
    ComponentRegistry() = default;
    ComponentRegistry(const ComponentRegistry& other);
    ComponentRegistry& operator=(const ComponentRegistry& other);
    ComponentRegistry(ComponentRegistry&&) noexcept = default;
    ComponentRegistry& operator=(ComponentRegistry&&) noexcept = default;
    void Add(const Part& part);
    void Insert(std::size_t index, const Part& part);
    void Replace(std::size_t index, const Part& part);
    void Remove(std::size_t index);
    void Move(std::size_t from, std::size_t to);
    [[nodiscard]] std::vector<ComponentSummary> Snapshot() const;
private:
    std::vector<std::unique_ptr<BaseDnaComponent>> m_components;
};

enum class ConstructionState { Editing, Ready, Simulating, Completed };

struct ValidationIssue
{
    int index;
    std::string code;
    int base = -1;
    std::string symbol;
    bool blocking = true;
};
struct ValidationReport
{
    std::size_t version;
    std::vector<ValidationIssue> issues;
    [[nodiscard]] bool HasBlockingIssues() const;
};
struct SimulationParameters
{
    bool includeComposition = true;
    bool requireOrder = false;
};
struct AnalysisValue
{
    std::string key;
    double value;
};
struct AnalysisResult
{
    std::size_t version;
    std::string mode;
    SimulationParameters parameters;
    std::vector<AnalysisValue> values;
    [[nodiscard]] bool AppliesTo(std::size_t revision) const noexcept;
};
struct Metrics
{
    std::size_t components = 0, types = 0, filled = 0, symbols = 0;
    std::map<std::string, std::size_t> counts;
};
[[nodiscard]] Metrics Measure(const std::vector<ComponentSummary>& snapshot);
class ISimulationMode
{
public:
    virtual ~ISimulationMode() = default;
    [[nodiscard]] virtual std::string Name() const = 0;
    [[nodiscard]] virtual std::vector<AnalysisValue> Run(
        const std::vector<ComponentSummary>& snapshot, const SimulationParameters& parameters) const = 0;
};
class SummarySimulation final : public ISimulationMode
{
public:
    std::string Name() const override;
    std::vector<AnalysisValue> Run(const std::vector<ComponentSummary>&, const SimulationParameters&) const override;
};
class DetailedSimulation final : public ISimulationMode
{
public:
    std::string Name() const override;
    std::vector<AnalysisValue> Run(const std::vector<ComponentSummary>&, const SimulationParameters&) const override;
};

class GeneticConstruction
{
public:
    void Synchronize(const std::vector<Part>& parts);
    void AddComponent(const Part& part);
    void MoveComponent(std::size_t from, std::size_t to);
    void RemoveComponent(std::size_t index);
    void ReplaceComponent(std::size_t index, const Part& part);
    [[nodiscard]] ValidationReport Validate(bool requireOrder = false);
    [[nodiscard]] AnalysisResult Simulate(const ISimulationMode& mode, const SimulationParameters& parameters);
    [[nodiscard]] std::size_t Version() const noexcept;
    [[nodiscard]] ConstructionState State() const noexcept;
    [[nodiscard]] std::vector<ComponentSummary> Snapshot() const;
    [[nodiscard]] const std::vector<AnalysisResult>& History() const noexcept;
private:
    void EnsureEditable() const;
    void MarkChanged();
    ComponentRegistry m_registry;
    std::size_t m_version = 0;
    ConstructionState m_state = ConstructionState::Editing;
    std::vector<AnalysisResult> m_history;
};

class Project
{
public:
    GeneticConstruction& Construction(const std::string& id);
private:
    std::map<std::string, GeneticConstruction> m_constructions;
};
}
