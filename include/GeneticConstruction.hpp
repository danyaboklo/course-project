
#pragma once

#include <memory>
#include <string>

class Gene;

/**
 * @brief Представляет генетическую конструкцию.
 *
 * Использует внешний объект Gene.
 * Связь между классами реализована через агрегацию.
 * Для хранения ссылки используется weak_ptr,
 * который не управляет временем жизни объекта Gene.
 */
class GeneticConstruction
{
private:
    std::string name_;
    std::weak_ptr<Gene> gene_;

public:
    GeneticConstruction(
        const std::string& name,
        const std::shared_ptr<Gene>& gene
    );

    ~GeneticConstruction();

    bool CheckConstruction() const;

    void Simulate() const;

    void PrintInfo() const;
};
