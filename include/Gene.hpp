#pragma once

#include "BaseDnaComponent.hpp"
#include "IActivatable.hpp"
#include <memory>

/**
 * @brief Представляет генетический элемент.
 */
class Gene : public BaseDnaComponent, public IActivatable
{
private:
    bool m_expressionActive{ false };

public:
    Gene();

    Gene(std::string name, std::string sequence);

    // Стандартный конструктор копирования выполняет глубокое копирование.
    Gene(const Gene& other);

    // Явный режим позволяет отдельно продемонстрировать поверхностную копию.
    Gene(const Gene& other, CopyMode copyMode);

    Gene(Gene&& other) noexcept;

    Gene& operator=(const Gene& other);

    Gene& operator=(Gene&& other) noexcept;

    ~Gene() noexcept override;

    [[nodiscard]] std::string GetKind() const
    {
        return "Ген";
    }

    [[nodiscard]] std::string GetComponentType() const override;

    [[nodiscard]] std::string Describe() const override;

    [[nodiscard]] std::unique_ptr<BaseDnaComponent> Clone() const override;

    void Activate() override;
    void Deactivate() override;
    [[nodiscard]] bool IsActive() const override;

    void ActivateExpression();

    void DeactivateExpression();

    [[nodiscard]] bool IsExpressionActive() const;
};
