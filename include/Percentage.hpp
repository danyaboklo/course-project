#pragma once

#include "GeneticRuleError.hpp"

#include <cmath>
#include <concepts>
#include <type_traits>

// Символы и bool не используются как числовые показатели модели.
template <typename T>
concept Numeric = (std::integral<T> || std::floating_point<T>) &&
    !std::same_as<T, bool> && !std::same_as<T, char> &&
    !std::same_as<T, wchar_t> && !std::same_as<T, char8_t> &&
    !std::same_as<T, char16_t> && !std::same_as<T, char32_t>;

template <Numeric T>
[[nodiscard]] double Percentage(T part, T whole)
{
    const auto numerator = static_cast<long double>(part);
    const auto denominator = static_cast<long double>(whole);

    if (!std::isfinite(numerator) || !std::isfinite(denominator) ||
        denominator <= 0 || numerator < 0 || numerator > denominator)
    {
        throw GeneticRuleError("Некорректное отношение части к целому");
    }

    return static_cast<double>(100.0L * (numerator / denominator));
}
