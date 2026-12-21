#include "GUI/GuiImpl.h"

#include "imgui.h"

#include "Systems/JarvisConfig.h"

namespace Jarvis
{

namespace
{

constexpr int s_windowWidth = 640;
constexpr int s_windowHeight = 480;
constexpr int s_sidebarWidth = 120;

constexpr ImVec4 s_selectedColor = { 0.30f, 0.44f, 0.60f, 1.0f };

}

void GuiImpl::Draw()
{
    bool devMode = JarvisConfig::Instance().IsDevModeEnabled();

    ImGui::SetNextWindowSize(ImVec2(s_windowWidth, s_windowHeight), ImGuiCond_FirstUseEver);

    if (ImGui::Begin("JARVIS Control Panel"))
    {
        ImGui::BeginChild("Sidebar", ImVec2(s_sidebarWidth, 0), ImGuiChildFlags_Borders);
        for (int i = 0; i < m_tabs.size(); ++i)
        {
            if (!devMode && m_tabs[i].devModeOnly)
                continue;

            bool isSelected = i == m_selectedTab;

            if (isSelected)
                ImGui::PushStyleColor(ImGuiCol_Button, s_selectedColor);

            if (ImGui::Button(m_tabs[i].name, ImVec2(-1, 0)))
                m_selectedTab = i;

            if (isSelected)
                ImGui::PopStyleColor();

        }
        ImGui::EndChild();

        ImGui::SameLine();

        ImGui::BeginChild("Content");
        if (m_selectedTab >= 0 && m_selectedTab < m_tabs.size())
        {
            const GuiDrawFn& func = m_tabs[m_selectedTab].func;
            if (func)
                func();
        }
        ImGui::EndChild();
    }

    ImGui::End();
}

void GuiImpl::RegisterTab(const GuiTab& tab)
{
    m_tabs.push_back(tab);
}

void GuiImpl::ClearTabs()
{
    m_tabs.clear();
}

}  // namespace Jarvis
