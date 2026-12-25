#include "DnaSequence.hpp"
#include "Gene.hpp"
#include "GeneticConstruction.hpp"

#include <cassert>
#include <iostream>
#include <memory>
#include <utility>

int main()
{
    assert(DnaSequence("ATGC").Validate());
    assert(!DnaSequence("").Validate());
    assert(!DnaSequence("ATGX").Validate());
    assert(DnaSequence("ATGC").ContainsMotif("TGC"));
    assert(!DnaSequence("ATGC").ContainsMotif(""));
    assert(!Gene("", "ATGC").Validate());
    assert(!Gene("Invalid", "ATGX").Validate());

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
    GeneticConstruction unnamed("", owner);
    assert(!unnamed.CheckConstruction());
    owner.reset();
    assert(!construction.CheckConstruction());

    auto invalid = std::make_shared<Gene>("Invalid", "ATGX");
    GeneticConstruction invalidConstruction("Test", invalid);
    assert(!invalidConstruction.CheckConstruction());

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
