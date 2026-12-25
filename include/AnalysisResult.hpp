#pragma once

#include <cstddef>
#include <string>
#include <variant>

struct LengthResult
{
    std::size_t symbols{ 0 };
};

struct CountResult
{
    std::size_t components{ 0 };
};

struct NoticeResult
{
    std::string message{};
};

using AnalysisResult = std::variant<LengthResult, CountResult, NoticeResult>;

[[nodiscard]] std::string DescribeResult(const AnalysisResult& result);
