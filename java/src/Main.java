
import java.lang.ref.WeakReference;

public class Main
{
    public static void main(String[] args)
    {
        System.out.println("=== Композиция ===");

        Gene gene = new Gene(
            "FluorescentProtein",
            "ATGC"
        );

        gene.printInfo();
        gene.activateExpression();
        gene.deactivateExpression();


        System.out.println("\n=== Агрегация ===");

        Gene externalGene = new Gene(
            "Insulin",
            "ATGC"
        );

        GeneticConstruction construction =
            new GeneticConstruction(
                "Medical construction",
                externalGene
            );

        construction.checkConstruction();
        construction.printInfo();
        construction.simulate();


        System.out.println("\n=== Ссылки и копирование ===");

        Gene firstGene = new Gene(
            "ReferenceGene",
            "ATGC"
        );

        // Копируется ссылка, а не сам объект.
        Gene secondGene = firstGene;

        System.out.println(
            "Переменные ссылаются на один объект: "
            + (firstGene == secondGene)
        );

        // Изменяем объект через вторую ссылку.
        secondGene.activateExpression();

        // Проверяем изменения через первую ссылку.
        System.out.println("Состояние через первую ссылку:");

        firstGene.printInfo();


        System.out.println("\n=== Освобождение ресурса ===");

        try (IssueLog log = new IssueLog("Журнал моделирования"))
        {
            log.write(
                "Создана генетическая конструкция"
            );

            log.write(
                "Проверка конструкции выполнена"
            );

            log.write(
                "Моделирование завершено"
            );
        }

        System.out.println(
            "Выход из блока try-with-resources"
        );


        
        System.out.println("\n=== Сборщик мусора ===");

        Gene temporaryGene = new Gene(
            "TemporaryGene",
            "ATGC"
        );

        WeakReference<Gene> watcher =
            new WeakReference<>(temporaryGene);

        System.out.println(
            "Пока существует обычная ссылка: "
            + (watcher.get() != null)
        );

        // Удаляем последнюю сильную ссылку.
        temporaryGene = null;

        System.out.println(
            "После удаления обычной ссылки: "
            + (watcher.get() != null)
        );

        // Запрашиваем запуск сборщика мусора.
        System.gc();

        System.out.println(
            "После запроса System.gc(): "
            + (watcher.get() != null)
        );

        System.out.println(
            "Демонстрация управляемой памяти завершена"
        );
    }
}
