#pragma once

#include "ComponentRegistry.hpp"

#include <functional>
#include <string>

class SummaryFormatter
{
public:
    using Policy = std::function<std::string(const ComponentSummary&)>;

private:
    Policy m_policy{};

public:
    explicit SummaryFormatter(Policy policy);

    void SetPolicy(Policy policy);
    [[nodiscard]] std::string Format(const ComponentSummary& summary) const;
};
