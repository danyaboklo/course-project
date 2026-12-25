import java.io.IOException;
import java.lang.ref.Reference;
import java.lang.ref.WeakReference;

public class Main {
    public static void main(String[] args) throws IOException, InterruptedException {
        System.out.println("=== Композиция ===");
        Gene gene = new Gene("FluorescentProtein", "ATGC");
        gene.printInfo();
        gene.activateExpression();
        gene.deactivateExpression();

        System.out.println("\n=== Агрегация ===");
        Gene externalGene = new Gene("Insulin", "ATGC");
        GeneticConstruction construction = new GeneticConstruction("Medical construction", externalGene);
        construction.printInfo();
        construction.simulate();

        System.out.println("\n=== Проверка правила ===");
        DnaSequence correct = new DnaSequence("ATGC");
        System.out.println("Содержит TGC: " + (correct.containsMotif("TGC") ? "да" : "нет"));
        Gene invalidGene = new Gene("InvalidGene", "ATGX");
        invalidGene.activateExpression();
        GeneticConstruction invalidConstruction = new GeneticConstruction("Invalid construction", invalidGene);
        invalidConstruction.simulate();
        GeneticConstruction emptyConstruction = new GeneticConstruction("Empty construction", null);
        emptyConstruction.simulate();

        System.out.println("\n=== Ссылки и копирование ===");
        Gene firstGene = new Gene("ReferenceGene", "ATGC");
        // Копируется ссылка, а не сам объект.
        Gene secondGene = firstGene;
        System.out.println("Переменные ссылаются на один объект: " + (firstGene == secondGene));
        secondGene.activateExpression();
        System.out.println("Состояние через первую ссылку:");
        firstGene.printInfo();

        System.out.println("\n=== Освобождение ресурса ===");
        try (IssueLog log = new IssueLog("Журнал моделирования")) {
            log.write("Создана генетическая конструкция");
            log.write("Проверка конструкции выполнена");
            log.write("Моделирование завершено");
        }
        System.out.println("Выход из блока try-with-resources");

        demonstrateGarbageCollection();
        System.out.println("Демонстрация управляемой памяти завершена");
    }

    private static void demonstrateGarbageCollection() throws InterruptedException {
        System.out.println("\n=== Сборщик мусора ===");
        WeakReference<Gene> watcher;
        {
            Gene temporaryGene = new Gene("TemporaryGene", "ATGC");
            watcher = new WeakReference<>(temporaryGene);
            System.out.println("Пока существует обычная ссылка: " + !watcher.refersTo(null));
            Reference.reachabilityFence(temporaryGene);
        }

        // Выход из блока не гарантирует освобождение памяти.
        System.out.println("После выхода из блока (до явного запроса GC): " + !watcher.refersTo(null));
        for (int attempt = 0; attempt < 10 && !watcher.refersTo(null); attempt++) {
            System.gc();
            Thread.sleep(20);
        }

        System.out.println("После ожидания GC слабая ссылка очищена: " + watcher.refersTo(null));
        if (watcher.refersTo(null)) {
            System.out.println("Объект больше недоступен через слабую ссылку");
        } else {
            System.out.println("GC не очистил слабую ссылку за время наблюдения");
        }
    }
}
