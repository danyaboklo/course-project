#include "BaseDnaComponent.hpp"
#include "DnaSequence.hpp"
#include "ComponentCatalog.hpp"
#include "CollectionsDemo.hpp"
#include "Percentage.hpp"
#include "SequenceLength.hpp"
#include "Gene.hpp"
#include "IActivatable.hpp"
#include "SimulationModes.hpp"
#include "GeneticConstruction.hpp"
#include "GeneticRuleError.hpp"
#include "Promoter.hpp"
#include "Terminator.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <utility>

namespace
{
template<typename Action>
void RunRuleAction(const char* title, Action action)
{
    std::cout << title << '\n';
    try
    {
        action();
        std::cout << "Действие выполнено\n";
    }
    catch (const InvalidSequenceError& error)
    {
        std::cout << "Отклонена последовательность: " << error.what() << '\n';
    }
    catch (const InvalidConstructionError& error)
    {
        std::cout << "Моделирование отменено: " << error.what() << '\n';
    }
    catch (const GeneticRuleError& error)
    {
        std::cout << "Нарушено правило: " << error.what() << '\n';
    }
}

void ActivateAndReport(IActivatable& component)
{
    component.Activate();
    std::cout << "Активен через интерфейс: "
              << (component.IsActive() ? "да" : "нет") << '\n';
    component.Deactivate();
}

void TryActivate(BaseDnaComponent& component)
{
    if (auto* activatable = dynamic_cast<IActivatable*>(&component))
    {
        ActivateAndReport(*activatable);
    }
    else
    {
        std::cout << component.GetName() << ": активация не предусмотрена\n";
    }
}
void DemonstrateStaticPolymorphism()
{
    std::cout << "\n=== Перегрузка поиска ===\n";
    DnaSequence sample("ATGC");

    std::cout << std::boolalpha;
    std::cout << "Символ A: " << sample.ContainsMotif('A') << '\n';
    std::cout << "Фрагмент TG: " << sample.ContainsMotif("TG") << '\n';

    std::cout << "\n=== Операции с длиной ===\n";
    Gene gene("CatalogGene", "ATGC");
    Promoter promoter("CatalogPromoter", "TAT");
    Terminator terminator("CatalogTerminator", "TAG");
    const SequenceLength first{ static_cast<std::int64_t>(gene.GetDnaSequenceText().size()) };
    const SequenceLength second{ static_cast<std::int64_t>(promoter.GetDnaSequenceText().size()) };

    auto total = first + second;
    std::cout << first << " + " << second << " = " << total << '\n';
    total += SequenceLength{ 2 };
    std::cout << "После += 2: " << total << '\n';
    std::cout << "Длины равны: " << (first == SequenceLength{ 4 }) << '\n';
    std::cout << "Первая больше второй: " << (first > second) << '\n';

    std::cout << "\n=== Вывод через базовую ссылку ===\n";
    const std::array<const BaseDnaComponent*, 3> components{ &gene, &promoter, &terminator };
    std::ranges::for_each(components, [](const auto* component)
    {
        std::cout << *component << '\n';
    });

    std::cout << "\n=== Числовой шаблон ===\n";
    std::cout << "Доля компонентов: " << Percentage(2, 4) << "%\n";
    std::cout << "Доля условного показателя: " << Percentage(1.5, 6.0) << "%\n";
    // std::cout << Percentage(std::string{ "1" }, std::string{ "2" }) << '\n';

    std::cout << "\n=== Шаблонный каталог ===\n";
    ComponentCatalog<Gene> genes;
    genes.Add(std::make_unique<Gene>(gene));
    genes.Get(0).ActivateExpression();

    ComponentCatalog<Promoter> promoters;
    promoters.Add(std::make_unique<Promoter>(promoter));
    std::cout << "Гены: " << genes.CountActive() << " из " << genes.Size() << '\n';
    std::cout << "Промоторы: " << promoters.CountActive() << " из " << promoters.Size() << '\n';

    ComponentCatalog<IActivatable> activeComponents;
    activeComponents.TakeAll(genes);
    activeComponents.TakeAll(promoters);
    std::cout << "Общий каталог: " << activeComponents.Size() << '\n';
    std::cout << "Активные: " << activeComponents.CountActive() << '\n';
    std::cout << "Исходные каталоги: " << genes.Size() << ", " << promoters.Size() << '\n';
    // ComponentCatalog<Terminator> invalid;
    std::cout << std::noboolalpha;
}
} // namespace

