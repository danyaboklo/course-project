#pragma once

#include <cstddef>
#include <memory>
#include <string>

#include "DnaSequence.hpp"

class GeneticConstruction;

enum class CopyMode
{
    Shallow,
    Deep
};

/**
 * @brief Абстрактный базовый класс генетических компонентов.
 *
 * Содержит общие для генов, промоторов и терминаторов данные и поведение.
 */
class BaseDnaComponent
{
private:
    std::string name_;
    std::shared_ptr<DnaSequence> dnaSequence_;
    static std::size_t createdCount_;
    bool movedFrom_{ false };

protected:
    BaseDnaComponent(std::string name, std::string sequence);

    // Обычное копирование выполняется глубоко.
    BaseDnaComponent(const BaseDnaComponent& other);

    // Дополнительный режим нужен для демонстрации поверхностного копирования.
    BaseDnaComponent(const BaseDnaComponent& other, CopyMode copyMode);

    BaseDnaComponent(BaseDnaComponent&& other) noexcept;

    BaseDnaComponent& operator=(const BaseDnaComponent& other);

    BaseDnaComponent& operator=(BaseDnaComponent&& other) noexcept;

    std::string Header() const;

    bool IsMovedFrom() const noexcept
    {
        return movedFrom_;
    }

public:
    virtual ~BaseDnaComponent();

    virtual std::string GetComponentType() const = 0;

    virtual std::string Describe() const;

    virtual std::unique_ptr<BaseDnaComponent> Clone() const = 0;

    bool Validate() const;

    const std::string& GetName() const;

    std::string GetDnaSequenceText() const;

    void UpdateDnaSequence(const std::string& sequence);

    void PrintInfo() const;

    void SendTo(const GeneticConstruction& construction) const;

    static std::size_t GetCreatedCount();
};
