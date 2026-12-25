#include "Gene.hpp"

#include <iostream>


Gene::Gene(const std::string& name, const std::string& sequence)
    : m_name{ name },
      m_dnaSequence{ sequence },
      m_expressionActive{ false }
{
    if (!Validate())
    {
        std::cout << "Ошибка: некорректный ген\n";
    }
    else
    {
        std::cout << "Создан ген: "
                  << m_name
                  << std::endl;
    }
}


Gene::~Gene()
{
    std::cout << "Удалён ген: "
              << m_name
              << std::endl;
}

Gene::Gene()
    : Gene("ArrayGene", "ATGC")
{
}


bool Gene::Validate() const
{
    return !m_name.empty() && m_dnaSequence.Validate();
}


void Gene::ActivateExpression()
{
    if (!Validate())
    {
        std::cout << "Ошибка: экспрессия некорректного гена невозможна"
                  << std::endl;
        return;
    }

    m_expressionActive = true;

    std::cout << "Экспрессия гена "
              << m_name
              << " активирована"
              << std::endl;
}


void Gene::DeactivateExpression()
{
    m_expressionActive = false;

    std::cout << "Экспрессия гена "
              << m_name
              << " деактивирована"
              << std::endl;
}


void Gene::PrintInfo() const
{
    std::cout << "Ген: "
              << m_name
              << std::endl;

    std::cout << "Экспрессия: "
              << (m_expressionActive ? "активна" : "неактивна")
              << std::endl;

    m_dnaSequence.PrintSequence();
}
