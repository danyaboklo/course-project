#include "GeneticConstruction.hpp"

#include "BaseDnaComponent.hpp"
#include "Gene.hpp"

#include <iostream>
#include <memory>

GeneticConstruction::GeneticConstruction(
    const std::string& name,
    const std::shared_ptr<Gene>& gene)
    : m_name{ name }
    , m_gene{ gene }
{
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

GeneticConstruction::~GeneticConstruction()
{
    std::cout << "Удалена генетическая конструкция: "
              << m_name
              << std::endl;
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
    if (!CheckConstruction())
    {
        std::cout << "Моделирование конструкции не выполнено"
                  << std::endl;
        return;
    }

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
