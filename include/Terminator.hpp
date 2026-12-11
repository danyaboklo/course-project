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
    bool transcriptionTerminated_;

public:
    Terminator(std::string name, std::string sequence);

    Terminator(const Terminator& other) = default;

    Terminator(Terminator&& other) noexcept;

    Terminator& operator=(const Terminator& other) = default;

    Terminator& operator=(Terminator&& other) noexcept;

    ~Terminator() override;

    std::string GetComponentType() const override;

    std::string Describe() const override;

    std::unique_ptr<BaseDnaComponent> Clone() const override;

    void TerminateTranscription();
};
