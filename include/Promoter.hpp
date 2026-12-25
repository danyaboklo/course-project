#pragma once

#include "BaseDnaComponent.hpp"
#include "IActivatable.hpp"
#include <memory>

/**
 * @brief Представляет промотор генетической конструкции.
 */
class Promoter : public BaseDnaComponent, public IActivatable
{
private:
    bool m_transcriptionEnabled{ false };

public:
    Promoter(std::string name, std::string sequence);

    Promoter(const Promoter& other) = default;

    Promoter(Promoter&& other) noexcept;

    Promoter& operator=(const Promoter& other) = default;

    Promoter& operator=(Promoter&& other) noexcept;

    ~Promoter() noexcept override;

    [[nodiscard]] std::string GetComponentType() const override;

    // Переопределение без вызова BaseDnaComponent::Describe().
    [[nodiscard]] std::string Describe() const override;

    [[nodiscard]] std::unique_ptr<BaseDnaComponent> Clone() const override;

    void Activate() override;
    void Deactivate() override;
    [[nodiscard]] bool IsActive() const override;

    void EnableTranscription();

    void DisableTranscription();
};
