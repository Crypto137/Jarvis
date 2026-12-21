#pragma once

#include <cstdint>
#include <utility>

#include "Gazillion/Core/Collections/Map.h"
#include "Gazillion/Core/Collections/Vector.h"
#include "Gazillion/Core/EventScheduler/Event.h"
#include "Gazillion/Core/EventScheduler/EventScheduler.h"
#include "Gazillion/Core/String/String.h"
#include "Gazillion/Core/System/Time.h"
#include "Gazillion/Game/Game.h"
#include "Gazillion/Game/GameDatabase/LiveTuningManager.h"
#include "Gazillion/Game/Property/PropertyChangeWatcher.h"
#include "Gazillion/Game/Type/GameType.h"
#include "Gazillion/ProtocolsNative/AuthMessages.h"
#include "Gazillion/ProtocolsNative/CommonMessages.h"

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
struct InteractionDialog;
struct CatalogManager;
struct ConsoleCatalogManager;
struct ChatCommandManager;
struct LoadingScreenManager;
struct ThreadDispatcher;
struct PropertyCollection;

enum BugSubmissionResultType
{
    BugSubmitFailed,
    BugSubmitSuccess,
    BugSubmitDescriptionNeeded,
};

struct BugSubmissionResult
{
    bool flag0;
    BugSubmissionResultType type;
};

struct ClientGameSettings : GameSettings
{
    ClientGameAdapter* clientGameAdapter;
#if GAME_VERSION >= 52
    bool isConsoleUI;
    bool noCatalog;
    bool isConsole;
    bool voiceChatEnabled;
#endif
};

struct ClientGame : Game
{
    enum VTableSlot
    {
        eVTS_LastParentSlot = Game::eVTS_Last,

        eVTS_GetBotId,
#if GAME_VERSION >= 52
        eVTS_IsBotGame,
#endif
#if GAME_VERSION >= 53
        eVTS_ShowItemAffixCompare,
#endif
        eVTS_ShowItemAffixRollRange,
    };

    using LeaderboardMapKey = std::pair<PrototypeGuid, uint64_t>;

#if GAME_VERSION >= 53
    event1<bool> LoadingStateChange;                    // AudioManager::OnLoadingStateChange()
#endif
    event1<Player> PlayerEnteredGame;                   // CMetaGame::OnPlayerEnteredGame()
    event1<Player> PlayerLeftGame;                      // CMetaGame::OnPlayerLeftGame()
    event1<Player> PlayerSwitchedAvatar;                // CMetaGame::OnPlayerSwitchedAvatar()
#if GAME_VERSION >= 52
    event1<Avatar> AvatarEnteredGame;
    event1<Avatar> AvatarLeftGame;
    event1<Avatar> AvatarEquippedPower;
    event1<Avatar> AvatarUnequippedPower;
    event1<CCommunityMember> CommunityMemberChanged;    // ClientVoiceChatManager::onCommunityMemberChanged()
    event1<CParty> PartyChanged;                        // ClientVoiceChatManager::onPartyChanged()
    event1<MissionObjectiveUpdatedGameEvent> MissionObjectiveUpdated;
    event1<EntityConditionGameEvent> EntityCondition;
#endif

    GameConnectionManager* m_remoteServerManager;   // 0x410
    ClientGameAdapter* m_gameAdapter;
    LoginManager* m_loginManager;
    AuthTicket m_authTicket;
#if GAME_VERSION >= 52
    uint32_t m_loginFailureCode;
    String m_loginErrorMessage;
#endif
    uint32_t m_disconnectReason;
    bool m_wasShutdown;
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
    InteractionDialog* m_interactionDialog;
    CParty* m_localPlayerParty;
    bool m_cachedGlobalInGameAssets;
#if GAME_VERSION >= 53
    DbGuid m_localPlayerDbGuid;
#endif
    GameId m_currentServerGameId;
    BugSubmissionResult m_bugSubmissionResult;
    bool m_bugSubmissionResultPending;
    bool m_playerRequestedQuit;
    bool m_loginFlag;           // Set to false in ClientGame::BeginLogin()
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
    int64_t m_playerInputTime;  // Set in ClientGame::OnAnyPlayerInput(), used in ClientGame::IsPlayerIdle() to disconnect idle players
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
    Map<LeaderboardMapKey, LeaderboardReport> m_cachedLeaderboardReports;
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
    GameEventScheduler::EventGroup m_eventGroup;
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
