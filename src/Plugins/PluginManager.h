#pragma once

#include <mutex>
#include <string>
#include <vector>

#include "Core/Singleton.h"
#include "Plugins/PluginApi.h"

namespace Jarvis
{

class PluginManager : public Singleton<PluginManager>
{
public:
    void Initialize();
    void Shutdown();

    void GetPluginMetadata(std::vector<PluginMetadata>& pluginMetadata);

private:
    struct PluginEntry
    {
        PluginMetadata metadata;
        PluginShutdownFunc onShutdown;
    };

    PluginInitResult LoadPlugin(const std::wstring& filePath);

    std::vector<PluginEntry> m_plugins;
    std::mutex m_pluginsMutex;
};

}  // namespace jarvis