int main()
{
    std::cout << "=== Статический объект ===\n";
    static Gene staticGene("StaticGene", "ATGC");
    staticGene.PrintInfo();

    std::cout << "\n=== Композиция ===\n";
    {
        Gene gene("FluorescentProtein", "ATGC");
        gene.PrintInfo();
        gene.ActivateExpression();
        gene.DeactivateExpression();
    }

    std::cout << "\n=== Агрегация и shared_ptr ===\n";
    auto externalGene = std::make_shared<Gene>("Insulin", "ATGC");
    std::cout << "Количество владельцев: " << externalGene.use_count() << '\n';
    {
        GeneticConstruction construction("Medical construction", externalGene);
        std::cout << "Количество владельцев после передачи в конструкцию: "
                  << externalGene.use_count() << '\n';
        construction.PrintInfo();
        construction.Simulate();
        externalGene->SendTo(construction);

        {
            auto sharedGeneCopy = externalGene;
            std::cout << "Количество владельцев после копирования: "
                      << externalGene.use_count() << '\n';
        }
        std::cout << "Количество владельцев после уничтожения копии: "
                  << externalGene.use_count() << '\n';
    }

    std::cout << "Ген всё ещё существует:\n";
    externalGene->PrintInfo();
    std::cout << "Сброс последнего владельца Insulin:\n";
    externalGene.reset();

    std::cout << "\n=== weak_ptr ===\n";
    {
        auto temporaryGene = std::make_shared<Gene>("TemporaryGene", "ATGC");
        GeneticConstruction temporaryConstruction("Temporary construction", temporaryGene);

        // PrintInfo и Simulate получают временного владельца через lock().
        temporaryConstruction.PrintInfo();
        temporaryConstruction.Simulate();
        temporaryGene.reset();

        // После уничтожения гена lock() больше не даёт доступа к объекту.
        temporaryConstruction.PrintInfo();
        RunRuleAction("Проверка после утраты гена", [&]
        {
            temporaryConstruction.Simulate();
        });
    }

    std::cout << "\n=== Проверка правила ===\n";
    {
        DnaSequence correct("ATGC");
        std::cout << "Содержит TGC: " << (correct.ContainsMotif("TGC") ? "да" : "нет") << '\n';
        RunRuleAction("Корректная последовательность", [&]
        {
            correct.SetSequence("GGGG");
        });
        RunRuleAction("Некорректная последовательность", []
        {
            DnaSequence incorrect("ATGX");
        });
        RunRuleAction("Пустое имя гена", []
        {
            Gene unnamed("", "ATGC");
        });
        RunRuleAction("Конструкция без гена", []
        {
            GeneticConstruction emptyConstruction("Empty construction", {});
            emptyConstruction.Simulate();
        });
        RunRuleAction("Активация перемещённого гена", []
        {
            Gene source("Source", "ATGC");
            Gene target(std::move(source));
            source.ActivateExpression();
        });
    }

    std::cout << "\n=== Уникальное владение ===\n";
    {
        auto dynamicGene = std::make_unique<Gene>("DynamicGene", "ATGC");
        dynamicGene->PrintInfo();
        {
            auto transferredGene = std::move(dynamicGene);
            if (!dynamicGene)
            {
                std::cout << "Исходный unique_ptr пуст после передачи владения\n";
            }
            transferredGene->PrintInfo();
        }
        std::cout << "Объект, переданный через move, уничтожен при выходе из блока\n";
    }

    std::cout << "\n=== Массив объектов ===\n";
    const std::array<Gene, 2> genes{
        Gene{ "Gene1", "ATGC" },
        Gene{ "Gene2", "ATGC" }
    };
    std::ranges::for_each(genes, [](const Gene& gene) { gene.PrintInfo(); });

    std::cout << "\n=== Вектор объектов ===\n";
    {
        const std::vector<Gene> dynamicArray(2);
        std::ranges::for_each(dynamicArray, [](const Gene& gene) { gene.PrintInfo(); });
    }

    std::cout << "\n=== Вектор динамических объектов ===\n";
    {
        // Вектор владеет умными указателями, каждый указатель — своим геном.
        std::vector<std::unique_ptr<Gene>> dynamicGenes;
        dynamicGenes.push_back(std::make_unique<Gene>("GeneA", "ATGC"));
        dynamicGenes.push_back(std::make_unique<Gene>("GeneB", "ATGC"));
        std::ranges::for_each(dynamicGenes, [](const auto& gene) { gene->PrintInfo(); });
    }

    std::cout << "\n=== Абстрактный базовый класс и полиморфизм ===\n";
    std::vector<std::unique_ptr<BaseDnaComponent>> components;
    components.push_back(std::make_unique<Gene>("InsulinGene", "ATGC"));
    components.push_back(std::make_unique<Promoter>("MainPromoter", "TATA"));
    components.push_back(std::make_unique<Terminator>("MainTerminator", "TAG"));

    std::ranges::for_each(components, [](const auto& component)
    {
        std::cout << "Тип компонента: " << component->GetComponentType() << '\n';
        component->PrintInfo();
    });

    std::cout << "\n=== Специфические методы наследников ===\n";
    Gene insulinGene("ExpressionGene", "ATGC");
    Promoter promoter("ExpressionPromoter", "TATA");
    Terminator terminator("ExpressionTerminator", "TAG");
    insulinGene.ActivateExpression();
    promoter.EnableTranscription();
    terminator.TerminateTranscription();
    insulinGene.PrintInfo();
    promoter.PrintInfo();
    terminator.PrintInfo();

    std::cout << "\n=== Конструкторы: по умолчанию, копирования и перемещения ===\n";
    Gene defaultGene;
    Gene parameterizedGene("ParameterizedGene", "ATGC");
    Gene copiedGene(parameterizedGene);
    Gene movedGene(std::move(copiedGene));
    movedGene.PrintInfo();

    std::cout << "\n=== Поверхностное и глубокое копирование ===\n";
    Gene originalGene("CopyGene", "ATGC");
    Gene shallowCopy(originalGene, CopyMode::eShallow);
    Gene deepCopy(originalGene);

    shallowCopy.UpdateDnaSequence("GGGG");
    std::cout << "После изменения поверхностной копии:\n";
    std::cout << "Оригинал: " << originalGene.GetDnaSequenceText() << '\n';
    std::cout << "Поверхностная копия: " << shallowCopy.GetDnaSequenceText() << '\n';
    std::cout << "Глубокая копия: " << deepCopy.GetDnaSequenceText() << '\n';

    deepCopy.UpdateDnaSequence("CCCC");
    std::cout << "После изменения глубокой копии:\n";
    std::cout << "Оригинал: " << originalGene.GetDnaSequenceText() << '\n';
    std::cout << "Глубокая копия: " << deepCopy.GetDnaSequenceText() << '\n';

    std::cout << "\n=== Клонирование через указатель на базовый класс ===\n";
    std::unique_ptr<BaseDnaComponent> originalComponent =
        std::make_unique<Promoter>("ClonePromoter", "TATA");
    std::unique_ptr<BaseDnaComponent> clonedComponent = originalComponent->Clone();
    clonedComponent->UpdateDnaSequence("GGGG");
    std::cout << "Исходный объект:\n";
    originalComponent->PrintInfo();
    std::cout << "Клон:\n";
    clonedComponent->PrintInfo();

    std::cout << "\n=== Виртуальный деструктор ===\n";
    {
        std::unique_ptr<BaseDnaComponent> polymorphicObject =
            std::make_unique<Terminator>("TemporaryTerminator", "TAG");
        polymorphicObject.reset();
    }

    std::cout << "\n=== Обработка строк std::string ===\n";
    const std::string label =
        "Компонент: " + originalGene.GetName() + " / " +
        originalGene.GetDnaSequenceText();
    std::cout << "Конкатенация: " << label << '\n';

    const std::size_t position = label.find("CopyGene");
    if (position != std::string::npos)
    {
        const std::string fragment = label.substr(position, originalGene.GetName().size());
        std::cout << "Найденная подстрока: " << fragment << '\n';
    }

    std::cout << "Сравнение строк: "
              << (originalGene.GetName() == std::string("CopyGene")
                      ? "названия совпадают"
                      : "названия различаются")
              << '\n';

    std::cout << "\n=== Перемещение промотора и терминатора ===\n";

    Promoter sourcePromoter("SourcePromoter", "TATA");
    sourcePromoter.EnableTranscription();

    Promoter movedPromoter(std::move(sourcePromoter));
    movedPromoter.PrintInfo();

    std::cout << "Исходный промотор прошёл проверку: "
            << (sourcePromoter.Validate() ? "да" : "нет") << '\n';

    Terminator sourceTerminator("SourceTerminator", "TAG");
    sourceTerminator.TerminateTranscription();

    Terminator movedTerminator(std::move(sourceTerminator));
    movedTerminator.PrintInfo();

    std::cout << "Исходный терминатор прошёл проверку: "
            << (sourceTerminator.Validate() ? "да" : "нет") << '\n';

    std::cout << "\n=== Перемещающее присваивание промотора и терминатора ===\n";

    Promoter promoterSource("PromoterMoveSource", "TATA");
    Promoter promoterTarget("PromoterMoveTarget", "ATGC");

    promoterSource.EnableTranscription();
    promoterTarget = std::move(promoterSource);

    std::cout << "Промотор после перемещения:\n";
    promoterTarget.PrintInfo();

    std::cout << "Исходный промотор прошёл проверку: "
            << (promoterSource.Validate() ? "да" : "нет") << '\n';

    Terminator terminatorSource("TerminatorMoveSource", "TAG");
    Terminator terminatorTarget("TerminatorMoveTarget", "TGA");

    terminatorSource.TerminateTranscription();
    terminatorTarget = std::move(terminatorSource);

    std::cout << "Терминатор после перемещения:\n";
    terminatorTarget.PrintInfo();

    std::cout << "Исходный терминатор прошёл проверку: "
            << (terminatorSource.Validate() ? "да" : "нет") << '\n';

    std::cout << "\n=== Использование this и операторов присваивания ===\n";
    originalGene = originalGene; // проверка самоприсваивания

    Gene firstGene("FirstGene", "AAAA");
    Gene secondGene("SecondGene", "GGGG");
    Gene thirdGene("ThirdGene", "CCCC");
    firstGene = secondGene = thirdGene; // демонстрация возврата *this
    firstGene.UpdateDnaSequence("ATGC");
    std::cout << "После изменения firstGene второй ген: " << secondGene.GetDnaSequenceText() << '\n';
    firstGene.PrintInfo();
    std::cout << "\n=== Перемещающее присваивание ===\n";

    Gene moveSource("MoveSource", "ATGC");
    Gene moveTarget("MoveTarget", "GGGG");

    moveSource.ActivateExpression();

    moveTarget = std::move(moveSource);

    std::cout << "Целевой объект после перемещения:\n";
    moveTarget.PrintInfo();

    std::cout << "Исходный объект после перемещения прошёл проверку: "
            << (moveSource.Validate() ? "да" : "нет")
            << '\n';

    std::cout << "Экспрессия исходного объекта: "
            << (moveSource.IsExpressionActive() ? "активна" : "неактивна")
            << '\n';

    std::cout << "\nВсего создано компонентов ДНК: "
              << BaseDnaComponent::GetCreatedCount() << '\n';
    std::cout << "\n=== Интерфейс и связывание ===\n";
    Gene interfaceGene("InterfaceGene", "ATGC");
    Promoter interfacePromoter("InterfacePromoter", "TATA");
    Terminator interfaceTerminator("InterfaceTerminator", "TAG");
    BaseDnaComponent& base = interfaceGene;

    std::cout << "Раннее связывание (база): " << base.GetKind() << '\n';
    std::cout << "Раннее связывание (наследник): " << interfaceGene.GetKind() << '\n';
    std::cout << "Позднее связывание: " << base.GetComponentType() << '\n';

    const std::array<BaseDnaComponent*, 3> items{ &interfaceGene, &interfacePromoter, &interfaceTerminator };
    std::ranges::for_each(items, [](auto* item) { TryActivate(*item); });

    std::cout << "\n=== Динамическое конфигурирование ===\n";
    auto modelGene = std::make_shared<Gene>("ModelGene", "ATGC");
    GeneticConstruction model("Model", modelGene, std::make_unique<SummarySimulation>());
    model.Simulate();
    model.SetSimulationMode(std::make_unique<DetailedSimulation>());
    model.Simulate();

    DemonstrateStaticPolymorphism();
    DemonstrateCollections();
    std::cout << "Демонстрация лабораторной работы № 7 завершена\n";

    return 0;
}
