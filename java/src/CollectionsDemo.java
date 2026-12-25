import java.util.ArrayList;
import java.util.Arrays;
import java.util.Collection;
import java.util.LinkedList;
import java.util.List;
import java.util.TreeMap;
import java.util.function.Predicate;

public final class CollectionsDemo {
    private CollectionsDemo() {
    }

    public static void demonstrate() {
        System.out.println("\n=== Контейнеры и алгоритмы ===");
        ComponentRegistry registry = new ComponentRegistry(4);
        registry.add(new Gene("ZetaGene", "ATGC"));
        registry.add(new Promoter("AlphaPromoter", "TATATA"));
        registry.add(new Terminator("BetaTerminator", "TAG"));
        registry.add(new Gene("DeltaGene", "AT"));

        registry.sortByName();
        List<ComponentSummary> snapshot = registry.snapshot();
        System.out.print("После sort: ");
        printAll(snapshot.stream().map(ComponentSummary::name).toList());
        registry.find("BetaTerminator").ifPresent(found -> System.out.println("findFirst: " + found.name()));

        registry.extrema().ifPresent(extrema -> {
            System.out.println("min: " + extrema.minimum().name() + ", " + extrema.minimum().length());
            System.out.println("max: " + extrema.maximum().name() + ", " + extrema.maximum().length());
        });

        List<ComponentSummary> archive = new ArrayList<>(snapshot);
        List<ComponentSummary> selected = registry.copyAtLeastLimit();
        System.out.println("Копия: " + archive.size());
        System.out.println("filter + toList (>= 4): " + selected.size());
        System.out.print("filter + map: ");
        printAll(registry.namesAtLeastLimit());
        System.out.println("anyMatch (>= 4): " + registry.hasAtLeastLimit());
        System.out.println("this, количество (>= 4): " + registry.countAtLeastLimit());

        LinkedList<String> pending = new LinkedList<>(List.of("AlphaPromoter", "BetaTerminator", "ZetaGene"));
        System.out.println("contains в очереди: " + pending.contains("BetaTerminator"));
        System.out.println("remove из очереди: " + pending.remove("BetaTerminator"));
        System.out.print("Очередь: ");
        printAll(pending);

        TreeMap<String, Integer> byType = registry.countByType();
        System.out.println("TreeMap по типам:");
        byType.forEach((type, count) -> System.out.println(type + ": " + count));
        Integer[] typeCounts = {
            byType.getOrDefault("Ген", 0),
            byType.getOrDefault("Промотор", 0),
            byType.getOrDefault("Терминатор", 0)
        };
        List<Integer> lengths = snapshot.stream().map(ComponentSummary::length).toList();
        System.out.print("map (длины): ");
        printAll(lengths);
        System.out.println("Сумма по типам: " + ComponentRegistry.sumCounts(Arrays.asList(typeCounts)));
        System.out.println("Сумма длин: " + ComponentRegistry.sumCounts(lengths));
        System.out.println("subList, первые два: " + ComponentRegistry.sumCounts(lengths.subList(0, 2)));

        System.out.println("\n=== Захваты лямбд ===");
        int limit = 4;
        Predicate<ComponentSummary> byValue = summary -> summary.length() >= limit;
        // limit = 6; // локальная переменная должна быть эффективно финальной
        System.out.println("Эффективно финальный порог 4: " + snapshot.stream().filter(byValue).count());
        int changedLimit = 6;
        Predicate<ComponentSummary> byNewValue = summary -> summary.length() >= changedLimit;
        System.out.println("Новая лямбда, порог 6: " + snapshot.stream().filter(byNewValue).count());

        System.out.println("\n=== Смена форматирования ===");
        SummaryFormatter formatter = new SummaryFormatter(summary -> summary.name());
        System.out.println("Кратко: " + formatter.format(snapshot.getFirst()));
        formatter.setPolicy(summary -> summary.name() + ", длина " + summary.length());
        System.out.println("Подробно: " + formatter.format(snapshot.getFirst()));

        System.out.println("\n=== Варианты результата ===");
        AnalysisResult[] results = {
            new AnalysisResult.Length(ComponentRegistry.sumCounts(lengths)),
            new AnalysisResult.Count(registry.size()),
            new AnalysisResult.Notice("условный анализ завершён")
        };
        Arrays.stream(results).forEach(result -> System.out.println(AnalysisResult.describe(result)));

        System.out.println("\n=== Удаление по условию ===");
        System.out.println("removeIf (< 4): " + registry.removeBelowLimit());
        System.out.println("Осталось: " + registry.size());
        System.out.println("Архив до удаления: " + archive.size());
    }

    // В Java обобщение записывается в методе, а не в лямбда-выражении.
    private static <T> void printAll(Collection<T> values) {
        values.forEach(value -> System.out.print(value + " "));
        System.out.println();
    }
}
