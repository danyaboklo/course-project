#include "BaseDnaComponent.hpp"
#include "GeneticRuleError.hpp"

#include "GeneticConstruction.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

std::size_t BaseDnaComponent::m_createdCount = 0;

BaseDnaComponent::BaseDnaComponent(std::string name, std::string sequence)
    : m_name{ std::move(name) }
    , m_dnaSequence{ std::make_shared<DnaSequence>(sequence) }
{
    if (m_name.empty())
    {
        throw GeneticRuleError("Имя компонента не может быть пустым");
    }

    ++m_createdCount;
    std::cout << "Создан базовый компонент ДНК: " << m_name << '\n';
}

BaseDnaComponent::BaseDnaComponent(const BaseDnaComponent& other)
    : BaseDnaComponent(other, CopyMode::eDeep)
{
}

BaseDnaComponent::BaseDnaComponent(
    const BaseDnaComponent& other,
    CopyMode copyMode)
    : m_name{other.m_name}
    , m_dnaSequence{
          copyMode == CopyMode::eShallow || !other.m_dnaSequence
              ? other.m_dnaSequence
              : std::make_shared<DnaSequence>(*other.m_dnaSequence)
      }
    , m_movedFrom{other.m_movedFrom}
{
    ++m_createdCount;

    std::cout << (copyMode == CopyMode::eShallow
        ? "Поверхностно скопирован компонент ДНК: "
        : "Глубоко скопирован компонент ДНК: ")
        << m_name << '\n';
}

BaseDnaComponent::BaseDnaComponent(BaseDnaComponent&& other) noexcept
    : m_name{std::move(other.m_name)}
    , m_dnaSequence{std::move(other.m_dnaSequence)}
    , m_movedFrom{other.m_movedFrom}
{
    other.m_movedFrom = true;

    ++m_createdCount;

    std::cout << "Перемещён базовый компонент ДНК: "
              << m_name << '\n';
}

BaseDnaComponent& BaseDnaComponent::operator=(const BaseDnaComponent& other)
{
    if (this == &other)
    {
        std::cout << "Обнаружено самоприсваивание базового компонента\n";
        return *this;
    }

    std::shared_ptr<DnaSequence> copiedSequence;
    if (other.m_dnaSequence)
    {
        copiedSequence = std::make_shared<DnaSequence>(*other.m_dnaSequence);
    }

    m_name = other.m_name;
    m_dnaSequence = std::move(copiedSequence);
    m_movedFrom = other.m_movedFrom;

    return *this;
}

BaseDnaComponent& BaseDnaComponent::operator=(BaseDnaComponent&& other) noexcept
{
    if (this != &other)
    {
        m_name = std::move(other.m_name);
        m_dnaSequence = std::move(other.m_dnaSequence);
        m_movedFrom = other.m_movedFrom;
        other.m_movedFrom = true;
    }

    return *this;
}

BaseDnaComponent::~BaseDnaComponent() noexcept
{
    if (IsMovedFrom())
    {
        std::cout << "Уничтожен перемещённый базовый компонент ДНК\n";
    }
    else
    {
        std::cout << "Уничтожен базовый компонент ДНК: "
                  << m_name << '\n';
    }
}

std::string BaseDnaComponent::Header() const
{
    return "Компонент ДНК (" + GetComponentType() + "): " + m_name;
}

std::string BaseDnaComponent::Describe() const
{
    return Header() + "\nПоследовательность ДНК: " + GetDnaSequenceText();
}

bool BaseDnaComponent::Validate() const
{
    return !m_movedFrom && !m_name.empty() && m_dnaSequence && m_dnaSequence->Validate();
}

const std::string& BaseDnaComponent::GetName() const
{
    return m_name;
}

std::string BaseDnaComponent::GetDnaSequenceText() const
{
    return m_dnaSequence ? m_dnaSequence->GetSequence() : std::string{};
}

void BaseDnaComponent::UpdateDnaSequence(const std::string& sequence)
{
    if (!m_dnaSequence)
    {
        throw GeneticRuleError("Последовательность ДНК недоступна");
    }

    m_dnaSequence->SetSequence(sequence);
}

void BaseDnaComponent::PrintInfo() const
{
    std::cout << Describe() << '\n';
}

void BaseDnaComponent::SendTo(const GeneticConstruction& construction) const
{
    construction.ReportComponent(*this);
}

std::size_t BaseDnaComponent::GetCreatedCount()
{
    return m_createdCount;
}

std::ostream& operator<<(std::ostream& out, const BaseDnaComponent& component)
{
    return out << component.Describe();
}
