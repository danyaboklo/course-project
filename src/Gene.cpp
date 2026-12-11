#include "Gene.hpp"

#include <iostream>
#include <memory>
#include <utility>

Gene::Gene()
    : Gene("ArrayGene", "ATGC")
{
}

Gene::Gene(std::string name, std::string sequence)
    : BaseDnaComponent(std::move(name), std::move(sequence)),
      expressionActive_{ false }
{
    std::cout << "Создан ген: " << GetName() << '\n';
}

Gene::Gene(const Gene& other)
    : BaseDnaComponent(other),
      expressionActive_{ other.expressionActive_ }
{
    std::cout << "Создана глубокая копия гена: " << GetName() << '\n';
}

Gene::Gene(const Gene& other, CopyMode copyMode)
    : BaseDnaComponent(other, copyMode),
      expressionActive_{ other.expressionActive_ }
{
    std::cout << "Создана копия гена: " << GetName() << '\n';
}

Gene::Gene(Gene&& other) noexcept
    : BaseDnaComponent(std::move(other)),
      expressionActive_{ std::exchange(other.expressionActive_, false) }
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
    expressionActive_ = other.expressionActive_;
    return *this;
}

Gene& Gene::operator=(Gene&& other) noexcept
{
    if (this != &other)
    {
        BaseDnaComponent::operator=(std::move(other));
        expressionActive_ = std::exchange(other.expressionActive_, false);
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
           (expressionActive_ ? "активна" : "неактивна");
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

    expressionActive_ = true;
    std::cout << "Экспрессия гена " << GetName() << " активирована\n";
}

void Gene::DeactivateExpression()
{
    expressionActive_ = false;
    std::cout << "Экспрессия гена " << GetName() << " деактивирована\n";
}

bool Gene::IsExpressionActive() const
{
    return expressionActive_;
}
