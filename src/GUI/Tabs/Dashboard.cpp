#include <imgui.h>

#include "Gazillion/ClientGame/ClientApp.h"
#include "Systems/JarvisConfig.h"

namespace Jarvis::GuiTabs::Dashboard
{

void Draw()
{
    bool devMode = JarvisConfig::Instance().IsDevModeEnabled();

    if (ImGui::CollapsingHeader("Welcome!", ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::TextWrapped("If you see this text, it means you have the JARVIS code extension mod installed and running.");
        ImGui::TextWrapped("Press F8 again to hide this menu.");

        if (devMode)
        {
            if (ImGui::Button("Disable Dev Mode"))
                JarvisConfig::Instance().SetIsDevModeEnabled(false);
        }
        else
        {
            if (ImGui::Button("Enable Dev Mode"))
                JarvisConfig::Instance().SetIsDevModeEnabled(true);
        }
    }

    if (!devMode)
        return;

    if (ImGui::CollapsingHeader("General", ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Text("Game Version: %s", JarvisConfig::Instance().GetGameVersion());
        ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
    }
}

}  // Jarvis::GuiTabs::Dashboard
