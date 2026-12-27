#pragma once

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

private:
    struct PluginEntry
    {
        PluginMetadata metadata;
        PluginShutdownFunc onShutdown;
    };

    PluginInitResult LoadPlugin(const std::wstring& filePath);

    std::vector<PluginEntry> m_plugins;
};

}  // namespace jarvis
