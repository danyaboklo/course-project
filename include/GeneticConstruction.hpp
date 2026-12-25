#pragma once

#include "ISimulationMode.hpp"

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
    std::unique_ptr<ISimulationMode> m_mode{};

    [[nodiscard]] std::shared_ptr<Gene> RequireValidGene() const;

public:
    GeneticConstruction(
        const std::string& name,
        const std::shared_ptr<Gene>& gene);

    GeneticConstruction(
        const std::string& name,
        const std::shared_ptr<Gene>& gene,
        std::unique_ptr<ISimulationMode> mode);

    GeneticConstruction(const GeneticConstruction&) = delete;
    GeneticConstruction& operator=(const GeneticConstruction&) = delete;

    GeneticConstruction(GeneticConstruction&&) noexcept = default;
    GeneticConstruction& operator=(GeneticConstruction&&) noexcept = default;

    ~GeneticConstruction() noexcept;

    void SetSimulationMode(std::unique_ptr<ISimulationMode> mode);

    [[nodiscard]] bool CheckConstruction() const;

    void Simulate() const;

    void PrintInfo() const;

    void ReportComponent(const BaseDnaComponent& component) const;
};
