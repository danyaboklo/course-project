#include "GeneticConstruction.hpp"

#include "BaseDnaComponent.hpp"
#include "Gene.hpp"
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
    if (m_name.empty())
    {
        std::cout << "Ошибка: имя конструкции не может быть пустым"
                  << std::endl;
    }

    if (m_gene.expired())
    {
        std::cout << "Ошибка: конструкция не содержит ген"
                  << std::endl;
    }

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
        throw std::invalid_argument("Режим симуляции не задан");
    }

    m_mode = std::move(mode);
}

bool GeneticConstruction::CheckConstruction() const
{
    if (m_name.empty())
    {
        std::cout << "Ошибка: имя конструкции не задано"
                  << std::endl;
        return false;
    }

    const std::shared_ptr<Gene> gene = m_gene.lock();

    if (!gene)
    {
        std::cout << "Ошибка: конструкция не содержит доступный ген"
                  << std::endl;
        return false;
    }

    if (!gene->Validate())
    {
        std::cout << "Ошибка: ген не прошёл проверку"
                  << std::endl;
        return false;
    }

    std::cout << "Проверка конструкции пройдена"
              << std::endl;

    return true;
}

void GeneticConstruction::Simulate() const
{
    const auto gene = m_gene.lock();
    if (!CheckConstruction())
    {
        std::cout << "Моделирование конструкции не выполнено"
                  << std::endl;
        return;
    }

    if (!m_mode)
    {
        throw std::logic_error("Режим симуляции недоступен");
    }

    std::cout << m_mode->Render(*gene) << '\n';
    std::cout << "Моделирование конструкции "
              << m_name
              << " выполнено"
              << std::endl;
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
