#include "DnaSequence.hpp"
#include "Gene.hpp"
#include "GeneticConstruction.hpp"

#include <iostream>
#include <memory>
#include <utility>


int main()
{
    std::cout << "=== Статический объект ===\n";

    static Gene staticGene(
        "StaticGene",
        "ATGC"
    );

    staticGene.PrintInfo();


    std::cout << "\n=== Композиция ===\n";

    // Демонстрация композиции:
    // DnaSequence является частью Gene и уничтожается вместе с ним.
    {
        Gene gene(
            "FluorescentProtein",
            "ATGC"
        );

        gene.PrintInfo();
        gene.ActivateExpression();
        gene.DeactivateExpression();
    }


    std::cout << "\n=== Агрегация ===\n";

    // Создаём внешний объект Gene через shared_ptr.
    std::shared_ptr<Gene> externalGene =
        std::make_shared<Gene>("Insulin", "ATGC");

    std::cout << "Количество владельцев: "
            << externalGene.use_count()
            << std::endl;

    {
        GeneticConstruction construction(
            "Medical construction",
            externalGene
        );

        // weak_ptr внутри конструкции не увеличивает счётчик владельцев.
        std::cout << "Количество владельцев после передачи в конструкцию: "
                << externalGene.use_count()
                << std::endl;

        construction.CheckConstruction();
        construction.PrintInfo();
        construction.Simulate();

        // Демонстрация копирования shared_ptr.
        {
            std::shared_ptr<Gene> sharedGeneCopy = externalGene;

            std::cout << "Количество владельцев после копирования: "
                      << externalGene.use_count()
                      << std::endl;
        }

        // После уничтожения копии счётчик уменьшается.
        std::cout << "Количество владельцев после уничтожения копии: "
                << externalGene.use_count()
                << std::endl;
    }


    // Конструкция уничтожена, но Gene продолжает существовать.
    std::cout << "Ген всё ещё существует:\n";

    externalGene->PrintInfo();


    // Демонстрация работы weak_ptr после уничтожения объекта.
    {
        std::shared_ptr<Gene> temporaryGene =
            std::make_shared<Gene>("TemporaryGene", "ATGC");

        GeneticConstruction temporaryConstruction(
            "Temporary construction",
            temporaryGene
        );

        // Уничтожаем последнего владельца Gene.
        temporaryGene.reset();

        // weak_ptr больше не может получить доступ к Gene.
        temporaryConstruction.CheckConstruction();
        temporaryConstruction.PrintInfo();
    }


        std::cout << "\n=== Уникальное владение ===\n";

        {
            std::unique_ptr<Gene> dynamicGene =
                std::make_unique<Gene>("DynamicGene", "ATGC");

            dynamicGene->PrintInfo();

            // Передача владения через std::move.
            {
                std::unique_ptr<Gene> transferredGene =
                    std::move(dynamicGene);

                if (!dynamicGene)
                {
                    std::cout << "Исходный unique_ptr пуст после передачи владения"
                            << std::endl;
                }

                transferredGene->PrintInfo();

            } // Здесь объект Gene автоматически уничтожается.

            std::cout << "Объект, переданный через move, уничтожен при выходе из блока"
                    << std::endl;
        }



    std::cout << "\n=== Массив объектов ===\n";

    // Локальный массив объектов класса.
    Gene genes[2] =
    {
        {"Gene1", "ATGC"},
        {"Gene2", "ATGC"}
    };

    genes[0].PrintInfo();
    genes[1].PrintInfo();


    std::cout << "\n=== Динамический массив объектов ===\n";

    // Динамический массив объектов класса.
    std::unique_ptr<Gene[]> dynamicArray =
        std::make_unique<Gene[]>(2);
    dynamicArray[0].PrintInfo();
    dynamicArray[1].PrintInfo();


    std::cout << "\n=== Массив динамических объектов ===\n";

    // Массив указателей на динамически созданные объекты.
    std::unique_ptr<Gene> dynamicGenes[2];

    dynamicGenes[0] = std::make_unique<Gene>("GeneA", "ATGC");
    dynamicGenes[1] = std::make_unique<Gene>("GeneB", "ATGC");


    dynamicGenes[0]->PrintInfo();
    dynamicGenes[1]->PrintInfo();

    return 0;
}
