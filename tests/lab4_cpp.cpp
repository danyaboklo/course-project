#include "BaseDnaComponent.hpp"
#include "DnaSequence.hpp"
#include "Gene.hpp"
#include "GeneticConstruction.hpp"
#include "GeneticRuleError.hpp"
#include "Promoter.hpp"
#include "Terminator.hpp"

#include <cassert>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <type_traits>
#include <utility>

int main()
{
    static_assert(std::is_abstract_v<BaseDnaComponent>);
    static_assert(std::has_virtual_destructor_v<BaseDnaComponent>);
    static_assert(std::is_final_v<Terminator>);

    Gene original("Original", "ATGC");
    original.ActivateExpression();
    const auto initialCount = BaseDnaComponent::GetCreatedCount();
    Gene shallow(original, CopyMode::eShallow);
    Gene deep(original);
    assert(BaseDnaComponent::GetCreatedCount() == initialCount + 2);
    assert(shallow.IsExpressionActive() && deep.IsExpressionActive());

    shallow.UpdateDnaSequence("GGGG");
    assert(original.GetDnaSequenceText() == "GGGG");
    assert(deep.GetDnaSequenceText() == "ATGC");
    deep.UpdateDnaSequence("CCCC");
    assert(original.GetDnaSequenceText() == "GGGG");

    try
    {
        original.UpdateDnaSequence("ATGX");
        assert(false);
    }
    catch (const InvalidSequenceError&)
    {
        assert(original.GetDnaSequenceText() == "GGGG");
    }

    original = original;
    assert(original.GetDnaSequenceText() == "GGGG");
    Gene assigned;
    assigned = original;
    assigned.UpdateDnaSequence("AAAA");
    assert(original.GetDnaSequenceText() == "GGGG");

    Gene moved(std::move(original));
    assert(moved.Validate() && moved.IsExpressionActive());
    assert(!original.Validate() && !original.IsExpressionActive());
    original = std::move(moved);
    assert(original.Validate() && original.IsExpressionActive());
    assert(!moved.Validate());

    std::unique_ptr<BaseDnaComponent> components[] =
    {
        std::make_unique<Gene>("Gene", "ATGC"),
        std::make_unique<Promoter>("Promoter", "TATA"),
        std::make_unique<Terminator>("Terminator", "TAG")
    };
    for (const auto& component : components)
    {
        auto clone = component->Clone();
        assert(clone->GetComponentType() == component->GetComponentType());
        assert(clone->GetDnaSequenceText() == component->GetDnaSequenceText());
        clone->UpdateDnaSequence("CCCC");
        assert(component->GetDnaSequenceText() != clone->GetDnaSequenceText());
    }

    Promoter promoter("P", "TATA");
    promoter.EnableTranscription();
    Promoter movedPromoter(std::move(promoter));
    assert(!promoter.Validate() && movedPromoter.Validate());
    promoter = std::move(movedPromoter);
    assert(promoter.Validate() && !movedPromoter.Validate());

    Terminator terminator("T", "TAG");
    terminator.TerminateTranscription();
    Terminator movedTerminator(std::move(terminator));
    assert(!terminator.Validate() && movedTerminator.Validate());
    terminator = std::move(movedTerminator);
    assert(terminator.Validate() && !movedTerminator.Validate());

    auto owner = std::make_shared<Gene>("External", "ATGC");
    GeneticConstruction construction("Test", owner);
    assert(construction.CheckConstruction() && owner.use_count() == 1);
    owner.reset();
    try
    {
        (void)construction.CheckConstruction();
        assert(false);
    }
    catch (const InvalidConstructionError& error)
    {
        assert(error.what()[0] != '\0');
    }
    std::cout << "ЛР4 C++: все проверки пройдены\n";
}
