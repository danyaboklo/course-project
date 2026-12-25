#include "AnalysisResult.hpp"
#include "ComponentRegistry.hpp"
#include "Gene.hpp"
#include "GeneticRuleError.hpp"
#include "Promoter.hpp"
#include "SummaryFormatter.hpp"
#include "Terminator.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <iterator>
#include <list>
#include <memory>
#include <span>
#include <string>
#include <utility>
#include <vector>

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
    ComponentRegistry registry(4);
    assert(registry.Size() == 0);
    assert(!registry.Find("missing"));
    assert(!registry.Extrema());
    assert(!registry.HasAtLeastLimit());
    assert(registry.CountAtLeastLimit() == 0);
    assert(registry.RemoveBelowLimit() == 0);
    assert(registry.CountByType().empty());
    assert(registry.Snapshot().empty());
    assert(registry.CopyAtLeastLimit().empty());
    assert(registry.NamesAtLeastLimit().empty());
    ExpectRuleError([&] { registry.Add(nullptr); });

    registry.Add(std::make_unique<Gene>("ZetaGene", "ATGC"));
    registry.Add(std::make_unique<Promoter>("AlphaPromoter", "TATATA"));
    registry.Add(std::make_unique<Terminator>("BetaTerminator", "TAG"));
    registry.Add(std::make_unique<Gene>("DeltaGene", "AT"));

    registry.SortByName();
    const auto snapshot = registry.Snapshot();
    assert(snapshot.size() == 4);
    assert(snapshot[0].name == "AlphaPromoter");
    assert(snapshot[1].name == "BetaTerminator");
    assert(snapshot[2].name == "DeltaGene");
    assert(snapshot[3].name == "ZetaGene");
    const auto found = registry.Find("BetaTerminator");
    assert(found && found->type == "Терминатор" && found->length == 3);
    assert(!registry.Find("Missing"));

    const auto extrema = registry.Extrema();
    assert(extrema && extrema->minimum.name == "DeltaGene" && extrema->minimum.length == 2);
    assert(extrema->maximum.name == "AlphaPromoter" && extrema->maximum.length == 6);
    assert(registry.CountAtLeastLimit() == 2);
    assert(registry.HasAtLeastLimit());

    const auto selected = registry.CopyAtLeastLimit();
    assert(selected.size() == 2);
    assert(selected[0].name == "AlphaPromoter" && selected[1].name == "ZetaGene");
    assert((registry.NamesAtLeastLimit() == std::vector<std::string>{ "AlphaPromoter", "ZetaGene" }));
    const auto counts = registry.CountByType();
    assert(counts.size() == 3 && counts.at("Ген") == 2);
    assert(counts.at("Промотор") == 1 && counts.at("Терминатор") == 1);

    std::vector<ComponentSummary> archive;
    std::ranges::copy(snapshot, std::back_inserter(archive));
    assert(archive == snapshot);
    std::vector<std::size_t> lengths;
    std::ranges::transform(snapshot, std::back_inserter(lengths), [](const auto& summary) { return summary.length; });
    const std::array<std::size_t, 3> fixed{ 2, 1, 1 };
    assert(SumCounts(fixed) == 4);
    assert(SumCounts(lengths) == 15);
    assert(SumCounts(std::span<const std::size_t>{ lengths }.first(2)) == 9);
    assert(SumCounts({}) == 0);

    std::list<std::string> pending{ "AlphaPromoter", "BetaTerminator", "ZetaGene" };
    assert(std::ranges::find(pending, std::string{ "BetaTerminator" }) != pending.end());
    assert(std::erase(pending, std::string{ "BetaTerminator" }) == 1);
    assert((pending == std::list<std::string>{ "AlphaPromoter", "ZetaGene" }));
    assert(std::erase(pending, std::string{ "missing" }) == 0);

    std::size_t limit{ 4 };
    const auto byValue = [limit](const auto& summary) { return summary.length >= limit; };
    const auto byReference = [&limit](const auto& summary) { return summary.length >= limit; };
    limit = 6;
    assert(std::ranges::count_if(snapshot, byValue) == 2);
    assert(std::ranges::count_if(snapshot, byReference) == 1);

    SummaryFormatter formatter([](const auto& summary) { return summary.name; });
    assert(formatter.Format(snapshot.front()) == "AlphaPromoter");
    formatter.SetPolicy([](const auto& summary) { return std::to_string(summary.length); });
    assert(formatter.Format(snapshot.front()) == "6");
    ExpectRuleError([&] { formatter.SetPolicy({}); });
    assert(formatter.Format(snapshot.front()) == "6");
    ExpectRuleError([] { SummaryFormatter invalid({}); });

    assert(DescribeResult(LengthResult{ 15 }) == "Длина строк: 15 симв.");
    assert(DescribeResult(CountResult{ 4 }) == "Компонентов: 4");
    assert(DescribeResult(NoticeResult{ "готово" }) == "Сообщение: готово");

    assert(registry.RemoveBelowLimit() == 2);
    assert(registry.Size() == 2);
    assert(!registry.Find("DeltaGene") && !registry.Find("BetaTerminator"));
    assert(registry.CountAtLeastLimit() == 2);
    assert(registry.RemoveBelowLimit() == 0);
    assert(archive.size() == 4 && archive[2].name == "DeltaGene");
    assert(found->length == 3);
    assert(registry.CountByType().size() == 2);

    ComponentRegistry shortOnly(10);
    shortOnly.Add(std::make_unique<Gene>("Short", "AT"));
    assert(!shortOnly.HasAtLeastLimit());
    assert(shortOnly.RemoveBelowLimit() == 1 && shortOnly.Size() == 0);
    assert(!shortOnly.Extrema());

    std::cout << "ЛР7 C++: все проверки пройдены\n";
}
