#include "Plugins/PluginManager.h"

#include <cstdio>
#include <string>
#include <string_view>

#include <windows.h>

#include "Gazillion/Core/IO/IO.h"
#include "Gazillion/Core/Tracing/Tracing.h"
#include "Plugins/PluginApiImpl.h"
#include "Systems/JarvisConfig.h"

namespace Jarvis
{

namespace
{

constexpr Gazillion::IO::SymbolicLookupTable<int> s_pluginInitResultLookupTable[] =
{
    { ePIR_Success,                     "Success" },
    { ePIR_GenericFailure,              "Generic Failure" },
    { ePIR_IncompatibleApiVersion,      "Incompatible API version" },
    { ePIR_IncompatibleGameVersion,     "Incompatible game version" },
    { ePIR_IncompatibleGameVersion,     "Incompatible server" },
    { ePIR_InvalidPluginDll,            "Invalid plugin DLL" },
};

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

std::string WideCharToString(const wchar_t* str)
{
    if (!str || !*str)
        return {};

    size_t size = WideCharToMultiByte(CP_UTF8, 0, str, -1, nullptr, 0, nullptr, nullptr);
    if (size == 0)
        return {};

    std::string result(size - 1, '\0');
    WideCharToMultiByte(CP_UTF8, 0, str, -1, result.data(), size, nullptr, nullptr);

    return result;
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
            std::string fileName = WideCharToString(findData.cFileName);
            const char* resultText = Gazillion::IO::LookupValueToName<int>(result, s_pluginInitResultLookupTable, nullptr);
            Gazillion::Tracing::OutputToLog(TRACE_LEVEL_WARNING, "[Jarvis.PluginManager]", TRACE_FLAG_CORE, "Failed to load %s: %s (result code %d)",
                fileName.c_str(), resultText, result);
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

    HMODULE hModule = LoadLibraryW(filePath.c_str());
    if (!hModule)
        return ePIR_InvalidPluginDll;

    PluginInitFunc initFunc = reinterpret_cast<PluginInitFunc>(GetProcAddress(hModule, "JarvisPlugin_Init"));
    PluginShutdownFunc shutdownFunc = reinterpret_cast<PluginShutdownFunc>(GetProcAddress(hModule, "JarvisPlugin_Shutdown"));

    if (!initFunc || !shutdownFunc)
    {
        result = ePIR_InvalidPluginDll;
        goto cleanup;
    }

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
    FreeLibrary(hModule);
    return result;
}

}  // namespace Jarvis
