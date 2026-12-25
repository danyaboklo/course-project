#pragma once

#include <string>

class Gene;

class ISimulationMode
{
public:
    virtual ~ISimulationMode() noexcept = default;
    [[nodiscard]] virtual std::string Render(const Gene& gene) const = 0;
};
