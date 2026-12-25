#include "BaseDnaComponent.hpp"
#include "DnaSequence.hpp"
#include "Gene.hpp"
#include "GeneticConstruction.hpp"
#include "GeneticRuleError.hpp"
#include "IActivatable.hpp"
#include "SimulationModes.hpp"
#include "Promoter.hpp"
#include "Terminator.hpp"

#include <cassert>
#include <iostream>
#include <memory>
#include <sstream>
#include <type_traits>
#include <utility>

namespace
{
template<typename Error, typename Action>
void ExpectError(Action action)
{
    bool caught = false;
    try
    {
        action();
    }
    catch (const Error& error)
    {
        assert(error.what()[0] != '\0');
        caught = true;
    }
    assert(caught);
}

void CheckActivation(IActivatable& component)
{
    component.Activate();
    assert(component.IsActive());
    component.Deactivate();
    assert(!component.IsActive());
}

class CoutCapture
{
private:
    std::ostringstream m_output{};
    std::streambuf* m_previous{ std::cout.rdbuf(m_output.rdbuf()) };

public:
    ~CoutCapture() noexcept
    {
        std::cout.rdbuf(m_previous);
    }

    [[nodiscard]] std::string Text() const
    {
        return m_output.str();
    }
};
} // namespace

int main()
{
    static_assert(std::is_abstract_v<IActivatable>);
    static_assert(std::is_abstract_v<ISimulationMode>);
    static_assert(std::has_virtual_destructor_v<IActivatable>);
    static_assert(std::has_virtual_destructor_v<ISimulationMode>);
    static_assert(std::is_nothrow_destructible_v<DnaSequence>);
    static_assert(std::is_nothrow_destructible_v<Gene>);
    static_assert(std::is_nothrow_destructible_v<Promoter>);
    static_assert(std::is_nothrow_destructible_v<Terminator>);
    static_assert(std::is_nothrow_destructible_v<GeneticConstruction>);
    static_assert(std::is_nothrow_move_constructible_v<Gene>);
    static_assert(std::is_nothrow_move_assignable_v<Gene>);
    static_assert(std::is_nothrow_move_constructible_v<Promoter>);
    static_assert(std::is_nothrow_move_assignable_v<Promoter>);
    static_assert(std::is_nothrow_move_constructible_v<Terminator>);
    static_assert(std::is_nothrow_move_assignable_v<Terminator>);
    static_assert(std::is_nothrow_move_constructible_v<GeneticConstruction>);
    static_assert(std::is_nothrow_move_assignable_v<GeneticConstruction>);

    Gene gene("Gene", "ATGC");
    Promoter promoter("Promoter", "TATA");
    Terminator terminator("Terminator", "TAG");
    CheckActivation(gene);
    CheckActivation(promoter);

    BaseDnaComponent* components[] = { &gene, &promoter, &terminator };
    assert(dynamic_cast<IActivatable*>(components[0]) != nullptr);
    assert(dynamic_cast<IActivatable*>(components[1]) != nullptr);
    assert(dynamic_cast<IActivatable*>(components[2]) == nullptr);
    assert(components[0]->GetKind() == "Компонент ДНК");
    assert(gene.GetKind() == "Ген");
    assert(components[0]->GetComponentType() == "Ген");

    ExpectError<InvalidSequenceError>([] { DnaSequence invalid(""); });
    ExpectError<InvalidSequenceError>([] { DnaSequence invalid("ATGX"); });
    ExpectError<GeneticRuleError>([] { Gene invalid("", "ATGC"); });
    ExpectError<InvalidSequenceError>([&] { gene.UpdateDnaSequence("X"); });
    assert(gene.GetDnaSequenceText() == "ATGC");

    auto owner = std::make_shared<Gene>("ModelGene", "ATGC");
    ExpectError<InvalidConstructionError>([&] { GeneticConstruction invalid("", owner); });
    ExpectError<InvalidConstructionError>([] { GeneticConstruction invalid("Test", {}); });
    ExpectError<InvalidConstructionError>([&] { GeneticConstruction invalid("Test", owner, nullptr); });

    GeneticConstruction model("Model", owner, std::make_unique<SummarySimulation>());
    assert(model.CheckConstruction());
    assert(owner.use_count() == 1);
    {
        CoutCapture capture;
        model.Simulate();
        assert(capture.Text().find("Краткий режим: ModelGene") != std::string::npos);
    }
    model.SetSimulationMode(std::make_unique<DetailedSimulation>());
    ExpectError<InvalidConstructionError>([&] { model.SetSimulationMode(nullptr); });
    {
        CoutCapture capture;
        model.Simulate();
        assert(capture.Text().find("Подробный режим: ModelGene, длина строки: 4") != std::string::npos);
    }
    owner.reset();
    ExpectError<InvalidConstructionError>([&] { model.Simulate(); });
    ExpectError<InvalidConstructionError>([&] { (void)model.CheckConstruction(); });

    Gene movedGene(std::move(gene));
    assert(movedGene.Validate());
    ExpectError<GeneticRuleError>([&] { gene.Activate(); });
    assert(!gene.IsActive());
    Promoter movedPromoter(std::move(promoter));
    assert(movedPromoter.Validate());
    ExpectError<GeneticRuleError>([&] { promoter.Activate(); });
    assert(!promoter.IsActive());
    Terminator movedTerminator(std::move(terminator));
    assert(movedTerminator.Validate());
    ExpectError<GeneticRuleError>([&] { terminator.TerminateTranscription(); });

    std::cout << "ЛР5 C++: все проверки пройдены\n";
}
