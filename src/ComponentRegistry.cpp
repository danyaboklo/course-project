#include "ComponentRegistry.hpp"

#include "GeneticRuleError.hpp"

#include <algorithm>
#include <iterator>
#include <numeric>
#include <ranges>
#include <utility>

namespace
{
std::size_t LengthOf(const BaseDnaComponent& component)
{
    return component.GetDnaSequenceText().size();
}

ComponentSummary Summarize(const BaseDnaComponent& component)
{
    return { component.GetName(), component.GetComponentType(), LengthOf(component) };
}
} // namespace

ComponentRegistry::ComponentRegistry(std::size_t minLength)
    : m_minLength{ minLength }
{}

void ComponentRegistry::Add(std::unique_ptr<BaseDnaComponent> component)
{
    if (!component || !component->Validate())
    {
        throw GeneticRuleError("Некорректный компонент реестра");
    }

    m_components.push_back(std::move(component));
}

std::size_t ComponentRegistry::Size() const
{
    return m_components.size();
}

void ComponentRegistry::SortByName()
{
    std::ranges::sort(m_components, [](const auto& left, const auto& right)
    {
        return left->GetName() < right->GetName();
    });
}

std::optional<ComponentSummary> ComponentRegistry::Find(std::string_view name) const
{
    const auto found = std::ranges::find_if(m_components, [name](const auto& component)
    {
        return component->GetName() == name;
    });

    if (found == m_components.end())
    {
        return std::nullopt;
    }

    return Summarize(**found);
}

std::vector<ComponentSummary> ComponentRegistry::Snapshot() const
{
    std::vector<ComponentSummary> result;
    result.reserve(m_components.size());

    std::ranges::transform(m_components, std::back_inserter(result), [](const auto& component)
    {
        return Summarize(*component);
    });

    return result;
}

std::map<std::string, std::size_t> ComponentRegistry::CountByType() const
{
    std::map<std::string, std::size_t> counts;

    std::ranges::for_each(m_components, [&counts](const auto& component)
    {
        ++counts[component->GetComponentType()];
    });

    return counts;
}

std::optional<LengthExtrema> ComponentRegistry::Extrema() const
{
    const auto summaries = Snapshot();
    if (summaries.empty())
    {
        return std::nullopt;
    }

    const auto byLength = [](const ComponentSummary& left, const ComponentSummary& right)
    {
        return left.length < right.length;
    };

    return LengthExtrema{
        *std::ranges::min_element(summaries, byLength),
        *std::ranges::max_element(summaries, byLength)
    };
}

std::size_t ComponentRegistry::CountAtLeastLimit() const
{
    return static_cast<std::size_t>(std::ranges::count_if(m_components, [this](const auto& component)
    {
        return LengthOf(*component) >= m_minLength;
    }));
}

bool ComponentRegistry::HasAtLeastLimit() const
{
    return std::ranges::any_of(m_components, [this](const auto& component)
    {
        return LengthOf(*component) >= m_minLength;
    });
}

std::vector<ComponentSummary> ComponentRegistry::CopyAtLeastLimit() const
{
    const auto summaries = Snapshot();
    std::vector<ComponentSummary> selected;

    std::ranges::copy_if(summaries, std::back_inserter(selected), [this](const auto& summary)
    {
        return summary.length >= m_minLength;
    });

    return selected;
}

std::vector<std::string> ComponentRegistry::NamesAtLeastLimit() const
{
    // Представление используется только в этом методе, до изменения вектора.
    auto names = m_components
        | std::views::filter([this](const auto& component)
        {
            return LengthOf(*component) >= m_minLength;
        })
        | std::views::transform([](const auto& component)
        {
            return component->GetName();
        });

    std::vector<std::string> result;
    std::ranges::copy(names, std::back_inserter(result));
    return result;
}

std::size_t ComponentRegistry::RemoveBelowLimit()
{
    return std::erase_if(m_components, [this](const auto& component)
    {
        return LengthOf(*component) < m_minLength;
    });
}

std::size_t SumCounts(std::span<const std::size_t> values)
{
    return std::accumulate(values.begin(), values.end(), std::size_t{ 0 });
}
