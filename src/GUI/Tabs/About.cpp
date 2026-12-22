#include <imgui.h>

#include "version.h"

namespace Jarvis::GuiTabs::About
{

void Draw()
{
    ImGui::Text("JARVIS %s (%s @ %s)", PROJECT_VERSION, PROJECT_GIT_BRANCH, PROJECT_GIT_COMMIT);
    ImGui::Text("Build Time: %s", PROJECT_BUILD_TIME);
    ImGui::TextUnformatted("Copyright (c) 2026 Crypto137");
    ImGui::TextUnformatted("This software is licensed under the MIT License.");
    ImGui::TextUnformatted("See the included LICENSE.txt file for more information.");
    ImGui::TextLinkOpenURL("https://github.com/Crypto137/Jarvis", "https://github.com/Crypto137/Jarvis");
}

}  // namespace Jarvis::GuiTabs::About
