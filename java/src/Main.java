import java.io.IOException;
import java.lang.ref.Reference;
import java.lang.ref.WeakReference;
import java.util.Arrays;

public class Main {
    private static final Gene staticGene = new Gene("StaticGene", "ATGC");

    public static void main(String[] args) throws IOException, InterruptedException {
        System.out.println("=== Статический объект ===");
        staticGene.printInfo();

        System.out.println("\n=== Композиция ===");
        Gene gene = new Gene("FluorescentProtein", "ATGC");
        gene.printInfo();
        gene.activateExpression();
        gene.deactivateExpression();

        System.out.println("\n=== Агрегация ===");
        Gene externalGene = new Gene("Insulin", "ATGC");
        GeneticConstruction construction = new GeneticConstruction("Medical construction", externalGene);
        construction.printInfo();
        construction.simulate();
        externalGene.sendTo(construction);

        System.out.println("\n=== Проверка правила ===");
        DnaSequence correct = new DnaSequence("ATGC");
        System.out.println("Содержит TGC: " + (correct.containsMotif("TGC") ? "да" : "нет"));
        runRuleAction("Корректная последовательность", () -> correct.setSequence("GGGG"));
        runRuleAction("Некорректная последовательность", () -> {
            new DnaSequence("ATGX");
        });
        runRuleAction("Пустое имя гена", () -> {
            new Gene("", "ATGC");
        });
        runRuleAction("Конструкция без гена", () -> {
            new GeneticConstruction("Empty construction", null).simulate();
        });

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

        System.out.println("\n=== Агрегация и время жизни объекта ===");
        Gene aggregatedGene = new Gene("AggregatedGene", "ATGC");
        GeneticConstruction aggregatedConstruction = new GeneticConstruction("Aggregated construction", aggregatedGene);
        aggregatedGene = null;
        System.out.println("Исходная ссылка удалена: " + (aggregatedGene == null));
        aggregatedConstruction.printInfo();
        aggregatedConstruction.simulate();

        System.out.println("\n=== Массив объектов ===");
        Gene[] genes = { new Gene("Gene1", "ATGC"), new Gene("Gene2", "ATGC") };
        for (Gene item : genes) {
            item.printInfo();
        }

        System.out.println("\n=== Полиморфизм ===");
        Gene insulinGene = new Gene("InsulinGene", "ATGC");
        Promoter promoter = new Promoter("MainPromoter", "TATA");
        Terminator terminator = new Terminator("MainTerminator", "TAG");
        BaseDnaComponent[] components = { insulinGene, promoter, terminator };

        for (BaseDnaComponent component : components) {
            System.out.println("Тип компонента: " + component.getComponentType());
            component.printInfo();
        }

        System.out.println("\n=== Специфические методы компонентов ===");
        insulinGene.activateExpression();
        promoter.enableTranscription();
        terminator.terminateTranscription();
        for (BaseDnaComponent component : components) {
            component.printInfo();
        }

        System.out.println("\n=== Поверхностное и глубокое копирование ===");
        Gene originalGene = new Gene("CopyGene", "ATGC");
        originalGene.activateExpression();
        Gene shallowCopy = new Gene(originalGene, false);
        Gene deepCopy = new Gene(originalGene);
        shallowCopy.updateDnaSequence("GGGG");
        System.out.println("После изменения поверхностной копии:");
        System.out.println("Оригинал: " + originalGene.getDnaSequenceText());
        System.out.println("Поверхностная копия: " + shallowCopy.getDnaSequenceText());
        System.out.println("Глубокая копия: " + deepCopy.getDnaSequenceText());
        deepCopy.updateDnaSequence("CCCC");
        System.out.println("После изменения глубокой копии:");
        System.out.println("Оригинал: " + originalGene.getDnaSequenceText());
        System.out.println("Глубокая копия: " + deepCopy.getDnaSequenceText());

        System.out.println("\n=== Сравнение объектов ===");
        Gene comparisonGene = new Gene("CopyGene", "GGGG");
        System.out.println("Оригинал и отдельный объект равны: " + originalGene.equals(comparisonGene));
        System.out.println("Хеш-коды совпадают: " + (originalGene.hashCode() == comparisonGene.hashCode()));
        System.out.println("Оригинал и копия — один объект: " + (originalGene == shallowCopy));

        System.out.println("\n=== Использование this ===");
        Gene chainedGene = new Gene().setExpressionActive(true);
        chainedGene.printInfo();
        System.out.println("Всего создано компонентов ДНК: " + BaseDnaComponent.getCreatedCount());
        System.out.println("\n=== Интерфейс и связывание ===");
        Gene interfaceGene = new Gene("InterfaceGene", "ATGC");
        Promoter interfacePromoter = new Promoter("InterfacePromoter", "TATA");
        Terminator interfaceTerminator = new Terminator("InterfaceTerminator", "TAG");
        BaseDnaComponent base = interfaceGene;

        System.out.println("Раннее связывание (база): " + BaseDnaComponent.getKind());
        System.out.println("Раннее связывание (наследник): " + Gene.getKind());
        System.out.println("Позднее связывание: " + base.getComponentType());

        BaseDnaComponent[] items = { interfaceGene, interfacePromoter, interfaceTerminator };
        for (BaseDnaComponent item : items) {
            tryActivate(item);
        }

        System.out.println("\n=== Сортировка Comparable ===");
        Gene[] orderedGenes = { new Gene("Zeta", "ATGC"), new Gene("Alpha", "ATGC") };
        Arrays.sort(orderedGenes);
        for (Gene item : orderedGenes) {
            System.out.println(item.getName());
        }

        System.out.println("\n=== Динамическое конфигурирование ===");
        Gene modelGene = new Gene("ModelGene", "ATGC");
        GeneticConstruction model = new GeneticConstruction("Model", modelGene, new SummarySimulation());
        model.simulate();
        model.setSimulationMode(new DetailedSimulation());
        model.simulate();

        demonstrateStaticPolymorphism();
        System.out.println("Демонстрация лабораторной работы № 6 завершена");
    }

