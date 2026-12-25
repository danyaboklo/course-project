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

    public static void main(String[] args) throws IOException {
        check(new DnaSequence("ATGC").validate());
        check(!new DnaSequence("").validate());
        check(!new DnaSequence("ATGX").validate());
        check(new DnaSequence("ATGC").containsMotif("TGC"));
        check(!new DnaSequence("ATGC").containsMotif(""));
        check(!new Gene("", "ATGC").validate());

        Gene gene = new Gene("Valid", "ATGC");
        Gene alias = gene;
        alias.activateExpression();
        check(gene == alias && gene.toString().contains("Экспрессия: активна"));
        check(new GeneticConstruction("Test", gene).checkConstruction());
        check(!new GeneticConstruction("", gene).checkConstruction());
        check(!new GeneticConstruction("Test", null).checkConstruction());
        Gene invalidGene = new Gene("Invalid", "ATGX");
        check(!new GeneticConstruction("Test", invalidGene).checkConstruction());
        invalidGene.activateExpression();
        check(invalidGene.toString().contains("Экспрессия: неактивна"));

        IssueLog journal = new IssueLog("Проверка");
        try (journal) {
            journal.write("Тестовая запись");
        }
        check(Files.readAllLines(Path.of("out", "simulation.log")).equals(List.of("Тестовая запись")));
        try {
            journal.write("Недопустимая запись");
            throw new AssertionError("Запись в закрытый журнал разрешена");
        } catch (IllegalStateException expected) {
            // Закрытый ресурс больше не принимает запись.
        }

        System.out.println("Java: все проверки пройдены");
    }
}
