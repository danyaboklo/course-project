#include "DnaSequence.hpp"
#include "Gene.hpp"
#include "GeneticConstruction.hpp"
#include "GeneticRuleError.hpp"

#include <cassert>
#include <iostream>
#include <memory>
#include <utility>

template<typename Action>
void ExpectRuleError(Action action)
{
    bool caught = false;
    try
    {
        action();
    }
    catch (const GeneticRuleError& error)
    {
        assert(error.what()[0] != '\0');
        caught = true;
    }
    assert(caught);
}

int main()
{
    assert(DnaSequence("ATGC").Validate());
    ExpectRuleError([] { DnaSequence invalid(""); });
    ExpectRuleError([] { DnaSequence invalid("ATGX"); });
    assert(DnaSequence("ATGC").ContainsMotif("TGC"));
    assert(!DnaSequence("ATGC").ContainsMotif(""));
    ExpectRuleError([] { Gene invalid("", "ATGC"); });
    ExpectRuleError([] { Gene invalid("Invalid", "ATGX"); });

    auto owner = std::make_shared<Gene>("Valid", "ATGC");
    GeneticConstruction construction("Test", owner);
    assert(owner.use_count() == 1);
    assert(construction.CheckConstruction());
    {
        auto secondOwner = owner;
        assert(owner.use_count() == 2);
        assert(construction.CheckConstruction());
    }
    assert(owner.use_count() == 1);
    ExpectRuleError([&] { GeneticConstruction unnamed("", owner); });
    owner.reset();
    ExpectRuleError([&] { (void)construction.CheckConstruction(); });

    ExpectRuleError([] { GeneticConstruction invalidConstruction("Test", {}); });

    auto unique = std::make_unique<Gene>("Unique", "ATGC");
    auto transferred = std::move(unique);
    assert(!unique && transferred->Validate());

    auto array = std::make_unique<Gene[]>(2);
    assert(array[0].Validate() && array[1].Validate());
    auto arrayOfOwners = std::make_unique<std::unique_ptr<Gene>[]>(2);
    arrayOfOwners[0] = std::make_unique<Gene>("Element", "ATGC");
    assert(arrayOfOwners[0]->Validate() && !arrayOfOwners[1]);

    std::cout << "C++: все проверки пройдены\n";
}
