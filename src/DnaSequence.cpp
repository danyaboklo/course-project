#include "DnaSequence.hpp"

#include <iostream>
#include <stdexcept>

DnaSequence::DnaSequence(const std::string& sequence)
    : sequence_{ sequence }
{
    if (!Validate())
    {
        std::cout << "Ошибка: некорректная последовательность ДНК\n";
    }
    else
    {
        std::cout << "Создана последовательность ДНК\n";
    }
}

DnaSequence::~DnaSequence()
{
    std::cout << "Уничтожена последовательность ДНК\n";
}

bool DnaSequence::Validate() const
{
    if (sequence_.empty())
    {
        return false;
    }

    for (const char nucleotide : sequence_)
    {
        if (nucleotide != 'A' &&
            nucleotide != 'T' &&
            nucleotide != 'G' &&
            nucleotide != 'C')
        {
            return false;
        }
    }

    return true;
}

bool DnaSequence::ContainsMotif(const std::string& motif) const
{
    if (motif.empty())
    {
        return false;
    }

    return sequence_.find(motif) != std::string::npos;
}

const std::string& DnaSequence::GetSequence() const
{
    return sequence_;
}

void DnaSequence::SetSequence(const std::string& sequence)
{
    const std::string previousSequence = sequence_;
    sequence_ = sequence;

    if (!Validate())
    {
        sequence_ = previousSequence;
        throw std::invalid_argument("Некорректная последовательность ДНК");
    }
}

void DnaSequence::PrintSequence() const
{
    std::cout << "Последовательность ДНК: "
              << sequence_
              << std::endl;
}
