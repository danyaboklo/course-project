#pragma once

#include "BaseDnaComponent.hpp"
#include <memory>

/**
 * @brief Представляет промотор генетической конструкции.
 */
class Promoter : public BaseDnaComponent
{
private:
    bool transcriptionEnabled_;

public:
    Promoter(std::string name, std::string sequence);

    Promoter(const Promoter& other) = default;

    Promoter(Promoter&& other) noexcept;

    Promoter& operator=(const Promoter& other) = default;

    Promoter& operator=(Promoter&& other) noexcept;

    ~Promoter() override;

    std::string GetComponentType() const override;

    // Переопределение без вызова BaseDnaComponent::Describe().
    std::string Describe() const override;

    std::unique_ptr<BaseDnaComponent> Clone() const override;

    void EnableTranscription();

    void DisableTranscription();
};
