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
    std::string sequence_;

public:
    explicit DnaSequence(const std::string& sequence);

    DnaSequence(const DnaSequence& other) = default;

    DnaSequence(DnaSequence&& other) noexcept = default;

    DnaSequence& operator=(const DnaSequence& other) = default;

    DnaSequence& operator=(DnaSequence&& other) noexcept = default;

    ~DnaSequence();

    bool Validate() const;

    bool ContainsMotif(const std::string& motif) const;

    const std::string& GetSequence() const;

    void SetSequence(const std::string& sequence);

    void PrintSequence() const;
};
