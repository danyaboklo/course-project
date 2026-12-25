#pragma once

#include <string>

/**
 * @brief Класс, представляющий последовательность ДНК.
 *
 * Ответственность класса:
 * хранение последовательности нуклеотидов,
 * проверка её корректности и поиск фрагментов последовательности.
 */
class DnaSequence
{
private:
    std::string m_sequence{};

public:
    DnaSequence(const std::string& sequence);

    ~DnaSequence();

    [[nodiscard]] bool Validate() const;

    [[nodiscard]] bool ContainsMotif(const std::string& motif) const;

    void PrintSequence() const;
};
