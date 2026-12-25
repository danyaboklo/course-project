#include "GeneticConstruction.hpp"

#include "BaseDnaComponent.hpp"
#include "Gene.hpp"
#include "GeneticRuleError.hpp"
#include "SimulationModes.hpp"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>

GeneticConstruction::GeneticConstruction(
    const std::string& name,
    const std::shared_ptr<Gene>& gene)
    : GeneticConstruction(name, gene, std::make_unique<SummarySimulation>())
{
}

GeneticConstruction::GeneticConstruction(
    const std::string& name,
    const std::shared_ptr<Gene>& gene,
    std::unique_ptr<ISimulationMode> mode)
    : m_name{ name }
    , m_gene{ gene }
{
    SetSimulationMode(std::move(mode));
    (void)RequireValidGene();

    std::cout << "Создана генетическая конструкция: "
              << m_name
              << std::endl;
}

GeneticConstruction::~GeneticConstruction() noexcept
{
    std::cout << "Удалена генетическая конструкция: "
              << m_name
              << std::endl;
}

void GeneticConstruction::SetSimulationMode(std::unique_ptr<ISimulationMode> mode)
{
    if (!mode)
    {
        throw InvalidConstructionError("Режим симуляции не задан");
    }

    m_mode = std::move(mode);
}

std::shared_ptr<Gene> GeneticConstruction::RequireValidGene() const
{
    if (m_name.empty())
    {
        throw InvalidConstructionError("Имя конструкции не задано");
    }

    const auto gene = m_gene.lock();
    if (!gene)
    {
        throw InvalidConstructionError("Конструкция не содержит доступный ген");
    }
    if (!gene->Validate())
    {
        throw InvalidConstructionError("Ген не прошёл проверку");
    }

    return gene;
}

bool GeneticConstruction::CheckConstruction() const
{
    (void)RequireValidGene();
    std::cout << "Проверка конструкции пройдена\n";
    return true;
}

void GeneticConstruction::Simulate() const
{
    const auto gene = RequireValidGene();
    if (!m_mode)
    {
        throw InvalidConstructionError("Режим симуляции недоступен");
    }

    std::cout << "Проверка конструкции пройдена\n";
    std::cout << m_mode->Render(*gene) << '\n';
    std::cout << "Моделирование конструкции " << m_name << " выполнено\n";
}

void GeneticConstruction::PrintInfo() const
{
    std::cout << "Конструкция: "
              << m_name
              << std::endl;

    const std::shared_ptr<Gene> gene = m_gene.lock();

    if (gene)
    {
        gene->PrintInfo();
    }
    else
    {
        std::cout << "Связанный ген больше не существует"
                  << std::endl;
    }
}

void GeneticConstruction::ReportComponent(const BaseDnaComponent& component) const
{
    std::cout << "Конструкция " << m_name << " получила компонент:\n"
              << component.Describe() << '\n';
}
