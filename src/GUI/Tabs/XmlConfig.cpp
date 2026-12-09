#include "GUI/Tabs/XmlConfig.h"

#include <imgui.h>

#include "Gazillion/ClientGame/ClientApp.h"
#include "Gazillion/ClientGame/System/ClientAppSettingsPostCoreInit.h"
#include "Gazillion/ClientGame/System/SiteConfig.h"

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

namespace Jarvis::GuiTabs::XmlConfig
{

namespace
{

void DrawClientConfig(Gazillion::ClientAppSettingsPostCoreInit* clientConfig)
{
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

void DrawSiteConfig(Gazillion::SiteConfig* siteConfig)
{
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

}  // namespace

void Draw()
{
    Gazillion::ClientApp* clientApp = Gazillion::ClientApp::Singleton();
    if (!clientApp)
    {
        ImGui::TextUnformatted("ClientApp is not available.");
        return;
    }

    if (ImGui::BeginTabBar("XmlConfigTabs"))
    {
        if (ImGui::BeginTabItem("ClientConfig"))
        {
            DrawClientConfig(clientApp->m_clientAppSettingsPostCoreInit);
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("SiteConfig"))
        {
            DrawSiteConfig(clientApp->m_siteConfig);
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }
}

}
