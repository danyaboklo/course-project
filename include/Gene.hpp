#pragma once

#include <string>

#include "DnaSequence.hpp"

/**
 * @brief Представляет генетический элемент.
 *
 * Содержит название гена и последовательность ДНК.
 * Использует композицию с классом DnaSequence.
 */
class Gene
{
private:
    std::string m_name{};
    DnaSequence m_dnaSequence;
    bool m_expressionActive{ false };

public:
    Gene();

    Gene(const std::string& name, const std::string& sequence);

    ~Gene();

    [[nodiscard]] bool Validate() const;

    void ActivateExpression();

    void DeactivateExpression();

    void PrintInfo() const;
};
