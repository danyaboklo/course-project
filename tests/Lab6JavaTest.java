public class Lab6JavaTest {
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
        DnaSequence sequence = new DnaSequence("ATGC");
        check(sequence.containsMotif('A'));
        check(!sequence.containsMotif('X'));
        check(sequence.containsMotif("TG"));
        check(!sequence.containsMotif("GG"));
        check(!sequence.containsMotif(""));
        check(!sequence.containsMotif(null));

        SequenceLength first = new SequenceLength(4);
        SequenceLength second = new SequenceLength(3);
        SequenceLength total = first.plus(second);
        check(total.equals(new SequenceLength(7)));
        check(first.equals(new SequenceLength(4)));
        check(first.hashCode() == new SequenceLength(4).hashCode());
        check(first.compareTo(second) > 0);
        check(second.compareTo(first) < 0);
        check(first.compareTo(new SequenceLength(4)) == 0);
        total = total.plus(new SequenceLength(2));
        check(total.equals(new SequenceLength(9)));
        check(total.toString().equals("9 симв."));
        check(SequenceLengthFormatter.format(total).equals(total.toString()));
        check(first.plus(new SequenceLength(0)).equals(first));

        expectRuleError(() -> new SequenceLength(-1));
        SequenceLength maximum = new SequenceLength(Long.MAX_VALUE);
        expectRuleError(() -> maximum.plus(new SequenceLength(1)));
        check(maximum.equals(new SequenceLength(Long.MAX_VALUE)));

        Gene gene = new Gene("Gene", "ATGC");
        Promoter promoter = new Promoter("Promoter", "TAT");
        Terminator terminator = new Terminator("Terminator", "TAG");

        BaseDnaComponent[] components = { gene, promoter, terminator };
        for (BaseDnaComponent component : components) {
            check(component.toString().equals(component.describe()));
        }

        check(ModelStatistics.percentage(2, 4) == 50.0);
        check(ModelStatistics.percentage(1.5, 6.0) == 25.0);
        check(ModelStatistics.percentage(0, 4) == 0.0);
        check(ModelStatistics.percentage(4, 4) == 100.0);
        expectRuleError(() -> ModelStatistics.percentage(1, 0));
        expectRuleError(() -> ModelStatistics.percentage(-1, 4));
        expectRuleError(() -> ModelStatistics.percentage(5, 4));
        expectRuleError(() -> ModelStatistics.percentage(1.0, Double.POSITIVE_INFINITY));
        expectRuleError(() -> ModelStatistics.percentage(Double.NaN, 4.0));
        expectRuleError(() -> ModelStatistics.percentage(null, 4));

        ComponentCatalog<Gene> genes = new ComponentCatalog<>();
        check(genes.size() == 0);
        check(genes.countActive() == 0);
        expectRuleError(() -> genes.add(null));
        genes.add(gene);
        genes.get(0).activateExpression();
        check(genes.countActive() == 1);

        ComponentCatalog<Promoter> promoters = new ComponentCatalog<>();
        promoters.add(promoter);
        try {
            promoters.get(1);
            throw new AssertionError("Индекс вне границ не отклонён");
        } catch (IndexOutOfBoundsException error) {
            check(error.getMessage() != null);
        }

        ComponentCatalog<Activatable> all = new ComponentCatalog<>();
        all.takeAll(genes);
        all.takeAll(promoters);
        check(genes.size() == 0);
        check(promoters.size() == 0);
        check(all.size() == 2);
        check(all.countActive() == 1);
        check(all.get(0) == gene);
        all.get(1).activate();
        check(all.countActive() == 2);

        all.takeAll(all);
        check(all.size() == 2);

        System.out.println("ЛР6 Java: все проверки пройдены");
    }
}
