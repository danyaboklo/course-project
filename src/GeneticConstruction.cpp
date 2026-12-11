#include "GeneticConstruction.hpp"

#include "BaseDnaComponent.hpp"
#include "Gene.hpp"

#include <iostream>
#include <memory>

GeneticConstruction::GeneticConstruction(
    const std::string& name,
    const std::shared_ptr<Gene>& gene)
    : name_{ name },
      gene_{ gene }
{
    if (name_.empty())
    {
        std::cout << "Ошибка: имя конструкции не может быть пустым\n";
    }

    if (gene_.expired())
    {
        std::cout << "Ошибка: конструкция не содержит ген\n";
    }

    std::cout << "Создана генетическая конструкция: " << name_ << '\n';
}

GeneticConstruction::~GeneticConstruction()
{
    std::cout << "Удалена генетическая конструкция: " << name_ << '\n';
}

bool GeneticConstruction::CheckConstruction() const
{
    if (name_.empty())
    {
        std::cout << "Ошибка: имя конструкции не задано\n";
        return false;
    }

    const std::shared_ptr<Gene> gene = gene_.lock();
    if (!gene)
    {
        std::cout << "Ошибка: конструкция не содержит доступный ген\n";
        return false;
    }

    if (!gene->Validate())
    {
        std::cout << "Ошибка: ген не прошёл проверку\n";
        return false;
    }

    std::cout << "Проверка конструкции пройдена\n";
    return true;
}

void GeneticConstruction::Simulate() const
{
    if (!CheckConstruction())
    {
        std::cout << "Моделирование конструкции не выполнено\n";
        return;
    }

    std::cout << "Моделирование конструкции " << name_ << " выполнено\n";
}

void GeneticConstruction::PrintInfo() const
{
    std::cout << "Конструкция: " << name_ << '\n';

    const std::shared_ptr<Gene> gene = gene_.lock();
    if (gene)
    {
        gene->PrintInfo();
    }
    else
    {
        std::cout << "Связанный ген больше не существует\n";
    }
}

void GeneticConstruction::ReportComponent(const BaseDnaComponent& component) const
{
    std::cout << "Конструкция " << name_ << " получила компонент:\n"
              << component.Describe() << '\n';
}
