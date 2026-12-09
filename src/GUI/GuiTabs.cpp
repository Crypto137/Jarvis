#include "GUI/GuiTabs.h"

#include "GUI/GuiImpl.h"

#define GUI_TAB_DECLARE(tabName) namespace Jarvis::GuiTabs::tabName { void Draw(); }
#define GUI_TAB_REGISTER(tabName) gui.RegisterTab({ #tabName, &tabName::Draw });

GUI_TAB_DECLARE(About)
GUI_TAB_DECLARE(Core)
GUI_TAB_DECLARE(Dashboard)
GUI_TAB_DECLARE(Game)
GUI_TAB_DECLARE(GameDatabase)
GUI_TAB_DECLARE(Logging)
GUI_TAB_DECLARE(XmlConfig)

namespace Jarvis::GuiTabs
{

void Initialize()
{
    GuiImpl& gui = GuiImpl::Instance();
    gui.ClearTabs();

    GUI_TAB_REGISTER(Dashboard)
    GUI_TAB_REGISTER(Logging)
    GUI_TAB_REGISTER(XmlConfig)
    GUI_TAB_REGISTER(Core)
    GUI_TAB_REGISTER(GameDatabase)
    GUI_TAB_REGISTER(Game)
    GUI_TAB_REGISTER(About)
}

}  // namespace Jarvis::GuiTabs
