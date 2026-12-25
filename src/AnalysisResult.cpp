#include "AnalysisResult.hpp"

namespace
{
struct ResultVisitor
{
    std::string operator()(const LengthResult& result) const
    {
        return "Длина строк: " + std::to_string(result.symbols) + " симв.";
    }

    std::string operator()(const CountResult& result) const
    {
        return "Компонентов: " + std::to_string(result.components);
    }

    std::string operator()(const NoticeResult& result) const
    {
        return "Сообщение: " + result.message;
    }
};
} // namespace

std::string DescribeResult(const AnalysisResult& result)
{
    return std::visit(ResultVisitor{}, result);
}
