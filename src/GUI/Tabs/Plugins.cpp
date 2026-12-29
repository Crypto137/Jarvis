#include <imgui.h>

#include "Plugins/PluginApi.h"
#include "Plugins/PluginManager.h"

namespace Jarvis::GuiTabs::Plugins
{

namespace
{

bool s_initialized = false;
std::vector<PluginMetadata> s_plugins;

}

void Draw()
{
    if (!s_initialized)
    {
        PluginManager::Instance().GetPluginMetadata(s_plugins);
        s_initialized = true;
    }

    if (ImGui::CollapsingHeader("Plugins", ImGuiTreeNodeFlags_DefaultOpen))
    {
        if (!s_plugins.empty())
        {
            for (auto& plugin : s_plugins)
            {
                ImGui::Text("  %s", plugin.name);
                ImGui::Text("  Version: %s", plugin.version);
                ImGui::Text("  Developer: %s", plugin.developer);
                ImGui::TextWrapped(plugin.description);
                ImGui::Separator();
            }
        }
        else
        {
            ImGui::TextWrapped("No plugins are currently loaded.");
        }
    }
}

}  // namespace Jarvis::GuiTabs::Plugins
