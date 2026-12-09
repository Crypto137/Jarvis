#include "GUI/Tabs/GameDatabase.h"

#include <imgui.h>

#include "Gazillion/Game/GameDatabase/GameDatabasePaths.h"

namespace Jarvis::GuiTabs::GameDatabase
{

void Draw()
{
    Gazillion::GameDatabasePaths* gameDatabasePaths = Gazillion::GameDatabasePaths::Singleton();
    if (gameDatabasePaths && ImGui::CollapsingHeader("GameDatabasePaths", ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Text("m_dataRootFullPath: %s", gameDatabasePaths->m_dataRootFullPath.ToAnsi());
        ImGui::Text("m_gameDataRootFullPath: %s", gameDatabasePaths->m_gameDataRootFullPath.ToAnsi());
        ImGui::Text("m_configRootFullPath: %s", gameDatabasePaths->m_configRootFullPath.ToAnsi());
        ImGui::Text("m_rootTranslationRefPath: %s", gameDatabasePaths->m_rootTranslationRefPath.ToAnsi());
        ImGui::Text("m_calligraphyPakPath: %s", gameDatabasePaths->m_calligraphyPakPath.ToAnsi());

        ImGui::Text("m_fullPaths:");
        size_t i = 0;
        for (Gazillion::String* str = gameDatabasePaths->m_fullPaths.first; str != gameDatabasePaths->m_fullPaths.last; str++)
            ImGui::Text("  [%d] %s", i++, str->ToAnsi());

        ImGui::Text("m_relativePaths:");
        i = 0;
        for (Gazillion::String* str = gameDatabasePaths->m_relativePaths.first; str != gameDatabasePaths->m_relativePaths.last; str++)
            ImGui::Text("  [%d] %s", i++, str->ToAnsi());
    }
}

}  // namespace Jarvis::GuiTabs::GameDatabase
