#include "Plugins/PluginManager.h"

#include "Plugins/PluginApiImpl.h"

namespace Jarvis
{

void PluginManager::Initialize()
{
    // TODO: load the dlls, get exported functions
    // PluginInitResult JarvisPlugin_Init(PluginInitData* initData)
    // void JarvisPlugin_Shutdown()
}

void PluginManager::Shutdown()
{
    while (!m_plugins.empty())
    {
        auto& plugin = m_plugins.back();
        if (plugin.OnShutdown)
            plugin.OnShutdown();

        m_plugins.pop_back();
    }
}

}  // namespace Jarvis
