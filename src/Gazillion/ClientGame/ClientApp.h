#pragma once

#include <cstdint>

#include "Gazillion/Core/CommandLineArgs.h"
#include "Gazillion/Core/Collections/Vector.h"
#include "Gazillion/Core/Debug/Debug.h"
#include "Gazillion/Core/String/String.h"
#include "Gazillion/Game/Type/GameType.h"

namespace Gazillion
{

struct Allocator;
struct SiteConfig;
struct ClientGame;
struct ClientAppSettingsPostCoreInit;
struct ClientApp;
struct LiveTuningData;

inline ClientApp** s_clientApp = nullptr;

struct ClientAppInitSettings
{
    static constexpr size_t MaxFilePathLength = 260 + 1;    // Windows MAX_PATH + null terminator?

    char pakFileName[MaxFilePathLength];
    bool isEditor;
    bool flag106;
    bool initGameDatabase;
    CommandLineArgs args;
    char logFileName[MaxFilePathLength];
    char hardwareSurveyFileName[MaxFilePathLength];
    int locale;
    int dword2728;
    bool flag272C;
    char logDirectory[MaxFilePathLength];
#if GAME_VERSION >= 52
    bool isConsoleUI;
    bool isConsole;
#endif
};

static_assert(sizeof(ClientAppInitSettings) == 10296);

struct ClientApp
{
    struct GameEntry
    {
        ClientGame* m_game;
        Allocator* m_allocator;
    };

    enum VTableSlot
    {
        eVTS_Destructor,
        eVTS_Initialize,
        eVTS_Shutdown,
        eVTS_Tick,
#if GAME_VERSION <= 48
        // removed at some point after 1.48
        eVTS_GetRecommendedLocaleDirectory,
        eVTS_GetRecommendedWebsiteLocale,
        eVTS_GetRecommendedWebsiteLocale2,
#endif
        eVTS_IsUsingOpenGL,
        eVTS_GetGLStringVendor,
        eVTS_GetGLStringRenderer,
        eVTS_GetGLStringVersion,
        eVTS_GetGLStringShadingLangVer,
        eVTS_GetGLSupportsAMDPinnedMemory,
        eVTS_allocateClientGame,
        eVTS_allocateLogger,
        eVTS_allocateGameAdapter,
        eVTS_deallocateGameAdapter,
        eVTS_allocateAtlas,
        eVTS_deallocateAtlas,
        eVTS_allocateDownloadManager,
        eVTS_deallocateDownloadManager,
        eVTS_allocateOnlineSubsystemAdapter,
        eVTS_suppressAll,
    };

    using InitializeFn = bool (__fastcall *)(ClientApp* clientApp, const ClientAppInitSettings* settings);
    using ShutdownFn = void (__fastcall *)(ClientApp* clientApp);
    using TickFn = void (__fastcall *)(ClientApp* clientApp, float delta);
    using GetVersionStringFn = Gazillion::String* (__fastcall *)(ClientApp* clientApp, Gazillion::String* result);

    static ClientApp* Singleton()
    {
        if (!s_clientApp)
            return nullptr;

        return *s_clientApp;
    }

    void** __vftable;
    bool m_isBotClient;
    Allocator* m_appAllocator;
    Allocator* m_databaseAllocator;
    void* m_logger;
    void* m_atlas;
    void* m_downloadManager;
#if GAME_VERSION >= 52
    void* m_systemAdapter;
#endif
    void* m_gameDatabase;
    ClientAppSettingsPostCoreInit* m_clientAppSettingsPostCoreInit;
    SiteConfig* m_siteConfig;
    int32_t m_siteConfigStatus;
    bool m_attemptLoginOnSiteConfigLoad;
    int32_t m_tlsIndex;
    Vector<GameEntry*>* m_games;
    GameId m_nextGameId;
    bool m_autologin;
    PrototypeDataRef m_missionLogSelectedMission;   // UMarvelGFxGameUI::GetMissionLogSelectedMission()
    bool m_playerInputDisabled;
    ConfigurableDebugPolicy m_debugPolicy;
    void* m_hardwareInfo;
    bool m_collectHardwareInfo;
#if GAME_VERSION <= 48
    void* m_catalogManager;     // removed at some point after 1.48
#endif
    uint64_t m_tickCount;
    void* m_onlineSubsystemAdapter; 
#if GAME_VERSION >= 52
    LiveTuningData* m_liveTuningData;
    bool m_isConsoleUI;
    bool m_isConsole;
    uint64_t fieldD0;
    uint64_t fieldD8;
#endif
};

#if GAME_VERSION == 48
static_assert(sizeof(ClientApp) == 192);
#elif GAME_VERSION >= 52
static_assert(sizeof(ClientApp) == 224);
#endif

}  // namespace Gazillion
