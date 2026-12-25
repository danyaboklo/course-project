#include "GeneticConstruction.hpp"

#include "Gene.hpp"

#include <iostream>

GeneticConstruction::GeneticConstruction(
    const std::string& name,
    Gene* gene)
    : m_name{ name }
    , m_gene{ gene }
{
    if (m_name.empty())
    {
        std::cout << "Ошибка: имя конструкции не может быть пустым"
                  << std::endl;
    }

    if (m_gene == nullptr)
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

    if (m_gene == nullptr)
    {
        std::cout << "Ошибка: конструкция не содержит ген"
                  << std::endl;
        return false;
    }

    if (!m_gene->Validate())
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

    if (m_gene != nullptr)
    {
        m_gene->PrintInfo();
    }
}
