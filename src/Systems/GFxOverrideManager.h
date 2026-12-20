#pragma once

#include <cstdint>
#include <map>
#include <string>

namespace Jarvis
{

class GFxOverrideManager
{
public:
    GFxOverrideManager(const GFxOverrideManager&) = delete;
    GFxOverrideManager& operator=(const GFxOverrideManager&) = delete;
    GFxOverrideManager(GFxOverrideManager&&) = delete;
    GFxOverrideManager& operator=(GFxOverrideManager&&) = delete;

    static GFxOverrideManager& Instance()
    {
        static GFxOverrideManager instance;
        return instance;
    }

    bool Initialize();

    bool ApplyOverride(const char*& path);

private:
    GFxOverrideManager();
    ~GFxOverrideManager() = default;

    const char* GetCachedPathOverride(uint32_t hash);

    std::string m_gfxRoot;
    std::map<uint32_t, std::string> m_overrides;
    bool m_enabled;
};

}  // namespace Jarvis
