#pragma once

#include <memory>
#include <string>

class BaseDnaComponent;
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
    std::string m_name{};
    // Наблюдатель: время жизни гена определяют внешние владельцы.
    std::weak_ptr<Gene> m_gene{};

public:
    GeneticConstruction(
        const std::string& name,
        const std::shared_ptr<Gene>& gene);

    ~GeneticConstruction();

    [[nodiscard]] bool CheckConstruction() const;

    void Simulate() const;

    void PrintInfo() const;

    void ReportComponent(const BaseDnaComponent& component) const;
};
