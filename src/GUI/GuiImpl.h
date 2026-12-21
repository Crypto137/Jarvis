#pragma once

#include <vector>

#include "Core/Singleton.h"
#include "GUI/GuiBase.h"

namespace Jarvis
{

using GuiDrawFn = void (*)();

struct GuiTab
{
    const char* name;
    GuiDrawFn func;
    bool devModeOnly;
};

class GuiImpl : public Singleton<GuiImpl>, public GuiBase
{
public:
    void Draw() override;

    void RegisterTab(const GuiTab& tab);
    void ClearTabs();

private:
    std::vector<GuiTab> m_tabs;
    int m_selectedTab;
};

}  // namespace Jarvis
