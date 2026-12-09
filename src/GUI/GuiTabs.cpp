#include "GUI/GuiTabs.h"

#include <imgui.h>

#include "Gazillion/ClientGame/ClientApp.h"
#include "Gazillion/ClientGame/ClientGame.h"
#include "Gazillion/ClientGame/System/ClientAppSettingsPostCoreInit.h"
#include "Gazillion/ClientGame/System/SiteConfig.h"
#include "Gazillion/Core/CoreGazillion.h"
#include "Gazillion/Core/IO/Pakfile.h"
#include "Gazillion/Core/Tracing/Tracing.h"
#include "Gazillion/Game/GameDatabase/GameDatabasePaths.h"
#include "GUI/GuiImpl.h"

#define CONFIG_ROWS_BEGIN(configName) auto* config = configName;

#define CONFIG_ROW_STR(name) ImGui::TableNextRow(); \
                             ImGui::TableNextColumn(); \
                             ImGui::TextUnformatted(#name); \
                             ImGui::TableNextColumn(); \
                             ImGui::TextUnformatted(config->name.Raw());

#define CONFIG_ROW_INT(name) ImGui::TableNextRow(); \
                             ImGui::TableNextColumn(); \
                             ImGui::TextUnformatted(#name); \
                             ImGui::TableNextColumn(); \
                             ImGui::Text("%d", config->name);

namespace Jarvis::GuiTabs
{

namespace
{

GuiTabSettings s_settings;

// --- Dashboard ---

void DashboardTab()
{
    if (ImGui::CollapsingHeader("General", ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Text("Game Version: %s", s_settings.gameVersion);
        ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);

        Gazillion::ClientApp* clientApp = Gazillion::ClientApp::Singleton();
        if (clientApp)
            ImGui::Text("ClientApp.m_nextGameId: %d", clientApp->m_nextGameId);
    }
}

// --- Logging ---

constexpr char* s_loggingLevels[] =
{
    "NONE",
    "CRITICAL",
    "ERROR",
    "WARNING",
    "INFORMATION",
    "VERBOSE",
    "EXTRA_VERBOSE",
    "DEBUG",
};

constexpr size_t s_numLoggingLevels = sizeof(s_loggingLevels) / sizeof(s_loggingLevels[0]);

constexpr char* s_loggingChannels[] =
{
    "ERROR",
    "CORE",
    "CORE_NET",
    "CORE_JOBS_TP",
    "GAME",
    "PEER_CONNECTOR",
    "DATASTORE",
    "PROFILE",
    "GAME_NETWORK",
    "PAKFILE_SYSTEM",
    "LOOT_MANAGER",
    "GROUPING_SYSTEM",
    "PROTOBUF_DUMPER",
    "GAME_DATABASE",
    "TRANSITION",
    "AI",
    "INVENTORY",
    "MEMORY",
    "MISSIONS",
    "PATCHER",
    "GENERATION",
    "RESPAWN",
    "SAVELOAD",
    "FRONTEND",
    "COMMUNITY",
    "ACHIEVEMENTS",
    "METRICS_HTTP_UPLOAD",
    "CURRENCY_CONVERSION",
    "MOBILE",
    "UI",
    "LEADERBOARD",
};

constexpr size_t s_numLoggingChannels = sizeof(s_loggingChannels) / sizeof(s_loggingChannels[0]);

void LoggingTab()
{
    int* tracingLevel = Gazillion::Tracing::currentLevel;
    int* tracingFlags = Gazillion::Tracing::currentFlags;

    if (!tracingLevel || !tracingFlags)
    {
        ImGui::TextUnformatted("Logging settings are not supported for this version of the game.");
        return;
    }

    if (ImGui::CollapsingHeader("Level", ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Combo("", tracingLevel, s_loggingLevels, s_numLoggingLevels);
    }

    if (ImGui::CollapsingHeader("Channels", ImGuiTreeNodeFlags_DefaultOpen))
    {
        for (size_t i = 0; i < s_numLoggingChannels; ++i)
            ImGui::CheckboxFlags(s_loggingChannels[i], tracingFlags, 1 << i);
    }
}

// --- ClientConfig ---
void ClientConfigTab()
{
    Gazillion::ClientApp* clientApp = Gazillion::ClientApp::Singleton();
    if (!clientApp)
    {
        ImGui::TextUnformatted("ClientConfig settings are not supported for this version of the game.");
        return;
    }

    Gazillion::ClientAppSettingsPostCoreInit* clientConfig = clientApp->m_clientAppSettingsPostCoreInit;
    if (!clientConfig)
    {
        ImGui::TextUnformatted("ClientConfig is not available.");
        return;
    }

    if (ImGui::CollapsingHeader("Fields", ImGuiTreeNodeFlags_DefaultOpen) &&
        ImGui::BeginTable("ClientConfigFields", 2))
    {
        ImGui::TableSetupColumn("name", ImGuiTableColumnFlags_WidthFixed, 240.0f);
        ImGui::TableSetupColumn("value");
        ImGui::TableHeadersRow();

        CONFIG_ROWS_BEGIN(clientConfig)

        CONFIG_ROW_STR(SiteConfigLocation)
        CONFIG_ROW_STR(PlatformAuthToken)
        CONFIG_ROW_STR(ServerOverride)
        CONFIG_ROW_STR(DefaultRegionOverride)
        CONFIG_ROW_STR(DefaultCellOverride)
        CONFIG_ROW_STR(EnvOverride)
        CONFIG_ROW_INT(AllowDebugDialogs)
        CONFIG_ROW_STR(EmailAddress)
        //CONFIG_ROW_STR(Password)
        CONFIG_ROW_STR(DbServerName)
        CONFIG_ROW_STR(CollectionName)
        CONFIG_ROW_INT(RequestPlayerWipe)
        CONFIG_ROW_INT(PowersArtMode)
        CONFIG_ROW_INT(RegionsArtMode)
        CONFIG_ROW_INT(SkipMotionComics)
        CONFIG_ROW_INT(KioskMode)
        CONFIG_ROW_STR(PlayerImportFile)
        CONFIG_ROW_INT(DisplayNameToggle)
        CONFIG_ROW_INT(FloatingNumbersToggle)
        CONFIG_ROW_INT(XPNumbersToggle)
        CONFIG_ROW_INT(CombatLogToggle)
        CONFIG_ROW_INT(LogInAsAnotherPlayer)
        CONFIG_ROW_STR(LogInAsPlayer)
        CONFIG_ROW_INT(NoPersistenceThisSession)
        CONFIG_ROW_INT(ClientDownloader)
        CONFIG_ROW_STR(MachineId)
        CONFIG_ROW_INT(NoCatalog)
        CONFIG_ROW_STR(StartingRegionOverride)
        CONFIG_ROW_STR(StartingCellOverride)
        CONFIG_ROW_INT(UINotificationsDisabled)
        CONFIG_ROW_STR(TwoFactorAuthCode)
        CONFIG_ROW_STR(TwoFactorAuthName)
        CONFIG_ROW_STR(TwoFactorTrustMachine)
        CONFIG_ROW_INT(AchievementPopupsEnabled)
        CONFIG_ROW_INT(NoAccount)
        CONFIG_ROW_INT(NoLogout)
        CONFIG_ROW_INT(NoNews)
        CONFIG_ROW_INT(NoOptions)
        CONFIG_ROW_INT(NoStore)
        CONFIG_ROW_INT(Streaming)
        CONFIG_ROW_STR(SiteConfigLocationBackup)
        CONFIG_ROW_INT(KoreanFlaggedAccount)
#if GAME_VERSION >= 52
        CONFIG_ROW_INT(BypassConsoleAuth)
#else
        CONFIG_ROW_INT(BypassPSN)
#endif
        CONFIG_ROW_INT(PresenceUpdateFrequencyMS)
#if GAME_VERSION >= 52
        CONFIG_ROW_INT(TargetingPS4Data)
        CONFIG_ROW_INT(TargetingXboxOneData)
        CONFIG_ROW_INT(NoRosterCatalog)
#endif
#if GAME_VERSION >= 53
        CONFIG_ROW_STR(TitleIdOverride)
#endif

        ImGui::EndTable();
    }
}

// --- SiteConfig ---

void SiteConfigTab()
{
    Gazillion::ClientApp* clientApp = Gazillion::ClientApp::Singleton();
    if (!clientApp)
    {
        ImGui::TextUnformatted("SiteConfig settings are not supported for this version of the game.");
        return;
    }

    Gazillion::SiteConfig* siteConfig = clientApp->m_siteConfig;
    if (!siteConfig)
    {
        ImGui::TextUnformatted("SiteConfig is not available.");
        return;
    }

    if (ImGui::CollapsingHeader("Status", ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Text("m_siteConfigHost: %s", siteConfig->m_siteConfigHost->ToAnsi());
        ImGui::Text("m_siteConfigUrl: %s", siteConfig->m_siteConfigUrl->ToAnsi());
        ImGui::Text("m_siteConfigHostBackup: %s", siteConfig->m_siteConfigHostBackup->ToAnsi());
        ImGui::Text("m_siteConfigUrlBackup: %s", siteConfig->m_siteConfigUrlBackup->ToAnsi());
        ImGui::Text("m_error: errorCode=%d, httpError=%d, httpStatus=%d",
            siteConfig->m_error.errorCode,
            siteConfig->m_error.httpError,
            siteConfig->m_error.httpStatus);
    }

    if (ImGui::CollapsingHeader("Fields", ImGuiTreeNodeFlags_DefaultOpen) &&
        ImGui::BeginTable("SiteConfigFields", 2))
    {
        ImGui::TableSetupColumn("name", ImGuiTableColumnFlags_WidthFixed, 240.0f);
        ImGui::TableSetupColumn("value");
        ImGui::TableHeadersRow();

        CONFIG_ROWS_BEGIN(siteConfig)

        CONFIG_ROW_STR(AuthServerAddress)
        CONFIG_ROW_STR(AuthServerUrl)
        CONFIG_ROW_STR(AuthServerTicketUrl)
        CONFIG_ROW_STR(AuthServerPort)
        CONFIG_ROW_STR(CrashReportHost)
        CONFIG_ROW_STR(CrashReportUrl)
        CONFIG_ROW_INT(CrashReportPort)
        CONFIG_ROW_STR(VerifyFailureHost)
        CONFIG_ROW_STR(VerifyFailureUrl)
        CONFIG_ROW_INT(VerifyFailurePort)
        CONFIG_ROW_STR(ReportSuggestionHost)
        CONFIG_ROW_STR(ReportSuggestionUrl)
        CONFIG_ROW_INT(ReportSuggestionPort)
        CONFIG_ROW_STR(OnCloseUrl)
        CONFIG_ROW_STR(OnCloseUrlSteam)
        CONFIG_ROW_STR(AccountWebsiteUrl)
        CONFIG_ROW_STR(AccountRegistrationUrl)
        CONFIG_ROW_STR(SteamAccountRegistrationUrl)
#if GAME_VERSION <= 33
        CONFIG_ROW_STR(BitRaiderAccountRegistrationUrl)
#endif
        CONFIG_ROW_STR(SteamMicroTransactionCompleteHost)
        CONFIG_ROW_INT(SteamMicroTransactionCompletePort)
        CONFIG_ROW_STR(SteamMicroTransactionCompleteUrl)
        CONFIG_ROW_INT(SteamMicroTransactionCompleteUseSsl)
        CONFIG_ROW_STR(DriverUpdateURL)
        CONFIG_ROW_INT(AllowNonSteamStoreInSteamBuild)
        CONFIG_ROW_STR(InGameHelpURL)
        CONFIG_ROW_STR(LowMemoryURL)
        CONFIG_ROW_STR(ForgotPasswordURL)
        CONFIG_ROW_STR(VerifyEmailURL)
        CONFIG_ROW_STR(ChangePasswordURL)
        CONFIG_ROW_INT(EnableLiveTips)
        CONFIG_ROW_INT(EnableLiveTipsDownloader)
        CONFIG_ROW_STR(LoadScreenTipsURL)
        CONFIG_ROW_INT(LiveTipsQueryInterval)
        CONFIG_ROW_STR(ConfirmEmailFAQ)
        CONFIG_ROW_STR(YouTubeVideoPlayer)
        CONFIG_ROW_STR(YouTubeVideoPlayerPlaylist)
        CONFIG_ROW_STR(BinkMovieUrl)
        CONFIG_ROW_STR(EnabledLocales)
        CONFIG_ROW_STR(LoginDownloadURL)
        CONFIG_ROW_STR(LoginStreamURL)
#if GAME_VERSION >= 52
        CONFIG_ROW_STR(CatalogDownloadHost)
#endif
#if GAME_VERSION >= 53
        CONFIG_ROW_STR(ServerStatusUrlPC)
        CONFIG_ROW_STR(ServerStatusUrlPS4)
        CONFIG_ROW_STR(ServerStatusUrlXBoxOne)
        CONFIG_ROW_STR(ServerStatusMessageUrl)
#endif

        ImGui::EndTable();
    }
}

// --- Core ---
void CoreTab()
{
    Gazillion::Core* core = Gazillion::Core::Singleton();
    if (!core)
    {
        ImGui::TextUnformatted("Core settings are not supported for this version of the game.");
        return;
    }

    Gazillion::PakFileSystem* pakFileSystem = core->m_pakFileSystem;
    if (pakFileSystem && ImGui::CollapsingHeader("PakFileSystem", ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Text("m_maxLoad: %d", pakFileSystem->m_maxLoad);
        ImGui::Text("flag61: %d", pakFileSystem->flag61);

        size_t i = 0;
        for (auto* it = pakFileSystem->m_onDiskDb.first; it != pakFileSystem->m_onDiskDb.last; ++it)
        {
            Gazillion::PakFile* pakFile = *it;

            ImGui::Text("m_onDiskDb[%d]:", i++);
            ImGui::Text("  m_pakFileName = %s", pakFile->m_pakFileName.ToAnsi());
            ImGui::Text("  m_isCalligraphy = %d", pakFile->m_isCalligraphy);
            ImGui::Text("  m_isDirty = %d", pakFile->m_isDirty);
        }
    }
}

// --- GameDatabase ---

void GameDatabaseTab()
{
    Gazillion::GameDatabasePaths* gameDatabasePaths = Gazillion::GameDatabasePaths::Singleton();
    if (gameDatabasePaths && ImGui::CollapsingHeader("GameDatabasePaths", ImGuiTreeNodeFlags_DefaultOpen))
    {
        ImGui::Text("m_dataRootFullPath: %s", gameDatabasePaths->m_dataRootFullPath.ToAnsi());
        ImGui::Text("m_gameDataRootFullPath: %s", gameDatabasePaths->m_gameDataRootFullPath.ToAnsi());
        ImGui::Text("m_configRootFullPath: %s", gameDatabasePaths->m_configRootFullPath.ToAnsi());
        ImGui::Text("m_rootTranslationRefPath: %s", gameDatabasePaths->m_rootTranslationRefPath.ToAnsi());
        ImGui::Text("m_calligraphyPakPath: %s", gameDatabasePaths->m_calligraphyPakPath.ToAnsi());

        ImGui::Text("m_fullPaths:");
        size_t i = 0;
        for (Gazillion::String* str = gameDatabasePaths->m_fullPaths.first; str != gameDatabasePaths->m_fullPaths.last; str++)
            ImGui::Text("  [%d] %s", i++, str->ToAnsi());

        ImGui::Text("m_relativePaths:");
        i = 0;
        for (Gazillion::String* str = gameDatabasePaths->m_relativePaths.first; str != gameDatabasePaths->m_relativePaths.last; str++)
            ImGui::Text("  [%d] %s", i++, str->ToAnsi());
    }
}

// --- Game ---

void GameTab()
{
    Gazillion::ClientGame* game = nullptr;

    Gazillion::ClientApp* clientApp = Gazillion::ClientApp::Singleton();
    if (clientApp)
    {
        auto* games = clientApp->m_games;
        if (games)
        {
            auto* entry = games->first;
            if (entry)
                game = (*entry)->m_game;
        }
    }

    if (!game)
    {
        ImGui::TextUnformatted("Game is not available.");
        return;
    }

    ImGui::Text("m_status: %08X", game->m_status);
    ImGui::Text("m_flags: %08X", game->m_flags);
    ImGui::Text("m_fixedTimeBetweenUpdates: %llu", game->m_fixedTimeBetweenUpdates.m_microseconds);
    ImGui::Text("m_fixedQuantumGameTime: %llu", game->m_fixedQuantumGameTime.m_microseconds);
    ImGui::Text("m_startTime: %llu", game->m_startTime.m_microseconds);
    ImGui::Text("m_currentGameTime: %llu", game->m_currentGameTime.m_microseconds);
    ImGui::Text("m_currentFrame: %u", game->m_currentFrame);
    ImGui::Text("m_debugging: %d", game->m_debugging);
    ImGui::Text("m_state: %d", game->m_state);
    ImGui::Text("m_currentRepId: %llu", game->m_currentRepId);

    if (game->m_debugString)
        ImGui::Text("m_debugString: %s", game->m_debugString);

    ImGui::Text("m_characterSelectV2Enabled: %d", game->m_characterSelectV2Enabled);
    ImGui::Text("m_communityNewsV2Enabled: %d", game->m_communityNewsV2Enabled);
    ImGui::Text("m_newPlayerExperienceEnabled: %d", game->m_newPlayerExperienceEnabled);
    ImGui::Text("m_serverTimeOffsetUTC: %d", game->m_serverTimeOffsetUTC);
    ImGui::Text("m_useServerTimeOffset: %d", game->m_useServerTimeOffset);
#if GAME_VERSION >= 52
    ImGui::Text("m_isDifficultySliderEnabled: %d", game->m_isDifficultySliderEnabled);
#endif
    ImGui::Text("m_missionTrackerV2Enabled: %d", game->m_missionTrackerV2Enabled);
    ImGui::Text("m_giftingEnabled: %d", game->m_giftingEnabled);
    ImGui::Text("m_giftingAccountAgeInDaysRequired: %d", game->m_giftingAccountAgeInDaysRequired);
    ImGui::Text("m_giftingAvatarLevelRequired: %d", game->m_giftingAvatarLevelRequired);
    ImGui::Text("m_giftingLoginCountRequired: %d", game->m_giftingLoginCountRequired);
#if GAME_VERSION >= 52
    ImGui::Text("m_infinitySystemEnabled: %d", game->m_infinitySystemEnabled);
#endif
    ImGui::Text("m_chatBanVoteAccountAgeInDaysRequired: %d", game->m_chatBanVoteAccountAgeInDaysRequired);
    ImGui::Text("m_chatBanVoteAvatarLevelRequired: %d", game->m_chatBanVoteAvatarLevelRequired);
    ImGui::Text("m_chatBanVoteLoginCountRequired: %d", game->m_chatBanVoteLoginCountRequired);
}

// --- About ---

void AboutTab()
{
    ImGui::TextUnformatted("Jarvis - Version 0.1.0 (Pre-Release)");
    ImGui::TextUnformatted("Copyright (c) 2026 Crypto137");
    ImGui::TextUnformatted("This software is licensed under the MIT License.");
    ImGui::TextUnformatted("See the included LICENSE file for more information.");
    ImGui::TextLinkOpenURL("https://github.com/Crypto137/Jarvis", "https://github.com/Crypto137/Jarvis");
}

}  // namespace

void Initialize(const GuiTabSettings& settings)
{
    s_settings = settings;

    GuiImpl& gui = GuiImpl::Instance();
    gui.ClearTabs();
    gui.RegisterTab({ "Dashboard",    &DashboardTab });
    gui.RegisterTab({ "Logging",      &LoggingTab });
    gui.RegisterTab({ "ClientConfig", &ClientConfigTab });
    gui.RegisterTab({ "SiteConfig",   &SiteConfigTab });
    gui.RegisterTab({ "Core",         &CoreTab });
    gui.RegisterTab({ "GameDatabase", &GameDatabaseTab });
    gui.RegisterTab({ "Game",         &GameTab });
    gui.RegisterTab({ "About",        &AboutTab });
}

}  // namespace Jarvis::GuiTabs
