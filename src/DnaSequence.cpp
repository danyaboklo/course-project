#include "DnaSequence.hpp"
#include "GeneticRuleError.hpp"

#include <iostream>
#include <stdexcept>

DnaSequence::DnaSequence(const std::string& sequence)
    : m_sequence{ sequence }
{
    if (!Validate())
    {
        throw InvalidSequenceError("Некорректная последовательность ДНК");
    }

    std::cout << "Создана последовательность ДНК\n";
}

DnaSequence::~DnaSequence() noexcept
{
    std::cout << "Уничтожена последовательность ДНК\n";
}

bool DnaSequence::Validate() const
{
    return IsValidSequence(m_sequence);
}

bool DnaSequence::IsValidSequence(const std::string& sequence)
{
    if (sequence.empty())
    {
        return false;
    }

    for (const char nucleotide : sequence)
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

bool DnaSequence::ContainsMotif(char nucleotide) const
{
    return m_sequence.find(nucleotide) != std::string::npos;
}

bool DnaSequence::ContainsMotif(const std::string& motif) const
{
    if (motif.empty())
    {
        return false;
    }

    return m_sequence.find(motif) != std::string::npos;
}

const std::string& DnaSequence::GetSequence() const
{
    return m_sequence;
}

void DnaSequence::SetSequence(const std::string& sequence)
{
    if (!IsValidSequence(sequence))
    {
        throw InvalidSequenceError("Некорректная последовательность ДНК");
    }

    m_sequence = sequence;
}

void DnaSequence::PrintSequence() const
{
    std::cout << "Последовательность ДНК: "
              << m_sequence
              << std::endl;
}
