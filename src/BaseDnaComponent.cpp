#include "BaseDnaComponent.hpp"

#include "GeneticConstruction.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

std::size_t BaseDnaComponent::createdCount_ = 0;

BaseDnaComponent::BaseDnaComponent(std::string name, std::string sequence)
    : name_{ std::move(name) },
      dnaSequence_{ std::make_shared<DnaSequence>(sequence) }
{
    ++createdCount_;
    std::cout << "Создан базовый компонент ДНК: " << name_ << '\n';
}

BaseDnaComponent::BaseDnaComponent(const BaseDnaComponent& other)
    : BaseDnaComponent(other, CopyMode::Deep)
{
}

BaseDnaComponent::BaseDnaComponent(
    const BaseDnaComponent& other,
    CopyMode copyMode)
    : name_{other.name_},
      dnaSequence_{
          copyMode == CopyMode::Shallow || !other.dnaSequence_
              ? other.dnaSequence_
              : std::make_shared<DnaSequence>(*other.dnaSequence_)
      },
      movedFrom_{other.movedFrom_}
{
    ++createdCount_;

    std::cout << (copyMode == CopyMode::Shallow
        ? "Поверхностно скопирован компонент ДНК: "
        : "Глубоко скопирован компонент ДНК: ")
        << name_ << '\n';
}

BaseDnaComponent::BaseDnaComponent(BaseDnaComponent&& other) noexcept
    : name_{std::move(other.name_)},
      dnaSequence_{std::move(other.dnaSequence_)},
      movedFrom_{other.movedFrom_}
{
    other.movedFrom_ = true;

    ++createdCount_;

        std::cout << "Перемещён базовый компонент ДНК: "
                  << name_ << '\n';
}

BaseDnaComponent& BaseDnaComponent::operator=(const BaseDnaComponent& other)
{
    if (this == &other)
    {
        std::cout << "Обнаружено самоприсваивание базового компонента\n";
        movedFrom_ = other.movedFrom_;
        return *this;
    }

    std::shared_ptr<DnaSequence> copiedSequence;
    if (other.dnaSequence_)
    {
        copiedSequence = std::make_shared<DnaSequence>(*other.dnaSequence_);
    }

    name_ = other.name_;
    dnaSequence_ = std::move(copiedSequence);
    movedFrom_ = other.movedFrom_;

    return *this;
}

BaseDnaComponent& BaseDnaComponent::operator=(BaseDnaComponent&& other) noexcept
{
    if (this != &other)
    {
        name_ = std::move(other.name_);
        dnaSequence_ = std::move(other.dnaSequence_);
        movedFrom_ = other.movedFrom_;
        other.movedFrom_ = true;
    }

    return *this;
}

BaseDnaComponent::~BaseDnaComponent()
{
    if (IsMovedFrom())
    {
        std::cout << "Уничтожен перемещённый базовый компонент ДНК\n";
    }
    else
    {
        std::cout << "Уничтожен базовый компонент ДНК: "
                  << name_ << '\n';
    }
}

std::string BaseDnaComponent::Header() const
{
    return "Компонент ДНК (" + GetComponentType() + "): " + name_;
}

std::string BaseDnaComponent::Describe() const
{
    return Header() + "\nПоследовательность ДНК: " + GetDnaSequenceText();
}

bool BaseDnaComponent::Validate() const
{
    return !name_.empty() && dnaSequence_ && dnaSequence_->Validate();
}

const std::string& BaseDnaComponent::GetName() const
{
    return name_;
}

std::string BaseDnaComponent::GetDnaSequenceText() const
{
    return dnaSequence_ ? dnaSequence_->GetSequence() : std::string{};
}

void BaseDnaComponent::UpdateDnaSequence(const std::string& sequence)
{
    if (!dnaSequence_)
    {
        throw std::logic_error("Последовательность ДНК недоступна");
    }

    dnaSequence_->SetSequence(sequence);
}

void BaseDnaComponent::PrintInfo() const
{
    std::cout << Describe() << '\n';
}

void BaseDnaComponent::SendTo(
    const GeneticConstruction& construction) const
{
    construction.ReportComponent(*this);
}

std::size_t BaseDnaComponent::GetCreatedCount()
{
    return createdCount_;
}
