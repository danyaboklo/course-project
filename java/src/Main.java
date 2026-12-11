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



        System.out.println("\n=== Сборщик мусора ===");

        Gene temporaryGene = new Gene(
            "TemporaryGene",
            "ATGC"
        );

        GeneticConstruction temporaryConstruction =
            new GeneticConstruction(
                "Temporary construction",
                temporaryGene
            );

        // Удаляем последнюю сильную ссылку на Gene.
        temporaryGene = null;

        // Запрашиваем запуск сборщика мусора.
        System.gc();

        // Проверяем состояние слабой ссылки внутри конструкции.
        temporaryConstruction.checkConstruction();
        temporaryConstruction.printInfo();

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

        System.out.println(
            "Демонстрация управляемой памяти завершена"
        );
    }
}
