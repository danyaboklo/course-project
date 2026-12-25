#include "Gene.hpp"

#include <iostream>
#include <memory>
#include <utility>

Gene::Gene()
    : Gene("ArrayGene", "ATGC")
{
}

Gene::Gene(std::string name, std::string sequence)
    : BaseDnaComponent(std::move(name), std::move(sequence))
    , m_expressionActive{ false }
{
    if (Validate())
    {
        std::cout << "Создан ген: " << GetName() << '\n';
    }
    else
    {
        std::cout << "Ошибка: некорректный ген\n";
    }
}

Gene::Gene(const Gene& other)
    : BaseDnaComponent(other)
    , m_expressionActive{ other.m_expressionActive }
{
    std::cout << "Создана глубокая копия гена: " << GetName() << '\n';
}

Gene::Gene(const Gene& other, CopyMode copyMode)
    : BaseDnaComponent(other, copyMode)
    , m_expressionActive{ other.m_expressionActive }
{
    std::cout << "Создана копия гена: " << GetName() << '\n';
}

Gene::Gene(Gene&& other) noexcept
    : BaseDnaComponent(std::move(other))
    , m_expressionActive{ std::exchange(other.m_expressionActive, false) }
{
    std::cout << "Перемещён ген: " << GetName() << '\n';
}

Gene& Gene::operator=(const Gene& other)
{
    if (this == &other)
    {
        std::cout << "Самоприсваивание гена: " << GetName() << '\n';
        return *this;
    }

    BaseDnaComponent::operator=(other);
    m_expressionActive = other.m_expressionActive;
    return *this;
}

Gene& Gene::operator=(Gene&& other) noexcept
{
    if (this != &other)
    {
        BaseDnaComponent::operator=(std::move(other));
        m_expressionActive = std::exchange(other.m_expressionActive, false);
    }

    return *this;
}

Gene::~Gene()
{
    if (IsMovedFrom())
    {
        std::cout << "Удалён перемещённый объект гена\n";
    }
    else
    {
        std::cout << "Удалён ген: " << GetName() << '\n';
    }
}

std::string Gene::GetComponentType() const
{
    return "Ген";
}

std::string Gene::Describe() const
{
    return Header() + "\nПоследовательность ДНК: " + GetDnaSequenceText() +
           "\nЭкспрессия: " +
           (m_expressionActive ? "активна" : "неактивна");
}

std::unique_ptr<BaseDnaComponent> Gene::Clone() const
{
    return std::make_unique<Gene>(*this);
}

void Gene::ActivateExpression()
{
    if (!Validate())
    {
        std::cout << "Ошибка: экспрессия некорректного гена невозможна\n";
        return;
    }

    m_expressionActive = true;
    std::cout << "Экспрессия гена " << GetName() << " активирована\n";
}

void Gene::DeactivateExpression()
{
    m_expressionActive = false;
    std::cout << "Экспрессия гена " << GetName() << " деактивирована\n";
}

bool Gene::IsExpressionActive() const
{
    return m_expressionActive;
}

void Gene::Activate()
{
    ActivateExpression();
}

void Gene::Deactivate()
{
    DeactivateExpression();
}

bool Gene::IsActive() const
{
    return IsExpressionActive();
}
