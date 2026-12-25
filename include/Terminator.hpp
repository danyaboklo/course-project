#pragma once

#include "BaseDnaComponent.hpp"
#include <memory>

/**
 * @brief Представляет терминатор генетической конструкции.
 *
 * Класс final: дальнейшее наследование от терминатора не предусмотрено.
 */
class Terminator final : public BaseDnaComponent
{
private:
    bool m_transcriptionTerminated{ false };

public:
    Terminator(std::string name, std::string sequence);

    Terminator(const Terminator& other) = default;

    Terminator(Terminator&& other) noexcept;

    Terminator& operator=(const Terminator& other) = default;

    Terminator& operator=(Terminator&& other) noexcept;

    ~Terminator() noexcept override;

    [[nodiscard]] std::string GetComponentType() const override;

    [[nodiscard]] std::string Describe() const override;

    [[nodiscard]] std::unique_ptr<BaseDnaComponent> Clone() const override;

    void TerminateTranscription();
};
