#include "Plugins/PluginManager.h"

#include <cstdio>
#include <string>
#include <string_view>

#include <windows.h>

#include "Gazillion/Core/Tracing/Tracing.h"
#include "Plugins/PluginApiImpl.h"
#include "Systems/JarvisConfig.h"

namespace Jarvis
{

namespace
{

std::wstring GetModuleDirectory()
{
    wchar_t buffer[MAX_PATH];
    DWORD fileNameLen = GetModuleFileNameW(nullptr, buffer, sizeof(buffer));
    if (fileNameLen == 0 || fileNameLen == MAX_PATH)
        return std::wstring();

    std::wstring_view view(buffer, fileNameLen);

    size_t pos = view.find_last_of(L"\\/");
    if (pos == std::wstring_view::npos)
        return std::wstring();

    return std::wstring(view.substr(0, pos));
}

}  // namespace

void PluginManager::Initialize()
{
    std::wstring moduleDirectory = GetModuleDirectory();
    if (moduleDirectory.empty())
        return;

    std::wstring pluginDirectory = moduleDirectory + L"\\Plugins\\";
    std::wstring searchPath = pluginDirectory + L"*.dll";

    WIN32_FIND_DATAW findData;
    HANDLE hFind = FindFirstFileW(searchPath.c_str(), &findData);
    if (hFind == INVALID_HANDLE_VALUE)
        return;

    do
    {
        if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            continue;

        std::wstring pluginPath = pluginDirectory + findData.cFileName;

        PluginInitResult result = LoadPlugin(pluginPath);
        if (result)
        {
            // TODO: implement wchar to char conversion to be able to output the file name to log?
            Gazillion::Tracing::OutputToLog(TRACE_LEVEL_WARNING, "[Jarvis.PluginManager]", TRACE_FLAG_CORE, "Failed to load plugin (error code %d)", result);
        }

    } while (FindNextFileW(hFind, &findData));

    FindClose(hFind);
}

void PluginManager::Shutdown()
{
    std::unique_lock<std::mutex>(m_pluginsMutex);
    PluginApiImpl::HookThreadScope hookScope;

    while (!m_plugins.empty())
    {
        auto& plugin = m_plugins.back();
        if (plugin.onShutdown)
            plugin.onShutdown();

        Gazillion::Tracing::OutputToLog(TRACE_LEVEL_INFORMATION, "[Jarvis.PluginManager]", TRACE_FLAG_CORE, "Unloaded plugin: %s", plugin.metadata.name);

        m_plugins.pop_back();
    }
}

void PluginManager::GetPluginMetadata(std::vector<PluginMetadata>& pluginMetadata)
{
    std::unique_lock<std::mutex>(m_pluginsMutex);

    pluginMetadata.reserve(m_plugins.size());
    for (auto& plugin : m_plugins)
    {
        pluginMetadata.push_back(plugin.metadata);
    }
}

PluginInitResult PluginManager::LoadPlugin(const std::wstring& filePath)
{
    PluginInitResult result = ePIR_GenericFailure;

    HMODULE hMod = LoadLibraryW(filePath.c_str());
    if (!hMod)
        return ePIR_GenericFailure;

    PluginInitFunc initFunc = reinterpret_cast<PluginInitFunc>(GetProcAddress(hMod, "JarvisPlugin_Init"));
    if (!initFunc)
        goto cleanup;

    PluginShutdownFunc shutdownFunc = reinterpret_cast<PluginShutdownFunc>(GetProcAddress(hMod, "JarvisPlugin_Shutdown"));
    if (!shutdownFunc)
        goto cleanup;

    {
        PluginMetadata metadata{};

        PluginInitData initData{};
        initData.apiVersion = kCurrentApiVersion;
        std::snprintf(initData.gameVersion, sizeof(initData.gameVersion), JarvisConfig::Instance().GetGameVersion());
        initData.api = &PluginApiImpl::g_Instance;
        initData.metadata = &metadata;
        
        {
            PluginApiImpl::HookThreadScope hookScope;
            result = initFunc(&initData);
        }

        if (result)
            goto cleanup;

        {
            std::unique_lock<std::mutex>(m_pluginsMutex);
            m_plugins.push_back({ metadata, shutdownFunc });
        }

        Gazillion::Tracing::OutputToLog(TRACE_LEVEL_INFORMATION, "[Jarvis.PluginManager]", TRACE_FLAG_CORE, "Loaded plugin: %s (%s) by %s",
            metadata.name, metadata.version, metadata.developer);

        return ePIR_Success;
    }

cleanup:
    FreeLibrary(hMod);
    return result;
}

}  // namespace Jarvis
