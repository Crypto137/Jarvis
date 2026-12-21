#pragma once

#include <cstdint>
#include <map>
#include <string>

#include "Core/Singleton.h"

namespace Jarvis
{

class GFxOverrideManager : public Singleton<GFxOverrideManager>
{
    friend class Singleton<GFxOverrideManager>;

public:
    bool Initialize();

    bool ApplyOverride(const char*& path);

private:
    GFxOverrideManager();

    const char* GetCachedPathOverride(uint32_t hash);

    std::string m_gfxRoot;
    std::map<uint32_t, std::string> m_overrides;
    bool m_enabled;
};

}  // namespace Jarvis
