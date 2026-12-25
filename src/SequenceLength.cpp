#include "SequenceLength.hpp"

#include "GeneticRuleError.hpp"

#include <limits>
#include <ostream>

SequenceLength::SequenceLength(std::int64_t count)
    : m_count{ count }
{
    if (count < 0)
    {
        throw GeneticRuleError("Длина не может быть отрицательной");
    }
}

SequenceLength& SequenceLength::operator+=(const SequenceLength& other)
{
    if (other.m_count > std::numeric_limits<std::int64_t>::max() - m_count)
    {
        throw GeneticRuleError("Суммарная длина слишком велика");
    }

    m_count += other.m_count;
    return *this;
}

SequenceLength operator+(SequenceLength left, const SequenceLength& right)
{
    left += right;
    return left;
}

std::ostream& operator<<(std::ostream& out, const SequenceLength& length)
{
    return out << length.m_count << " симв.";
}
