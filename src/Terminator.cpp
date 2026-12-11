#include "Terminator.hpp"

#include <iostream>
#include <memory>
#include <utility>

Terminator::Terminator(std::string name, std::string sequence)
    : BaseDnaComponent(std::move(name), std::move(sequence)),
      transcriptionTerminated_{ false }
{
    std::cout << "Создан терминатор: " << GetName() << '\n';
}

Terminator::Terminator(Terminator&& other) noexcept
    : BaseDnaComponent(std::move(other)),
      transcriptionTerminated_{
          std::exchange(other.transcriptionTerminated_, false)
      }
{
    std::cout << "Перемещён терминатор: " << GetName() << '\n';
}

Terminator& Terminator::operator=(Terminator&& other) noexcept
{
    if (this != &other)
    {
        BaseDnaComponent::operator=(std::move(other));

        transcriptionTerminated_ =
            std::exchange(other.transcriptionTerminated_, false);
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
           (transcriptionTerminated_ ? "выполнено" : "не выполнено");
}

std::unique_ptr<BaseDnaComponent> Terminator::Clone() const
{
    return std::make_unique<Terminator>(*this);
}

void Terminator::TerminateTranscription()
{
    if (!Validate())
    {
        std::cout << "Ошибка: невозможно завершить транскрипцию\n";
        return;
    }

    transcriptionTerminated_ = true;
    std::cout << "Транскрипция завершена терминатором " << GetName() << '\n';
}

Terminator::~Terminator()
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