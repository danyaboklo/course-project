#pragma once

#include "BaseDnaComponent.hpp"

#include <cstddef>
#include <map>
#include <memory>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

// Снимок данных компонента: не содержит указателей на исходный объект.
struct ComponentSummary
{
    std::string name{};
    std::string type{};
    std::size_t length{ 0 };

    bool operator==(const ComponentSummary&) const = default;
};

struct LengthExtrema
{
    ComponentSummary minimum{};
    ComponentSummary maximum{};
};

class ComponentRegistry
{
private:
    std::size_t m_minLength{ 0 };
    std::vector<std::unique_ptr<BaseDnaComponent>> m_components{};

public:
    explicit ComponentRegistry(std::size_t minLength);

    void Add(std::unique_ptr<BaseDnaComponent> component);

    [[nodiscard]] std::size_t Size() const;
    void SortByName();
    [[nodiscard]] std::optional<ComponentSummary> Find(std::string_view name) const;
    [[nodiscard]] std::vector<ComponentSummary> Snapshot() const;
    [[nodiscard]] std::map<std::string, std::size_t> CountByType() const;
    [[nodiscard]] std::optional<LengthExtrema> Extrema() const;
    [[nodiscard]] std::size_t CountAtLeastLimit() const;
    [[nodiscard]] bool HasAtLeastLimit() const;
    [[nodiscard]] std::vector<ComponentSummary> CopyAtLeastLimit() const;
    [[nodiscard]] std::vector<std::string> NamesAtLeastLimit() const;
    std::size_t RemoveBelowLimit();
};

// Невладеющее окно на последовательный набор числовых значений.
[[nodiscard]] std::size_t SumCounts(std::span<const std::size_t> values);
