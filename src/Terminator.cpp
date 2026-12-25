#include "Terminator.hpp"
#include "GeneticRuleError.hpp"

#include <iostream>
#include <memory>
#include <utility>

Terminator::Terminator(std::string name, std::string sequence)
    : BaseDnaComponent(std::move(name), std::move(sequence))
    , m_transcriptionTerminated{ false }
{
    std::cout << "Создан терминатор: " << GetName() << '\n';
}

Terminator::Terminator(Terminator&& other) noexcept
    : BaseDnaComponent(std::move(other))
    , m_transcriptionTerminated{
          std::exchange(other.m_transcriptionTerminated, false)
      }
{
    std::cout << "Перемещён терминатор: " << GetName() << '\n';
}

Terminator& Terminator::operator=(Terminator&& other) noexcept
{
    if (this != &other)
    {
        BaseDnaComponent::operator=(std::move(other));

        m_transcriptionTerminated =
            std::exchange(other.m_transcriptionTerminated, false);
    }

    return *this;
}

std::string Terminator::GetComponentType() const
{
    return "Терминатор";
}

std::string Terminator::Describe() const
{
    return BaseDnaComponent::Describe() + "\nЗавершение транскрипции: " +
           (m_transcriptionTerminated ? "выполнено" : "не выполнено");
}

std::unique_ptr<BaseDnaComponent> Terminator::Clone() const
{
    return std::make_unique<Terminator>(*this);
}

void Terminator::TerminateTranscription()
{
    if (!Validate())
    {
        throw GeneticRuleError("Невозможно завершить транскрипцию");
    }

    m_transcriptionTerminated = true;
    std::cout << "Транскрипция завершена терминатором " << GetName() << '\n';
}

Terminator::~Terminator() noexcept
{
    if (IsMovedFrom())
    {
        std::cout << "Удалён перемещённый объект терминатора\n";
    }
    else
    {
        std::cout << "Удалён терминатор: " << GetName() << '\n';
    }
}