    private static void demonstrateStaticPolymorphism() {
        System.out.println("\n=== Перегрузка поиска ===");
        DnaSequence sample = new DnaSequence("ATGC");
        System.out.println("Символ A: " + sample.containsMotif('A'));
        System.out.println("Фрагмент TG: " + sample.containsMotif("TG"));

        System.out.println("\n=== Операции с длиной ===");
        Gene gene = new Gene("CatalogGene", "ATGC");
        Promoter promoter = new Promoter("CatalogPromoter", "TAT");
        Terminator terminator = new Terminator("CatalogTerminator", "TAG");
        SequenceLength first = new SequenceLength(gene.getDnaSequenceText().length());
        SequenceLength second = new SequenceLength(promoter.getDnaSequenceText().length());

        SequenceLength total = first.plus(second);
        System.out.println(first + " + " + second + " = " + total);
        total = total.plus(new SequenceLength(2));
        System.out.println("После plus(2): " + total);
        System.out.println("Длины равны: " + first.equals(new SequenceLength(4)));
        System.out.println("Первая больше второй: " + (first.compareTo(second) > 0));
        System.out.println("Форматирование в пакете: " + SequenceLengthFormatter.format(total));

        System.out.println("\n=== Вывод через базовую ссылку ===");
        BaseDnaComponent[] components = { gene, promoter, terminator };
        for (BaseDnaComponent component : components) {
            System.out.println(component);
        }

        System.out.println("\n=== Обобщённый расчёт ===");
        System.out.println("Доля компонентов: " + ModelStatistics.percentage(2, 4) + "%");
        System.out.println("Доля условного показателя: " + ModelStatistics.percentage(1.5, 6.0) + "%");
        // ModelStatistics.percentage("1", "2");

        System.out.println("\n=== Обобщённый каталог ===");
        ComponentCatalog<Gene> genes = new ComponentCatalog<>();
        genes.add(gene);
        genes.get(0).activateExpression();

        ComponentCatalog<Promoter> promoters = new ComponentCatalog<>();
        promoters.add(promoter);
        System.out.println("Гены: " + genes.countActive() + " из " + genes.size());
        System.out.println("Промоторы: " + promoters.countActive() + " из " + promoters.size());

        ComponentCatalog<Activatable> activeComponents = new ComponentCatalog<>();
        activeComponents.takeAll(genes);
        activeComponents.takeAll(promoters);
        System.out.println("Общий каталог: " + activeComponents.size());
        System.out.println("Активные: " + activeComponents.countActive());
        System.out.println("Исходные каталоги: " + genes.size() + ", " + promoters.size());
        // ComponentCatalog<Terminator> invalid;
    }

    private static void runRuleAction(String title, Runnable action) {
        System.out.println(title);
        try {
            action.run();
            System.out.println("Действие выполнено");
        } catch (InvalidSequenceException error) {
            System.out.println("Отклонена последовательность: " + error.getMessage());
        } catch (InvalidConstructionException error) {
            System.out.println("Моделирование отменено: " + error.getMessage());
        } catch (GeneticRuleException error) {
            System.out.println("Нарушено правило: " + error.getMessage());
        } finally {
            System.out.println("Попытка завершена: " + title);
        }
    }

    private static void activateAndReport(Activatable component) {
        component.activate();
        System.out.println("Активен через интерфейс: " + (component.isActive() ? "да" : "нет"));
        component.deactivate();
    }

    private static void tryActivate(BaseDnaComponent component) {
        if (component instanceof Activatable activatable) {
            activateAndReport(activatable);
        } else {
            System.out.println(component.getName() + ": активация не предусмотрена");
        }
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
