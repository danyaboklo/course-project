#include "DnaSequence.hpp"

#include <iostream>

DnaSequence::DnaSequence(const std::string& sequence)
    : m_sequence{ sequence }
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
    if (m_sequence.empty())
    {
        return false;
    }

    for (const char nucleotide : m_sequence)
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

    return m_sequence.find(motif) != std::string::npos;
}

void DnaSequence::PrintSequence() const
{
    std::cout << "Последовательность ДНК: "
              << m_sequence
              << std::endl;
}
