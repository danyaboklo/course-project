#include "SummaryFormatter.hpp"

#include "GeneticRuleError.hpp"

#include <utility>

SummaryFormatter::SummaryFormatter(Policy policy)
{
    SetPolicy(std::move(policy));
}

void SummaryFormatter::SetPolicy(Policy policy)
{
    if (!policy)
    {
        throw GeneticRuleError("Форматирование не задано");
    }

    m_policy = std::move(policy);
}

std::string SummaryFormatter::Format(const ComponentSummary& summary) const
{
    return m_policy(summary);
}
