import java.lang.ref.WeakReference;
public class Main

{
    private static Gene staticGene;
    public static void main(String[] args)
    {
        System.out.println("=== Статический объект ===");

        staticGene = new Gene(
            "StaticGene",
            "ATGC"
        );

        staticGene.printInfo();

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

        System.out.println("\n=== Передача ссылки ===");

        Gene dynamicGene = new Gene(
            "DynamicGene",
            "ATGC"
        );

        Gene transferredGene = dynamicGene;

        // Обнуляем исходную ссылку.
        dynamicGene = null;

        System.out.println(
            "Исходная ссылка после передачи: "
            + (dynamicGene == null)
        );

        transferredGene.printInfo();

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

        System.out.println("\n=== Агрегация и время жизни объекта ===");

        Gene aggregatedGene = new Gene(
            "AggregatedGene",
            "ATGC"
        );

        GeneticConstruction aggregatedConstruction =
            new GeneticConstruction(
                "Aggregated construction",
                aggregatedGene
            );

        // Удаляем исходную ссылку на ген.
        aggregatedGene = null;

        System.out.println(
            "Исходная ссылка удалена: "
            + (aggregatedGene == null)
        );

        // Проверяем доступность гена через конструкцию.
        aggregatedConstruction.checkConstruction();
        aggregatedConstruction.printInfo();

        System.out.println("\n=== Слабая ссылка и сборщик мусора ===");

        Gene temporaryGene = new Gene(
            "TemporaryGene",
            "ATGC"
        );

        WeakReference<Gene> watcher =
            new WeakReference<>(temporaryGene);

        System.out.println(
            "Пока существует сильная ссылка: "
            + (watcher.get() != null)
        );

        // Удаляем сильную ссылку.
        temporaryGene = null;

        System.out.println(
            "После удаления сильной ссылки объект доступен: "
            + (watcher.get() != null)
        );

        // Запрашиваем запуск сборщика мусора.
        System.gc();

        System.out.println(
            "После запроса сборщика мусора объект доступен: "
            + (watcher.get() != null)
        );

        System.out.println("\n=== Массив объектов ===");

        Gene[] genes =
        {
            new Gene("Gene1", "ATGC"),
            new Gene("Gene2", "ATGC")
        };

        genes[0].printInfo();
        genes[1].printInfo();

        System.out.println("\n=== Динамический массив объектов ===");

        Gene[] dynamicArray = new Gene[2];

        dynamicArray[0] = new Gene();
        dynamicArray[1] = new Gene();

        dynamicArray[0].printInfo();
        dynamicArray[1].printInfo();

        System.out.println("\n=== Массив динамических объектов ===");

        Gene[] dynamicGenes = new Gene[2];

        dynamicGenes[0] = new Gene("GeneA", "ATGC");
        dynamicGenes[1] = new Gene("GeneB", "ATGC");

        dynamicGenes[0].printInfo();
        dynamicGenes[1].printInfo();

        System.out.println("\n=== Полиморфизм ===");

        BaseDnaComponent[] components =
        {
            new Gene("InsulinGene", "ATGC"),
            new Promoter("MainPromoter", "TATA"),
            new Terminator("MainTerminator", "TAG")
        };

        for (BaseDnaComponent component : components)
        {
            System.out.println(
                "Тип компонента: " + component.getComponentType()
            );

            component.printInfo();
        }
        System.out.println("\n=== Специфические методы компонентов ===");

        // Активация экспрессии гена.
        ((Gene) components[0]).activateExpression();

        // Активация транскрипции промотора.
        ((Promoter) components[1]).enableTranscription();

        // Завершение транскрипции терминатором.
        ((Terminator) components[2]).terminateTranscription();

        System.out.println("\n=== Состояние компонентов после изменений ===");

        for (BaseDnaComponent component : components)
        {
            component.printInfo();
        }
    System.out.println("\n=== Поверхностное и глубокое копирование ===");

    Gene originalGene = new Gene(
        "CopyGene",
        "ATGC"
    );

    originalGene.activateExpression();

    // Поверхностная копия
    Gene shallowCopy = new Gene(originalGene, false);

    // Глубокая копия
    Gene deepCopy = new Gene(originalGene);

    System.out.println("\nИсходная последовательность:");
    System.out.println(originalGene.getDnaSequenceText());

    // Изменяем последовательность поверхностной копии.
    shallowCopy.updateDnaSequence("GGGG");

    System.out.println("\nПосле изменения поверхностной копии:");
    System.out.println(
        "Оригинал: " + originalGene.getDnaSequenceText()
    );
    System.out.println(
        "Поверхностная копия: " + shallowCopy.getDnaSequenceText()
    );
    System.out.println(
        "Глубокая копия: " + deepCopy.getDnaSequenceText()
    );

    // Изменяем последовательность глубокой копии.
    deepCopy.updateDnaSequence("CCCC");

    System.out.println("\nПосле изменения глубокой копии:");
    System.out.println(
        "Оригинал: " + originalGene.getDnaSequenceText()
    );
    System.out.println(
        "Глубокая копия: " + deepCopy.getDnaSequenceText()
    );

    // Демонстрация сравнения объектов
    System.out.println("\n=== Сравнение объектов ===");

    Gene comparisonGene = new Gene(
        "CopyGene",
        "GGGG"
    );

    System.out.println(
        "Оригинал и отдельный объект равны: "
        + originalGene.equals(comparisonGene)
    );

    System.out.println(
        "Хеш-коды совпадают: "
        + (originalGene.hashCode() == comparisonGene.hashCode())
    );

    System.out.println(
        "Оригинал и копия — один объект: "
        + (originalGene == shallowCopy)
    );

    // Демонстрация this
    System.out.println("\n=== Использование this ===");

    Gene chainedGene = new Gene(
        "ChainedGene",
        "ATGC"
    ).setExpressionActive(true);

    chainedGene.printInfo();

    // Статический счётчик
    System.out.println(
        "Всего создано компонентов ДНК: "
        + BaseDnaComponent.getCreatedCount()
    );

    System.out.println(
        "Демонстрация управляемой памяти завершена"
    );

    }
}
