#include "SimulationModes.hpp"

#include "Gene.hpp"

std::string SummarySimulation::Render(const Gene& gene) const
{
    return "Краткий режим: " + gene.GetName();
}

std::string DetailedSimulation::Render(const Gene& gene) const
{
    return "Подробный режим: " + gene.GetName() +
           ", длина строки: " + std::to_string(gene.GetDnaSequenceText().size()) +
           ", активность: " + (gene.IsExpressionActive() ? "да" : "нет");
}
