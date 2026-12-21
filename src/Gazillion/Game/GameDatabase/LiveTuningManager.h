#pragma once

#include <cstdint>

#include "Gazillion/Core/CriticalSection.h"
#include "Gazillion/Core/Singleton.h"
#include "Gazillion/Core/Collections/FixedBitArray.h"
#include "Gazillion/Core/Collections/Map.h"
#include "Gazillion/Core/Collections/Vector.h"
#include "Gazillion/ProtocolsNative/CommonMessages.h"
#include "Gazillion/ProtocolsNative/GameServerToClient.h"

namespace Gazillion
{

struct LiveTuningData
{
    static constexpr float kDefaultTuningVarValue = 1.0f;

    template <size_t kSize>
    struct TuningVarArray
    {
        float m_data[kSize];
    };

    int32_t m_changeNum;
    bool m_dirty;
    NetMessageLiveTuningUpdate m_updateMessage;
    
    TuningVarArray<eGTV_NumGlobalTuningVars> m_globalTuningVars;
    fixed_bitarray<eGTV_NumGlobalTuningVars> m_globalWhitelistBits;

    Vector<TuningVarArray<eATV_NumAreaTuningVars>> m_perAreaTuningVars;

    Vector<TuningVarArray<eLTTV_NumLootTableTuningVars>> m_perLootTableTuningVars;

    Vector<TuningVarArray<eMTV_NumMissionTuningVars>> m_perMissionTuningVars;

    Vector<TuningVarArray<eWETV_NumWorldEntityTuningVars>> m_perWorldEntityTuningVars;
    fixed_bitarray<eWETV_NumWorldEntityTuningVars> m_worldEntityWhitelistBits;

    Vector<TuningVarArray<ePOTV_NumPopulationObjectTuningVars>> m_perPopObjTuningVars;

    Vector<TuningVarArray<ePTV_NumPowerTuningVars>> m_perPowerTuningVars;
    fixed_bitarray<ePTV_NumPowerTuningVars> m_powerWhitelistBits;

    Vector<TuningVarArray<eRTV_NumRegionTuningVars>> m_perRegionTuningVars;
    fixed_bitarray<eRTV_NumRegionTuningVars> m_regionWhitelistBits;

    Vector<TuningVarArray<eAETV_NumAvatarEntityTuningVars>> m_perAvatarTuningVars;
    fixed_bitarray<eAETV_NumAvatarEntityTuningVars> m_avatarWhitelistBits;

    Vector<TuningVarArray<eCTV_NumConditionTuningVars>> m_perConditionTuningVars;

    Vector<TuningVarArray<ePETV_NumPublicEventTuningVars>> m_perPublicEventTuningVars;
    fixed_bitarray<ePETV_NumPublicEventTuningVars> ePETV_NumPublicEventTuningVars;

#if GAME_VERSION >= 52
    Vector<TuningVarArray<eMFTV_NumMetricsFrequencyTuningVars>> m_perMetricsFrequencyTuningVars;
#endif

#if GAME_VERSION >= 53
    Vector<TuningVarArray<eDTTV_NumDifficultyTuningTuningVars>> m_perDifficultyTuningTuningVars;
#endif

    Map<int32_t, void*> m_lootGroups;   // WorldEntityPrototypeListPtr
};

#if GAME_VERSION == 48
static_assert(sizeof(LiveTuningData) == 720);
#elif GAME_VERSION == 52
static_assert(sizeof(LiveTuningData) == 792);
#elif GAME_VERSION == 53
static_assert(sizeof(LiveTuningData) == 848);
#endif

struct LiveTuningManager : Singleton<LiveTuningManager>
{
    LiveTuningData m_liveTuningData;
    CriticalSection m_criticalSection;
    int32_t m_lastUpdateChangeNum;
};

#if GAME_VERSION == 48
static_assert(sizeof(LiveTuningManager) == 792);
#elif GAME_VERSION == 52
static_assert(sizeof(LiveTuningManager) == 864);
#elif GAME_VERSION == 53
static_assert(sizeof(LiveTuningManager) == 920);
#endif

}  // namespace Gazillion
