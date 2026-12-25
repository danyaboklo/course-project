#pragma once

#include "ISimulationMode.hpp"

class SummarySimulation final : public ISimulationMode
{
public:
    [[nodiscard]] std::string Render(const Gene& gene) const override;
};

class DetailedSimulation final : public ISimulationMode
{
public:
    [[nodiscard]] std::string Render(const Gene& gene) const override;
};
