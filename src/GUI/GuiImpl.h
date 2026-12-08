#pragma once

#include <vector>

#include "GUI/GuiBase.h"

namespace Jarvis
{

struct VersionInfo;

using GuiDrawFn = void (*)();

struct GuiTab
{
    const char* name;
    GuiDrawFn func;
};

class GuiImpl : public GuiBase
{
public:
    GuiImpl(const GuiImpl&) = delete;
    GuiImpl& operator=(const GuiImpl&) = delete;
    GuiImpl(GuiImpl&&) = delete;
    GuiImpl& operator=(GuiImpl&&) = delete;

    static GuiImpl& Instance()
    {
        static GuiImpl instance;
        return instance;
    }

    void Draw() override;

    void RegisterTab(const GuiTab& tab);
    void ClearTabs();

private:
    GuiImpl() = default;
    ~GuiImpl() = default;

    std::vector<GuiTab> m_tabs;
    int m_selectedTab;
};

}  // namespace Jarvis
