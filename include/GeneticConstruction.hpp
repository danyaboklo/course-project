#pragma once

#include <memory>
#include <string>

class BaseDnaComponent;
class Gene;

/**
 * @brief Представляет генетическую конструкцию.
 *
 * Использует внешний объект Gene. Связь реализована через агрегацию.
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

    GeneticConstruction(const GeneticConstruction& other) = default;

    GeneticConstruction(GeneticConstruction&& other) noexcept = default;

    GeneticConstruction& operator=(const GeneticConstruction& other) = default;

    GeneticConstruction& operator=(GeneticConstruction&& other) noexcept = default;

    ~GeneticConstruction();

    bool CheckConstruction() const;

    void Simulate() const;

    void PrintInfo() const;

    void ReportComponent(const BaseDnaComponent& component) const;
};
