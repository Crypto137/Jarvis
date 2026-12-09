#pragma once

namespace Jarvis
{

struct GuiTabSettings
{
    // Dashboard
    const char* gameVersion;
};

namespace GuiTabs
{

void Initialize(const GuiTabSettings& settings);

}  // namespace GuiTabs

}  // namespace Jarvis
