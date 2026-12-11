#include "Promoter.hpp"

#include <iostream>
#include <memory>
#include <utility>

Promoter::Promoter(std::string name, std::string sequence)
    : BaseDnaComponent(std::move(name), std::move(sequence)),
      transcriptionEnabled_{ false }
{
    std::cout << "Создан промотор: " << GetName() << '\n';
}

Promoter::Promoter(Promoter&& other) noexcept
    : BaseDnaComponent(std::move(other)),
      transcriptionEnabled_{
          std::exchange(other.transcriptionEnabled_, false)
      }
{
    std::cout << "Перемещён промотор: " << GetName() << '\n';
}

Promoter& Promoter::operator=(Promoter&& other) noexcept
{
    if (this != &other)
    {
        BaseDnaComponent::operator=(std::move(other));

        transcriptionEnabled_ =
            std::exchange(other.transcriptionEnabled_, false);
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
           (transcriptionEnabled_ ? "активна" : "неактивна");
}

std::unique_ptr<BaseDnaComponent> Promoter::Clone() const
{
    return std::make_unique<Promoter>(*this);
}

void Promoter::EnableTranscription()
{
    if (!Validate())
    {
        std::cout << "Ошибка: невозможно активировать транскрипцию\n";
        return;
    }

    transcriptionEnabled_ = true;
    std::cout << "Транскрипция промотора " << GetName() << " активирована\n";
}

void Promoter::DisableTranscription()
{
    transcriptionEnabled_ = false;
    std::cout << "Транскрипция промотора " << GetName() << " деактивирована\n";
}

Promoter::~Promoter()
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