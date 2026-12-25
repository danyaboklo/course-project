#pragma once

#include <stdexcept>

class GeneticRuleError : public std::runtime_error
{
public:
    using std::runtime_error::runtime_error;
};

class InvalidSequenceError final : public GeneticRuleError
{
public:
    using GeneticRuleError::GeneticRuleError;
};

class InvalidConstructionError final : public GeneticRuleError
{
public:
    using GeneticRuleError::GeneticRuleError;
};
