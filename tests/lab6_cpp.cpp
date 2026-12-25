#include "ComponentCatalog.hpp"
#include "DnaSequence.hpp"
#include "Gene.hpp"
#include "Percentage.hpp"
#include "Promoter.hpp"
#include "SequenceLength.hpp"
#include "Terminator.hpp"

#include <cassert>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <utility>

namespace
{
template <typename Action>
void ExpectRuleError(Action action)
{
    bool caught{ false };
    try
    {
        action();
    }
    catch (const GeneticRuleError&)
    {
        caught = true;
    }
    assert(caught);
}
} // namespace

int main()
{
    const DnaSequence sequence("ATGC");
    assert(sequence.ContainsMotif('A'));
    assert(!sequence.ContainsMotif('X'));
    assert(sequence.ContainsMotif("TG"));
    assert(!sequence.ContainsMotif("GG"));
    assert(!sequence.ContainsMotif(""));

    const SequenceLength first{ 4 };
    const SequenceLength second{ 3 };
    auto total = first + second;
    assert(total == SequenceLength{ 7 });
    assert(first == SequenceLength{ 4 });
    assert(first > second);
    assert(second < first);
    assert((first <=> SequenceLength{ 4 }) == 0);
    assert(&(total += SequenceLength{ 2 }) == &total);
    assert(total == SequenceLength{ 9 });
    assert(first + SequenceLength{ 0 } == first);

    std::ostringstream lengthText;
    lengthText << total;
    assert(lengthText.str() == "9 симв.");
    ExpectRuleError([] { const SequenceLength invalid{ -1 }; });
    SequenceLength maximum{ std::numeric_limits<std::int64_t>::max() };
    ExpectRuleError([&] { maximum += SequenceLength{ 1 }; });
    assert(maximum == SequenceLength{ std::numeric_limits<std::int64_t>::max() });

    Gene gene("Gene", "ATGC");
    Promoter promoter("Promoter", "TAT");
    Terminator terminator("Terminator", "TAG");

    const BaseDnaComponent* components[] = { &gene, &promoter, &terminator };
    for (const auto* component : components)
    {
        std::ostringstream output;
        output << *component;
        assert(output.str() == component->Describe());
    }

    assert(Percentage(2, 4) == 50.0);
    assert(Percentage(1.5, 6.0) == 25.0);
    assert(Percentage(0, 4) == 0.0);
    assert(Percentage(4, 4) == 100.0);
    ExpectRuleError([] { (void)Percentage(1, 0); });
    ExpectRuleError([] { (void)Percentage(-1, 4); });
    ExpectRuleError([] { (void)Percentage(5, 4); });
    ExpectRuleError([] { (void)Percentage(1.0, std::numeric_limits<double>::infinity()); });
    ExpectRuleError([] { (void)Percentage(std::numeric_limits<double>::quiet_NaN(), 4.0); });

    ComponentCatalog<Gene> genes;
    assert(genes.Size() == 0);
    assert(genes.CountActive() == 0);
    ExpectRuleError([&] { genes.Add(nullptr); });
    genes.Add(std::make_unique<Gene>(gene));
    genes.Get(0).ActivateExpression();
    assert(genes.CountActive() == 1);
    Gene* original = &genes.Get(0);

    ComponentCatalog<Promoter> promoters;
    promoters.Add(std::make_unique<Promoter>(promoter));
    bool outOfBounds{ false };
    try
    {
        (void)promoters.Get(1);
    }
    catch (const std::out_of_range&)
    {
        outOfBounds = true;
    }
    assert(outOfBounds);

    ComponentCatalog<IActivatable> all;
    all.TakeAll(genes);
    all.TakeAll(promoters);
    assert(genes.Size() == 0);
    assert(promoters.Size() == 0);
    assert(all.Size() == 2);
    assert(all.CountActive() == 1);
    assert(&all.Get(0) == static_cast<IActivatable*>(original));
    all.Get(1).Activate();
    assert(all.CountActive() == 2);

    all.TakeAll(all);
    assert(all.Size() == 2);
    auto released = all.ReleaseAll();
    assert(all.Size() == 0);
    assert(released.size() == 2);

    std::cout << "ЛР6 C++: все проверки пройдены\n";
}
