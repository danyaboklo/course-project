#pragma once

#include "BaseDnaComponent.hpp"
#include <memory>

/**
 * @brief Представляет генетический элемент.
 */
class Gene : public BaseDnaComponent
{
private:
    bool expressionActive_;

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

    ~Gene() override;

    std::string GetComponentType() const override;

    std::string Describe() const override;

    std::unique_ptr<BaseDnaComponent> Clone() const override;

    void ActivateExpression();

    void DeactivateExpression();

    bool IsExpressionActive() const;
};
