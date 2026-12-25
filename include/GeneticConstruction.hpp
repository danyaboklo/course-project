#pragma once

#include <string>

class Gene;

/**
 * @brief Представляет генетическую конструкцию.
 *
 * Использует внешний объект Gene.
 * Связь между классами реализована через агрегацию.
 */
class GeneticConstruction
{
private:
    std::string m_name{};
    // Невладеющий указатель: внешний Gene должен оставаться доступным.
    Gene* m_gene{ nullptr };

public:
    GeneticConstruction(const std::string& name, Gene* gene);

    ~GeneticConstruction();

    bool CheckConstruction() const;

    void Simulate() const;

    void PrintInfo() const;
};
