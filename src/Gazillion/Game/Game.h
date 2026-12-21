#pragma once

#include <cstdint>

#include "Gazillion/Core/CommandLineArgs.h"
#include "Gazillion/Core/Collections/HashMap.h"
#include "Gazillion/Core/String/String.h"
#include "Gazillion/Core/System/Random.h"
#include "Gazillion/Core/System/Time.h"
#include "Gazillion/Game/Type/GameType.h"

namespace Gazillion
{

struct GameDatabase;
struct EntityManager;
struct RegionManager;
struct GuildManager;
struct EventScheduler;
struct AdminCommandManager;
struct GameNotificationManager;
struct GameDialogManager;
struct ArchiveMessageHandler;

struct LiveTuningData;

struct GameSettings
{
    uint32_t flags;
    GameDatabase* gameDatabase;
    uint32_t seed;
    TimeSpan fixedTimeBetweenUpdates;
    CommandLineArgs commandLine;
};

static_assert(sizeof(GameSettings) == 9272);

struct Game
{
    enum VTableSlot
    {
        eVTS_rtti_dummy,
        eVTS_getRTTI,
        eVTS_Destructor,
        eVTS_IsServerGame,
        eVTS_ToString,
        eVTS_GetCurrentServerGameId,
        eVTS_Update,
        eVTS_AllocateEntity,
        eVTS_DeallocateEntity,
        eVTS_AllocatePower,
        eVTS_AllocateRegion,
        eVTS_DeallocateRegion,
        eVTS_GetNetworkManager,
        eVTS_GetLiveTuningData,
        eVTS_SendUIMessage,
        eVTS_ValidateAppendReport,
        eVTS_GetCurrentRepId,
        eVTS_AccessMessageHandlerHash,
        eVTS_VerifyFailedForRepId,
        eVTS_gameIdPrefix,
        eVTS_doFixedTimeUpdate,

        eVTS_Last = eVTS_doFixedTimeUpdate,
    };

    using GetLiveTuningDataFn = const LiveTuningData* (__fastcall *)(Game* game);

    inline const LiveTuningData* GetLiveTuningData() { return static_cast<GetLiveTuningDataFn>(__vftable[eVTS_GetLiveTuningData])(this); }

    void** __vftable;
    uint32_t m_status;
    uint32_t m_flags;
    TimeSpan m_fixedTimeBetweenUpdates;
    FixedQuantumGameTime m_fixedQuantumGameTime;
    TimeSpan m_startTime;
    TimeSpan m_currentGameTime;
    uint32_t m_currentFrame;
    GameId m_gameId;
    Random m_random;
    bool m_isConsoleUI;
    Allocator* m_gameAllocator;
#if GAME_VERSION >= 53
    String m_emptyString;
#endif
    GameDatabase* m_gameDatabase;
    EntityManager* m_entityManager;
    RegionManager* m_regionManager;
    GuildManager* m_guildManager;
    EventScheduler* m_gameEventScheduler;
    char m_eventGroup[16];
    AdminCommandManager* m_adminCommandManager;
    GameNotificationManager* m_gameNotificationManager;
    GameDialogManager* m_gameDialogManager;
    bool m_debugging;
    uint32_t m_state;
    char m_sharedAutoBuffer[24];
    ReplicationId m_currentRepId;
    HashMap<ReplicationId, ArchiveMessageHandler*> m_messageHandlerHash;
    char m_tlsContext[48];
    uint64_t field198;
    uint64_t field1A0;
    uint64_t field1A8;
    const char* m_debugString;
    bool m_characterSelectV2Enabled;
    bool m_communityNewsV2Enabled;
    bool m_newPlayerExperienceEnabled;
    int32_t m_serverTimeOffsetUTC;
    bool m_useServerTimeOffset;
#if GAME_VERSION >= 52
    bool m_isDifficultySliderEnabled;
#endif
    bool m_missionTrackerV2Enabled;
    bool m_giftingEnabled;
    int32_t m_giftingAccountAgeInDaysRequired;
    int32_t m_giftingAvatarLevelRequired;
    int32_t m_giftingLoginCountRequired;
#if GAME_VERSION >= 52
    bool m_infinitySystemEnabled;
#endif
    int32_t m_chatBanVoteAccountAgeInDaysRequired;
    int32_t m_chatBanVoteAvatarLevelRequired;
    int32_t m_chatBanVoteLoginCountRequired;
#if GAME_VERSION >= 52
    bool m_orbisTrophiesEnabled;
    bool m_omegaMissionsEnabled;
#endif
#if GAME_VERSION >= 53
    bool m_dingoAchievementsEnabled;
    bool m_metaGamePanelV2Enabled;
#endif
};

#if GAME_VERSION == 48
static_assert(sizeof(Game) == 480);
#elif GAME_VERSION == 52
static_assert(sizeof(Game) == 488);
#elif GAME_VERSION == 53
static_assert(sizeof(Game) == 560);
#endif

}  // namespace Gazillion
