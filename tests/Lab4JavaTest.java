import java.lang.reflect.Modifier;

public class Lab4JavaTest {
    private static void check(boolean condition) {
        if (!condition) {
            throw new AssertionError("Проверка не пройдена");
        }
    }

    public static void main(String[] args) {
        check(Modifier.isAbstract(BaseDnaComponent.class.getModifiers()));
        check(Modifier.isFinal(Terminator.class.getModifiers()));

        Gene original = new Gene("Original", "ATGC");
        check(original.setExpressionActive(true) == original);
        int count = BaseDnaComponent.getCreatedCount();
        Gene shallow = new Gene(original, false);
        Gene deep = new Gene(original);
        check(BaseDnaComponent.getCreatedCount() == count + 2);
        check(original != shallow && original.equals(shallow));
        check(original.hashCode() == shallow.hashCode());

        shallow.updateDnaSequence("GGGG");
        check(original.getDnaSequenceText().equals("GGGG"));
        check(deep.getDnaSequenceText().equals("ATGC"));
        deep.updateDnaSequence("CCCC");
        check(original.getDnaSequenceText().equals("GGGG"));
        check(!original.equals(deep));
        check(new Gene("Original", "GGGG").equals(original));
        check(!original.equals(null));
        check(!original.equals(new Gene("Other", "GGGG")));

        try {
            original.updateDnaSequence("ATGX");
            throw new AssertionError("Некорректная последовательность принята");
        } catch (InvalidSequenceException expected) {
            check(original.getDnaSequenceText().equals("GGGG"));
        }

        Gene gene = new Gene("Gene", "ATGC");
        Promoter promoter = new Promoter("Promoter", "TATA");
        Terminator terminator = new Terminator("Terminator", "TAG");
        BaseDnaComponent[] components = { gene, promoter, terminator };
        for (BaseDnaComponent component : components) {
            check(component.validate() && component.describe().contains(component.getName()));
        }
        gene.activateExpression();
        promoter.enableTranscription();
        terminator.terminateTranscription();
        check(gene.isExpressionActive());
        check(promoter.describe().contains("Транскрипция: активна"));
        check(terminator.describe().contains("Завершение транскрипции: выполнено"));
        try {
            new Gene("Invalid", "ATGX");
            throw new AssertionError("Некорректный ген принят");
        } catch (InvalidSequenceException expected) {
            check(!expected.getMessage().isEmpty());
        }

        GeneticConstruction construction = new GeneticConstruction("Test", gene);
        gene = null;
        check(construction.checkConstruction());
        System.out.println("ЛР4 Java: все проверки пройдены");
    }
}
