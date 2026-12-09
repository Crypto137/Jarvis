#include "GUI/GuiTabs.h"

#include "GUI/GuiImpl.h"
#include "GUI/Tabs/About.h"
#include "GUI/Tabs/Core.h"
#include "GUI/Tabs/Dashboard.h"
#include "GUI/Tabs/Game.h"
#include "GUI/Tabs/GameDatabase.h"
#include "GUI/Tabs/Logging.h"
#include "GUI/Tabs/XmlConfig.h"

namespace Jarvis::GuiTabs
{

void Initialize()
{
    GuiImpl& gui = GuiImpl::Instance();
    gui.ClearTabs();
    gui.RegisterTab({ "Dashboard",    &Dashboard::Draw });
    gui.RegisterTab({ "Logging",      &Logging::Draw });
    gui.RegisterTab({ "XmlConfig",    &XmlConfig::Draw });
    gui.RegisterTab({ "Core",         &Core::Draw });
    gui.RegisterTab({ "GameDatabase", &GameDatabase::Draw });
    gui.RegisterTab({ "Game",         &Game::Draw });
    gui.RegisterTab({ "About",        &About::Draw });
}

}  // namespace Jarvis::GuiTabs
