#include "CollectionsDemo.hpp"

#include "AnalysisResult.hpp"
#include "ComponentRegistry.hpp"
#include "Gene.hpp"
#include "Promoter.hpp"
#include "SummaryFormatter.hpp"
#include "Terminator.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <iterator>
#include <list>
#include <memory>
#include <span>
#include <string>
#include <vector>

void DemonstrateCollections()
{
    std::cout << "\n=== Контейнеры и алгоритмы ===\n";
    ComponentRegistry registry(4);
    registry.Add(std::make_unique<Gene>("ZetaGene", "ATGC"));
    registry.Add(std::make_unique<Promoter>("AlphaPromoter", "TATATA"));
    registry.Add(std::make_unique<Terminator>("BetaTerminator", "TAG"));
    registry.Add(std::make_unique<Gene>("DeltaGene", "AT"));

    // Одна обобщённая лямбда для вектора и списка.
    const auto printAll = [](const auto& values)
    {
        std::ranges::for_each(values, [](const auto& value) { std::cout << value << ' '; });
        std::cout << '\n';
    };

    registry.SortByName();
    const auto snapshot = registry.Snapshot();
    std::cout << "После sort: ";
    std::ranges::for_each(snapshot, [](const auto& summary) { std::cout << summary.name << ' '; });
    std::cout << '\n';

    if (const auto found = registry.Find("BetaTerminator"))
    {
        std::cout << "find_if: " << found->name << '\n';
    }

    if (const auto extrema = registry.Extrema())
    {
        std::cout << "min_element: " << extrema->minimum.name << ", " << extrema->minimum.length << '\n';
        std::cout << "max_element: " << extrema->maximum.name << ", " << extrema->maximum.length << '\n';
    }

    std::vector<ComponentSummary> archive;
    std::ranges::copy(snapshot, std::back_inserter(archive));
    const auto selected = registry.CopyAtLeastLimit();
    std::cout << "copy: " << archive.size() << '\n';
    std::cout << "copy_if (>= 4): " << selected.size() << '\n';
    std::cout << "views::filter + transform: ";
    printAll(registry.NamesAtLeastLimit());
    std::cout << "any_of (>= 4): " << std::boolalpha << registry.HasAtLeastLimit() << '\n';
    std::cout << "[this], количество (>= 4): " << registry.CountAtLeastLimit() << '\n';

    // Список задач поддерживает отмену задачи из середины.
    std::list<std::string> pending{ "AlphaPromoter", "BetaTerminator", "ZetaGene" };
    const bool queued = std::ranges::find(pending, std::string{ "BetaTerminator" }) != pending.end();
    std::cout << "find в очереди: " << queued << '\n';
    std::cout << "erase из очереди: " << std::erase(pending, std::string{ "BetaTerminator" }) << '\n';
    std::cout << "Очередь: ";
    printAll(pending);

    auto byType = registry.CountByType();
    std::cout << "map по типам:\n";
    std::ranges::for_each(byType, [](const auto& entry)
    {
        std::cout << entry.first << ": " << entry.second << '\n';
    });

    const std::array<std::size_t, 3> typeCounts{ byType["Ген"], byType["Промотор"], byType["Терминатор"] };
    std::vector<std::size_t> lengths;
    std::ranges::transform(snapshot, std::back_inserter(lengths), [](const auto& summary)
    {
        return summary.length;
    });
    std::cout << "transform (длины): ";
    printAll(lengths);
    std::cout << "span, сумма по типам: " << SumCounts(typeCounts) << '\n';
    std::cout << "span, сумма длин: " << SumCounts(lengths) << '\n';
    std::cout << "span, первые два: " << SumCounts(std::span<const std::size_t>{ lengths }.first(2)) << '\n';

    std::cout << "\n=== Захваты лямбд ===\n";
    std::size_t limit{ 4 };
    const auto byValue = [limit](const ComponentSummary& summary) { return summary.length >= limit; };
    const auto byReference = [&limit](const ComponentSummary& summary) { return summary.length >= limit; };
    limit = 6;
    std::cout << "[limit], старый порог 4: " << std::ranges::count_if(snapshot, byValue) << '\n';
    std::cout << "[&limit], новый порог 6: " << std::ranges::count_if(snapshot, byReference) << '\n';

    std::cout << "\n=== Смена форматирования ===\n";
    SummaryFormatter formatter([](const auto& summary) { return summary.name; });
    std::cout << "Кратко: " << formatter.Format(snapshot.front()) << '\n';
    formatter.SetPolicy([](const auto& summary)
    {
        return summary.name + ", длина " + std::to_string(summary.length);
    });
    std::cout << "Подробно: " << formatter.Format(snapshot.front()) << '\n';

    std::cout << "\n=== Варианты результата ===\n";
    const std::array<AnalysisResult, 3> results{
        LengthResult{ SumCounts(lengths) },
        CountResult{ registry.Size() },
        NoticeResult{ "условный анализ завершён" }
    };
    std::ranges::for_each(results, [](const auto& result) { std::cout << DescribeResult(result) << '\n'; });

    // Снимки хранят значения, поэтому удаление компонентов их не инвалидирует.
    std::cout << "\n=== Удаление по условию ===\n";
    const auto removed = registry.RemoveBelowLimit();
    std::cout << "erase_if (< 4): " << removed << '\n';
    std::cout << "Осталось: " << registry.Size() << '\n';
    std::cout << "Архив до удаления: " << archive.size() << '\n';
    std::cout << std::noboolalpha;
}
