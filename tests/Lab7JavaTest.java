import java.util.ArrayList;
import java.util.Arrays;
import java.util.LinkedList;
import java.util.List;
import java.util.TreeMap;
import java.util.function.Predicate;

public class Lab7JavaTest {
    private static void check(boolean condition) {
        if (!condition) {
            throw new AssertionError("Проверка не пройдена");
        }
    }

    private static void expectRuleError(Runnable action) {
        try {
            action.run();
            throw new AssertionError("Нарушение правила не отклонено");
        } catch (GeneticRuleException error) {
            check(!error.getMessage().isEmpty());
        }
    }

    public static void main(String[] args) {
        expectRuleError(() -> new ComponentRegistry(-1));
        ComponentRegistry registry = new ComponentRegistry(4);
        check(registry.size() == 0);
        check(registry.find("missing").isEmpty());
        check(registry.extrema().isEmpty());
        check(!registry.hasAtLeastLimit());
        check(registry.countAtLeastLimit() == 0);
        check(registry.removeBelowLimit() == 0);
        check(registry.countByType().isEmpty());
        check(registry.snapshot().isEmpty());
        check(registry.copyAtLeastLimit().isEmpty());
        check(registry.namesAtLeastLimit().isEmpty());
        expectRuleError(() -> registry.add(null));

        registry.add(new Gene("ZetaGene", "ATGC"));
        registry.add(new Promoter("AlphaPromoter", "TATATA"));
        registry.add(new Terminator("BetaTerminator", "TAG"));
        registry.add(new Gene("DeltaGene", "AT"));

        registry.sortByName();
        List<ComponentSummary> snapshot = registry.snapshot();
        check(snapshot.stream().map(ComponentSummary::name).toList()
            .equals(List.of("AlphaPromoter", "BetaTerminator", "DeltaGene", "ZetaGene")));
        ComponentSummary found = registry.find("BetaTerminator").orElseThrow();
        check(found.type().equals("Терминатор") && found.length() == 3);
        check(registry.find("Missing").isEmpty());

        ComponentRegistry.LengthExtrema extrema = registry.extrema().orElseThrow();
        check(extrema.minimum().name().equals("DeltaGene") && extrema.minimum().length() == 2);
        check(extrema.maximum().name().equals("AlphaPromoter") && extrema.maximum().length() == 6);

        check(registry.countAtLeastLimit() == 2);
        check(registry.hasAtLeastLimit());
        check(registry.copyAtLeastLimit().stream().map(ComponentSummary::name).toList()
            .equals(List.of("AlphaPromoter", "ZetaGene")));
        check(registry.namesAtLeastLimit().equals(List.of("AlphaPromoter", "ZetaGene")));
        TreeMap<String, Integer> counts = registry.countByType();
        check(counts.size() == 3 && counts.get("Ген") == 2);
        check(counts.get("Промотор") == 1 && counts.get("Терминатор") == 1);

        List<ComponentSummary> archive = new ArrayList<>(snapshot);
        check(archive.equals(snapshot));
        List<Integer> lengths = snapshot.stream().map(ComponentSummary::length).toList();
        Integer[] fixed = { 2, 1, 1 };
        check(ComponentRegistry.sumCounts(Arrays.asList(fixed)) == 4);
        check(ComponentRegistry.sumCounts(lengths) == 15);
        check(ComponentRegistry.sumCounts(lengths.subList(0, 2)) == 9);
        check(ComponentRegistry.sumCounts(List.of()) == 0);

        LinkedList<String> pending = new LinkedList<>(List.of("AlphaPromoter", "BetaTerminator", "ZetaGene"));
        check(pending.contains("BetaTerminator"));
        check(pending.remove("BetaTerminator"));
        check(pending.equals(List.of("AlphaPromoter", "ZetaGene")));
        check(!pending.remove("missing"));

        int limit = 4;
        Predicate<ComponentSummary> byValue = summary -> summary.length() >= limit;
        check(snapshot.stream().filter(byValue).count() == 2);
        int newLimit = 6;
        check(snapshot.stream().filter(summary -> summary.length() >= newLimit).count() == 1);

        SummaryFormatter formatter = new SummaryFormatter(ComponentSummary::name);
        check(formatter.format(snapshot.getFirst()).equals("AlphaPromoter"));
        formatter.setPolicy(summary -> Integer.toString(summary.length()));
        check(formatter.format(snapshot.getFirst()).equals("6"));
        expectRuleError(() -> formatter.setPolicy(null));
        check(formatter.format(snapshot.getFirst()).equals("6"));
        expectRuleError(() -> new SummaryFormatter(null));

        check(AnalysisResult.describe(new AnalysisResult.Length(15)).equals("Длина строк: 15 симв."));
        check(AnalysisResult.describe(new AnalysisResult.Count(4)).equals("Компонентов: 4"));
        check(AnalysisResult.describe(new AnalysisResult.Notice("готово")).equals("Сообщение: готово"));

        check(registry.removeBelowLimit() == 2);
        check(registry.size() == 2);
        check(registry.find("DeltaGene").isEmpty() && registry.find("BetaTerminator").isEmpty());
        check(registry.countAtLeastLimit() == 2);
        check(registry.removeBelowLimit() == 0);
        check(archive.size() == 4 && archive.get(2).name().equals("DeltaGene"));
        check(found.length() == 3 && registry.countByType().size() == 2);

        ComponentRegistry shortOnly = new ComponentRegistry(10);
        shortOnly.add(new Gene("Short", "AT"));
        check(!shortOnly.hasAtLeastLimit());
        check(shortOnly.removeBelowLimit() == 1 && shortOnly.size() == 0);
        check(shortOnly.extrema().isEmpty());

        // Снимок остаётся неизменным после обновления самого компонента.
        Gene mutable = new Gene("Mutable", "AT");
        ComponentRegistry separate = new ComponentRegistry(1);
        separate.add(mutable);
        ComponentSummary before = separate.snapshot().getFirst();
        mutable.updateDnaSequence("ATGC");
        check(before.length() == 2 && separate.snapshot().getFirst().length() == 4);

        System.out.println("ЛР7 Java: все проверки пройдены");
    }
}
