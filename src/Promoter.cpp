#include "Promoter.hpp"
#include "GeneticRuleError.hpp"

#include <iostream>
#include <memory>
#include <utility>

Promoter::Promoter(std::string name, std::string sequence)
    : BaseDnaComponent(std::move(name), std::move(sequence))
    , m_transcriptionEnabled{ false }
{
    std::cout << "Создан промотор: " << GetName() << '\n';
}

Promoter::Promoter(Promoter&& other) noexcept
    : BaseDnaComponent(std::move(other))
    , m_transcriptionEnabled{
          std::exchange(other.m_transcriptionEnabled, false)
      }
{
    std::cout << "Перемещён промотор: " << GetName() << '\n';
}

Promoter& Promoter::operator=(Promoter&& other) noexcept
{
    if (this != &other)
    {
        BaseDnaComponent::operator=(std::move(other));

        m_transcriptionEnabled =
            std::exchange(other.m_transcriptionEnabled, false);
    }

    return *this;
}

std::string Promoter::GetComponentType() const
{
    return "Промотор";
}

std::string Promoter::Describe() const
{
    return "Промотор: " + GetName() +
           "\nПоследовательность ДНК: " + GetDnaSequenceText() +
           "\nТранскрипция: " +
           (m_transcriptionEnabled ? "активна" : "неактивна");
}

std::unique_ptr<BaseDnaComponent> Promoter::Clone() const
{
    return std::make_unique<Promoter>(*this);
}

void Promoter::EnableTranscription()
{
    if (!Validate())
    {
        throw GeneticRuleError("Невозможно активировать транскрипцию");
    }

    m_transcriptionEnabled = true;
    std::cout << "Транскрипция промотора " << GetName() << " активирована\n";
}

void Promoter::DisableTranscription()
{
    m_transcriptionEnabled = false;
    std::cout << "Транскрипция промотора " << GetName() << " деактивирована\n";
}

Promoter::~Promoter() noexcept
{
    if (IsMovedFrom())
    {
        std::cout << "Удалён перемещённый объект промотора\n";
    }
    else
    {
        std::cout << "Удалён промотор: " << GetName() << '\n';
    }
}

void Promoter::Activate()
{
    EnableTranscription();
}

void Promoter::Deactivate()
{
    DisableTranscription();
}

bool Promoter::IsActive() const
{
    return m_transcriptionEnabled;
}
