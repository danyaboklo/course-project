#pragma once

#include <compare>
#include <cstdint>
#include <iosfwd>

// Длина условной последовательности, выраженная числом символов.
class SequenceLength
{
private:
    std::int64_t m_count{ 0 };

public:
    explicit SequenceLength(std::int64_t count);

    SequenceLength& operator+=(const SequenceLength& other);

    [[nodiscard]] bool operator==(const SequenceLength&) const = default;
    [[nodiscard]] auto operator<=>(const SequenceLength&) const = default;

    friend std::ostream& operator<<(std::ostream& out, const SequenceLength& length);
};

[[nodiscard]] SequenceLength operator+(SequenceLength left, const SequenceLength& right);
