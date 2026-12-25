import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;
import java.util.List;

public class Lab3JavaTest {
    private static void check(boolean condition) {
        if (!condition) {
            throw new AssertionError("Проверка не пройдена");
        }
    }

    private static void expectRuleError(Runnable action) {
        try {
            action.run();
            throw new AssertionError("Нарушение правила не отклонено");
        } catch (GeneticRuleException expected) {
            check(!expected.getMessage().isEmpty());
        }
    }

    public static void main(String[] args) throws IOException {
        check(new DnaSequence("ATGC").validate());
        expectRuleError(() -> new DnaSequence(""));
        expectRuleError(() -> new DnaSequence("ATGX"));
        check(new DnaSequence("ATGC").containsMotif("TGC"));
        check(!new DnaSequence("ATGC").containsMotif(""));
        expectRuleError(() -> new Gene("", "ATGC"));

        Gene gene = new Gene("Valid", "ATGC");
        Gene alias = gene;
        alias.activateExpression();
        check(gene == alias && gene.toString().contains("Экспрессия: активна"));
        check(new GeneticConstruction("Test", gene).checkConstruction());
        expectRuleError(() -> new GeneticConstruction("", gene));
        expectRuleError(() -> new GeneticConstruction("Test", null));
        expectRuleError(() -> new Gene("Invalid", "ATGX"));

        IssueLog journal = new IssueLog("Проверка");
        try (journal) {
            journal.write("Тестовая запись");
        }
        check(Files.readAllLines(Path.of("out", "simulation.log")).equals(List.of("Тестовая запись")));
        try {
            journal.write("Недопустимая запись");
            throw new AssertionError("Запись в закрытый журнал разрешена");
        } catch (IllegalStateException expected) {
            check(!expected.getMessage().isEmpty());
        }

        System.out.println("Java: все проверки пройдены");
    }
}
