#pragma once

#include <string>

/**
 * @brief Класс, представляющий последовательность ДНК.
 *
 * Хранит последовательность нуклеотидов, проверяет её корректность
 * и предоставляет операции поиска и изменения последовательности.
 */
class DnaSequence
{
private:
    std::string m_sequence{};
    static bool IsValidSequence(const std::string& sequence);

public:
    explicit DnaSequence(const std::string& sequence);

    DnaSequence(const DnaSequence& other) = default;

    DnaSequence(DnaSequence&& other) noexcept = default;

    DnaSequence& operator=(const DnaSequence& other) = default;

    DnaSequence& operator=(DnaSequence&& other) noexcept = default;

    ~DnaSequence() noexcept;

    [[nodiscard]] bool Validate() const;

    [[nodiscard]] bool ContainsMotif(char nucleotide) const;

    [[nodiscard]] bool ContainsMotif(const std::string& motif) const;

    [[nodiscard]] const std::string& GetSequence() const;

    void SetSequence(const std::string& sequence);

    void PrintSequence() const;
};
