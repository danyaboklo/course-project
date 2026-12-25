import java.io.ByteArrayOutputStream;
import java.io.PrintStream;
import java.nio.charset.StandardCharsets;
import java.util.Arrays;

public class Lab5JavaTest {
    private static void check(boolean condition) {
        if (!condition) {
            throw new AssertionError("Проверка не пройдена");
        }
    }

    private static void expectError(Class<? extends GeneticRuleException> type, Runnable action) {
        try {
            action.run();
            throw new AssertionError("Нарушение правила не отклонено");
        } catch (GeneticRuleException error) {
            check(type.isInstance(error));
            check(!error.getMessage().isEmpty());
        }
    }

    private static void checkActivation(Activatable component) {
        component.activate();
        check(component.isActive());
        component.deactivate();
        check(!component.isActive());
    }

    private static String captureSimulation(GeneticConstruction construction) {
        ByteArrayOutputStream output = new ByteArrayOutputStream();
        PrintStream previous = System.out;
        try (PrintStream capture = new PrintStream(output, true, StandardCharsets.UTF_8)) {
            System.setOut(capture);
            construction.simulate();
        } finally {
            System.setOut(previous);
        }
        return output.toString(StandardCharsets.UTF_8);
    }

    public static void main(String[] args) {
        Gene gene = new Gene("Gene", "ATGC");
        Promoter promoter = new Promoter("Promoter", "TATA");
        Terminator terminator = new Terminator("Terminator", "TAG");
        checkActivation(gene);
        checkActivation(promoter);

        BaseDnaComponent[] components = { gene, promoter, terminator };
        check(components[0] instanceof Activatable);
        check(components[1] instanceof Activatable);
        check(!(components[2] instanceof Activatable));
        check(BaseDnaComponent.getKind().equals("Компонент ДНК"));
        check(Gene.getKind().equals("Ген"));
        check(components[0].getComponentType().equals("Ген"));

        Gene[] genes = { new Gene("Zeta", "ATGC"), new Gene("Alpha", "GGGG"), new Gene("Alpha", "AAAA") };
        Arrays.sort(genes);
        check(genes[0].getName().equals("Alpha"));
        check(genes[0].getDnaSequenceText().equals("AAAA"));
        check(genes[2].getName().equals("Zeta"));
        check(genes[0].compareTo(new Gene("Alpha", "AAAA")) == 0);

        expectError(InvalidSequenceException.class, () -> new DnaSequence(""));
        expectError(InvalidSequenceException.class, () -> new DnaSequence("ATGX"));
        expectError(InvalidSequenceException.class, () -> new DnaSequence((String) null));
        expectError(GeneticRuleException.class, () -> new Gene("", "ATGC"));
        expectError(GeneticRuleException.class, () -> new Gene(null, "ATGC"));
        expectError(InvalidSequenceException.class, () -> gene.updateDnaSequence("X"));
        check(gene.getDnaSequenceText().equals("ATGC"));

        expectError(InvalidConstructionException.class, () -> new GeneticConstruction("", gene));
        expectError(InvalidConstructionException.class, () -> new GeneticConstruction("Test", null));
        expectError(InvalidConstructionException.class, () -> new GeneticConstruction("Test", gene, null));

        GeneticConstruction model = new GeneticConstruction("Model", gene, new SummarySimulation());
        check(model.checkConstruction());
        check(captureSimulation(model).contains("Краткий режим: Gene"));
        model.setSimulationMode(new DetailedSimulation());
        expectError(InvalidConstructionException.class, () -> model.setSimulationMode(null));
        check(captureSimulation(model).contains("Подробный режим: Gene, длина строки: 4"));

        System.out.println("ЛР5 Java: все проверки пройдены");
    }
}
