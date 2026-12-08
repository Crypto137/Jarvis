#pragma once

#include <atomic>

namespace Jarvis
{

struct VersionInfo;

class GuiBase
{
public:
    inline void Toggle() { m_isToggled = !m_isToggled; }
    inline bool IsToggled() const { return m_isToggled; }

    virtual void Draw() = 0;

private:
    std::atomic<bool> m_isToggled;
};

}  // namespace Jarvis
