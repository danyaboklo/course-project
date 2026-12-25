#pragma once

class IActivatable
{
public:
    virtual ~IActivatable() noexcept = default;

    virtual void Activate() = 0;
    virtual void Deactivate() = 0;
    [[nodiscard]] virtual bool IsActive() const = 0;
};
