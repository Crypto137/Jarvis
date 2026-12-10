#pragma once

#include "Gazillion/Core/Collections/Vector.h"
#include "Gazillion/Core/String/String.h"

namespace Gazillion
{

struct Allocator;

struct GameDatabasePaths
{
    inline static GameDatabasePaths** s_singleton;

    inline static GameDatabasePaths* Singleton()
    {
        if (!s_singleton)
            return nullptr;

        return *s_singleton;
    }

    String m_dataRootFullPath;
    String m_gameDataRootFullPath;
    String m_configRootFullPath;
    String m_rootTranslationRefPath;
    String m_calligraphyPakPath;
    Vector<String> m_fullPaths;
    Vector<String> m_relativePaths;
    Allocator* m_allocator;
};

static_assert(sizeof(GameDatabasePaths) == 464);

}  // namespace Gazillion
