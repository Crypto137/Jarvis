#include "Hooks/Implementations/PakFileSystemWrapper.h"

#include <cstdio>

#include "Gazillion/Core/System/Time.h"
#include "Gazillion/Core/Tracing/Tracing.h"
#include "Gazillion/Game/GameDatabase/GameDatabasePaths.h"
#include "Systems/JarvisConfig.h"

namespace Jarvis::PakFileSystemWrapper
{

namespace
{

constexpr int kPatchPakId = 2;

bool s_patchPakEnabled = false;

bool GetPatchPakPath(char* buffer, size_t len)
{
    const JarvisConfig& config = JarvisConfig::Instance();

    if (!config.IsPatchPakEnabled())
        return false;

    Gazillion::GameDatabasePaths* paths = Gazillion::GameDatabasePaths::Singleton();
    if (!paths)
        return false;

    snprintf(buffer, len, "%s/%s", paths->m_gameDataRootFullPath.ToAnsi(), config.GetPatchPakName());
    return true;
}

}  // namespace

bool __fastcall PakFileSystem_Configure(Gazillion::PakFileSystem* pakFileSystem, Gazillion::Vector<Gazillion::PakFileConfigurationSetting*>& settings, bool maxLoad)
{
    char patchPakPath[260];
    if (GetPatchPakPath(patchPakPath, sizeof(patchPakPath)))
    {
        Gazillion::Tracing::OutputToLog(TRACE_LEVEL_INFORMATION, "[Jarvis]", TRACE_FLAG_CORE, "PakFileSystem::Configure(): PatchPak = %s", patchPakPath);
        
        Gazillion::String path{};
        path.m_ExternalBuffer = patchPakPath;
        Gazillion::PakFileConfigurationSetting patchSettings{};
        patchSettings.filePath = &path;
        settings.push_back(&patchSettings);
        s_patchPakEnabled = true;
    }

    return g_PakFileSystem_Configure(pakFileSystem, settings, maxLoad);
}

void* __fastcall PakFileSystem_LoadFromPak(Gazillion::PakFileSystem* pakFileSystem, Gazillion::String* fname, uint8_t flags, int pakId)
{
    if (s_patchPakEnabled && g_PakFileSystem_GetModTime)
    {
        Gazillion::DateTime modTime;
        if (g_PakFileSystem_GetModTime(pakFileSystem, fname, &modTime, kPatchPakId))
        {
            Gazillion::Tracing::OutputToLog(TRACE_LEVEL_INFORMATION, "[Jarvis]",
                TRACE_FLAG_CORE, "PakFileSystem::LoadFromPak(): Loading patched file (fname = %s)", fname->ToAnsi());

            return g_PakFileSystem_LoadFromPak(pakFileSystem, fname, flags, kPatchPakId);
        }
    }

    return g_PakFileSystem_LoadFromPak(pakFileSystem, fname, flags, pakId);
}

}  // namespace Gazillion::PakFileSystemWrapper
