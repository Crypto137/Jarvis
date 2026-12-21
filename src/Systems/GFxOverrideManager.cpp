#include "Systems/GFxOverrideManager.h"

#include <cstdio>
#include <filesystem>
#include <string>
#include <string_view>

#include "Core/Utils/Hashing.h"
#include "Gazillion/Game/GameDatabase/GameDatabasePaths.h"
#include "Gazillion/Core/Tracing/Tracing.h"

namespace Jarvis
{

constexpr std::string_view kPackagePrefix = "/ package/";

GFxOverrideManager::GFxOverrideManager() :
    m_enabled(false)
{
}

bool GFxOverrideManager::Initialize()
{
    m_enabled = false;
    m_overrides.clear();

    Gazillion::GameDatabasePaths* paths = Gazillion::GameDatabasePaths::Singleton();
    if (!paths)
        return false;

    char gfxRoot[260];
    snprintf(gfxRoot, sizeof(gfxRoot), "%s/GFx", paths->m_dataRootFullPath.ToAnsi());

    if (std::filesystem::exists(gfxRoot) && std::filesystem::is_directory(gfxRoot))
    {
        m_gfxRoot = gfxRoot;
        m_enabled = true;
        Gazillion::Tracing::OutputToLog(TRACE_LEVEL_INFORMATION, "[Jarvis.GFxOverrideManager]", TRACE_FLAG_CORE, "Found GFx directory, overrides enabled");
    }

    return true;
}

bool GFxOverrideManager::ApplyOverride(const char*& path)
{
    if (!path)
        return false;

    if (!m_enabled)
        return false;

    std::string_view pathView(path);
    if (!pathView._Starts_with(kPackagePrefix))
        return false;

    uint32_t hash = Hashing::Djb2(path);

    // Check if we have an existing cached override for this
    const char* pathOverride = GetCachedPathOverride(hash);
    if (pathOverride)
    {
        path = pathOverride;
        return true;
    }

    // No cached override, see if we need to create a new one.
    char diskPath[260];
    snprintf(diskPath, sizeof(diskPath), "%s/%s", m_gfxRoot.c_str(), path + kPackagePrefix.size());

    if (!std::filesystem::exists(diskPath))
        return false;

    auto pair = m_overrides.emplace(hash, std::string(diskPath));
    if (!pair.second)
    {
        Gazillion::Tracing::OutputToLog(TRACE_LEVEL_WARNING, "[Jarvis.GFxOverrideManager]", TRACE_FLAG_CORE, "Failed to insert override for %s", path);
        return false;
    }

    pathOverride = pair.first->second.c_str();
    Gazillion::Tracing::OutputToLog(TRACE_LEVEL_INFORMATION, "[Jarvis.GFxOverrideManager]", TRACE_FLAG_CORE, "Found GFx override: %s => %s", path, pathOverride);
    path = pathOverride;
    return true;
}

const char* GFxOverrideManager::GetCachedPathOverride(uint32_t hash)
{
    auto it = m_overrides.find(hash);
    if (it == m_overrides.end())
        return nullptr;

    const std::string& pathOverride = it->second;

    if (!std::filesystem::exists(pathOverride))
    {
        // Stale file path, get rid of it
        m_overrides.erase(it);
        Gazillion::Tracing::OutputToLog(TRACE_LEVEL_INFORMATION, "[Jarvis.GFxOverrideManager]", TRACE_FLAG_CORE, "Removed stale cached path override %s", pathOverride.c_str());
        return nullptr;
    }

    return pathOverride.c_str();
}

}  // namespace Jarvis
