#pragma once

#include <cstddef>
#include <iosfwd>
#include <memory>
#include <string>

#include "DnaSequence.hpp"

class GeneticConstruction;

enum class CopyMode
{
    eShallow,
    eDeep
};

/**
 * @brief Абстрактный базовый класс генетических компонентов.
 *
 * Содержит общие для генов, промоторов и терминаторов данные и поведение.
 */
class BaseDnaComponent
{
private:
    std::string m_name{};
    std::shared_ptr<DnaSequence> m_dnaSequence{};
    static std::size_t m_createdCount;
    bool m_movedFrom{ false };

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
        return m_movedFrom;
    }

public:
    virtual ~BaseDnaComponent() noexcept;

    [[nodiscard]] std::string GetKind() const
    {
        return "Компонент ДНК";
    }

    [[nodiscard]] virtual std::string GetComponentType() const = 0;

    [[nodiscard]] virtual std::string Describe() const;

    [[nodiscard]] virtual std::unique_ptr<BaseDnaComponent> Clone() const = 0;

    [[nodiscard]] bool Validate() const;

    [[nodiscard]] const std::string& GetName() const;

    [[nodiscard]] std::string GetDnaSequenceText() const;

    void UpdateDnaSequence(const std::string& sequence);

    void PrintInfo() const;

    void SendTo(const GeneticConstruction& construction) const;

    [[nodiscard]] static std::size_t GetCreatedCount();
};

std::ostream& operator<<(std::ostream& out, const BaseDnaComponent& component);
