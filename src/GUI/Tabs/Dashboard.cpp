#include "GUI/Tabs/Dashboard.h"

#include <imgui.h>

#include "Gazillion/ClientGame/ClientApp.h"

namespace Jarvis::GuiTabs::Dashboard
{

void Draw()
{
    if (ImGui::CollapsingHeader("General", ImGuiTreeNodeFlags_DefaultOpen))
    {
        //ImGui::Text("Game Version: %s", s_settings.gameVersion);
        ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);

        Gazillion::ClientApp* clientApp = Gazillion::ClientApp::Singleton();
        if (clientApp)
            ImGui::Text("ClientApp.m_nextGameId: %d", clientApp->m_nextGameId);
    }
}

}  // Jarvis::GuiTabs::Dashboard
