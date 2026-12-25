#pragma once

#include "GeneticRuleError.hpp"
#include "IActivatable.hpp"

#include <concepts>
#include <cstddef>
#include <memory>
#include <utility>
#include <vector>

template <typename T>
    requires std::derived_from<T, IActivatable>
class ComponentCatalog
{
private:
    std::vector<std::unique_ptr<T>> m_items{};

public:
    void Add(std::unique_ptr<T> item)
    {
        if (!item)
        {
            throw GeneticRuleError("Компонент не задан");
        }

        m_items.push_back(std::move(item));
    }

    [[nodiscard]] T& Get(std::size_t index)
    {
        return *m_items.at(index);
    }

    [[nodiscard]] std::size_t Size() const
    {
        return m_items.size();
    }

    [[nodiscard]] std::size_t CountActive() const
    {
        std::size_t count{ 0 };
        for (const auto& item : m_items)
        {
            if (item->IsActive())
            {
                ++count;
            }
        }
        return count;
    }

    [[nodiscard]] std::vector<std::unique_ptr<T>> ReleaseAll()
    {
        return std::exchange(m_items, {});
    }

    // U — отдельный параметр метода; разрешён перенос к базовому типу.
    template <typename U>
        requires std::derived_from<U, T>
    void TakeAll(ComponentCatalog<U>& other)
    {
        if constexpr (std::same_as<T, U>)
        {
            if (this == &other)
            {
                return;
            }
        }

        if (other.Size() > m_items.max_size() - m_items.size())
        {
            throw GeneticRuleError("Каталог слишком велик");
        }

        // Резервируем память до передачи владения.
        m_items.reserve(m_items.size() + other.Size());
        for (auto& item : other.ReleaseAll())
        {
            m_items.push_back(std::move(item));
        }
    }
};
