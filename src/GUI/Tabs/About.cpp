#include "GUI/Tabs/About.h"

#include <imgui.h>

namespace Jarvis::GuiTabs::About
{

void Draw()
{
    ImGui::TextUnformatted("Jarvis - Version 0.1.0 (Pre-Release)");
    ImGui::TextUnformatted("Copyright (c) 2026 Crypto137");
    ImGui::TextUnformatted("This software is licensed under the MIT License.");
    ImGui::TextUnformatted("See the included LICENSE file for more information.");
    ImGui::TextLinkOpenURL("https://github.com/Crypto137/Jarvis", "https://github.com/Crypto137/Jarvis");
}

}  // namespace Jarvis::GuiTabs::About
