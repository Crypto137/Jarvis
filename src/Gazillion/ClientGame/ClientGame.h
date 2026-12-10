#pragma once

#include <cstdint>
#include <utility>

#include "Gazillion/Core/Collections/Map.h"
#include "Gazillion/Core/Collections/Vector.h"
#include "Gazillion/Core/EventScheduler/Event.h"
#include "Gazillion/Core/String/String.h"
#include "Gazillion/Core/System/Time.h"
#include "Gazillion/Game/Game.h"
#include "Gazillion/Game/GameDatabase/LiveTuningManager.h"
#include "Gazillion/Game/Property/PropertyChangeWatcher.h"
#include "Gazillion/Game/Type/GameType.h"

namespace Gazillion
{

struct Player;
struct CPlayer;
struct Avatar;
struct CCommunityMember;
struct CParty;
struct MissionObjectiveUpdatedGameEvent;
struct EntityConditionGameEvent;

struct GameConnectionManager;
struct ClientGameAdapter;
struct LoginManager;
struct LocalPlayer;
struct AudioManager;
struct OverwolfManager;
struct ClientUIEventManager;
struct CatalogManager;
struct ConsoleCatalogManager;
struct ChatCommandManager;
struct LoadingScreenManager;
struct ThreadDispatcher;
struct PropertyCollection;

struct ClientGameSettings : GameSettings
{
    ClientGameAdapter* clientGameAdapter;
#if GAME_VERSION >= 52
    bool isConsoleUI;
    bool noCatalog;
    bool isConsole;
    bool flag2443;
#endif
};

struct ClientGame : Game
{
    using LeaderboardMapKey = std::pair<PrototypeGuid, uint64_t>;

#if GAME_VERSION >= 53
    event1<bool> eventv53;
#endif
    event1<Player> event1E0;
    event1<Player> event208;
    event1<Player> event230;
#if GAME_VERSION >= 52
    event1<Avatar> event268;
    event1<Avatar> event290;
    event1<Avatar> event2B8;
    event1<Avatar> event2E0;
    event1<CCommunityMember> event308;
    event1<CParty> event330;
    event1<MissionObjectiveUpdatedGameEvent> event358;
    event1<EntityConditionGameEvent> event380;
#endif

    GameConnectionManager* m_remoteServerManager;   // 0x410
    ClientGameAdapter* m_gameAdapter;
    LoginManager* m_loginManager;
#if GAME_VERSION >= 53
    char m_authTicket[224];     // protobuf
#else
    char m_authTicket[200];     // protobuf
#endif
#if GAME_VERSION >= 52
    uint32_t field488;
    String field490;
#endif
    int m_disconnectReason;
    bool flag33C;
#if GAME_VERSION >= 53
    bool m_isLoading;
    PrototypeDataRef m_loadingScreenRef;
#endif
    Vector<LocalPlayer> m_localPlayers;
    int m_soloPlayerIndex;
    AudioManager* m_audioManager;                   // 0x5A0
    OverwolfManager* m_overwolfManager;
    char m_connectionManagers[144];
    ClientUIEventManager* m_uiEventManager;
    int64_t field420;
    CParty* m_localPlayerParty;
    bool flag430;
#if GAME_VERSION >= 53
    DbGuid m_localPlayerDbGuid;
#endif
    GameId m_currentServerGameId;
    int64_t field440;
    bool flag448;
    bool m_playerRequestedQuit;
    bool flag44A;
    bool m_hasTimeSync;
    bool m_suppressPartyEvents;
    bool m_skipCinematics;
    bool m_noCatalog;
#if GAME_VERSION >= 52
    bool m_noRosterCatalog;
    CatalogManager* m_catalogManager;
    ConsoleCatalogManager* m_consoleCatalogManager;
    uint64_t field5F8;
#endif
    ChatCommandManager* m_chatCommandManager;
    LoadingScreenManager* m_loadingScreenManager;
    int64_t m_time460;
    ThreadDispatcher* m_threadDispatcher;
    bool m_achievementsEnabled;
    bool m_leaderboardsEnabled;
#if GAME_VERSION >= 53
    bool m_raidPanelEnabled;
    bool m_gamepadMetricsSent[2];
#endif
#if GAME_VERSION >= 52
    int32_t m_serverPlatformType;
#endif
    Map<LeaderboardMapKey, void> m_cachedLeaderboardReports;    // TValue is LeaderboardReport protobuf
    Map<LeaderboardMapKey, TimeSpan> m_leaderboardScoreUpdateTimestamps;
#if GAME_VERSION <= 48
    LiveTuningData m_liveTuningData;
#endif
#if GAME_VERSION >= 53
    int64_t m_accountRank;
    uint64_t m_accountRankScore;
#endif
#if GAME_VERSION >= 52
    PropertyCollection* m_uiBlackboard;
    PropertyChangeWatcherCallback<ClientGame> m_uiBlackboardPropertyChangeCallback;
#endif
#if GAME_VERSION >= 53
    bool m_showItemAffixCompare;
    bool m_showItemAffixRollRange;
    CPlayer* m_soloPlayer;
#endif
    DateTime m_lastDisplayedAchievementCompletedDate;
    Vector<uint32_t> m_achievementsToSendDataUpdateToUI;        // AchievementId
    char eventGroup7D8[16];
    char m_gracefulQuitTimeoutEvent[24];
#if GAME_VERSION >= 52
    void* m_voiceChatManager[2];    // shared_ptr
#endif
};

#if GAME_VERSION == 48
static_assert(sizeof(ClientGame) == 2048);
#elif GAME_VERSION == 52
static_assert(sizeof(ClientGame) == 1808);
#elif GAME_VERSION == 53
static_assert(sizeof(ClientGame) == 2000);
#endif

}  // namespace Gazillion
