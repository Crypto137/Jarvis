#pragma once

#include "Gazillion/Core/CriticalSection.h"
#include "Gazillion/Core/CommandLineArgs.h"
#include "Gazillion/Core/Configuration.h"

namespace Gazillion
{

struct Allocator;

struct SiteConfig : ConfigurationBase
{
    // Names from Gazillion::ClientApp::showSiteConfigConfirmationDialog().
    enum SiteConfigErrorCode : int
    {
        SCEC_Ok,
        SCEC_GeneralFailure,
        SCEC_FailAllocateHttpRequest,
        SCEC_HttpRequestReturnFalse,
        SCEC_HttpError,
        SCEC_HttpStatus,
        SCEC_HttpNullResponse,
    };

    struct SiteConfigError
    {
        SiteConfigErrorCode errorCode;
        int httpError;
        int httpStatus;
    };

    using GetSiteConfigFromWebFn = SiteConfigErrorCode (__fastcall *)(SiteConfig* siteConfig);

    ConfigurationString AuthServerAddress;                  // 1
    ConfigurationString AuthServerUrl;                      // 2
    ConfigurationString AuthServerTicketUrl;                // 3
    ConfigurationString AuthServerPort;                     // 4
    ConfigurationString CrashReportHost;                    // 5
    ConfigurationString CrashReportUrl;                     // 6
    int CrashReportPort;                                    // 7
    ConfigurationString VerifyFailureHost;                  // 8
    ConfigurationString VerifyFailureUrl;                   // 9
    int VerifyFailurePort;                                  // 10
    ConfigurationString ReportSuggestionHost;               // 11
    ConfigurationString ReportSuggestionUrl;                // 12
    int ReportSuggestionPort;                               // 13
    ConfigurationString OnCloseUrl;                         // 14
    ConfigurationString OnCloseUrlSteam;                    // 15
    ConfigurationString AccountWebsiteUrl;                  // 16
    ConfigurationString AccountRegistrationUrl;             // 17
    ConfigurationString SteamAccountRegistrationUrl;        // 18
#if GAME_VERSION <= 33
    ConfigurationString BitRaiderAccountRegistrationUrl;    // 19
#endif
    ConfigurationString SteamMicroTransactionCompleteHost;  // 20
    int SteamMicroTransactionCompletePort;                  // 21
    ConfigurationString SteamMicroTransactionCompleteUrl;   // 22
    bool SteamMicroTransactionCompleteUseSsl;               // 23
    ConfigurationString DriverUpdateURL;                    // 24
    bool AllowNonSteamStoreInSteamBuild;                    // 25
    ConfigurationString InGameHelpURL;                      // 26
    ConfigurationString LowMemoryURL;                       // 27
    ConfigurationString ForgotPasswordURL;                  // 28
    ConfigurationString VerifyEmailURL;                     // 29
    ConfigurationString ChangePasswordURL;                  // 30
    bool EnableLiveTips;                                    // 31
    bool EnableLiveTipsDownloader;                          // 32
    ConfigurationString LoadScreenTipsURL;                  // 33
    int LiveTipsQueryInterval;                              // 34
    ConfigurationString ConfirmEmailFAQ;                    // 35
    ConfigurationString YouTubeVideoPlayer;                 // 36
    ConfigurationString YouTubeVideoPlayerPlaylist;         // 37
    ConfigurationString BinkMovieUrl;                       // 38
    ConfigurationString EnabledLocales;                     // 39
    ConfigurationString LoginDownloadURL;                   // 40
    ConfigurationString LoginStreamURL;                     // 41
#if GAME_VERSION >= 52
    ConfigurationString CatalogDownloadHost;                // 42
#endif
#if GAME_VERSION >= 53
    ConfigurationString ServerStatusUrlPC;                  // 43
    ConfigurationString ServerStatusUrlPS4;                 // 44
    ConfigurationString ServerStatusUrlXBoxOne;             // 45
    ConfigurationString ServerStatusMessageUrl;             // 46
#endif

    CriticalSection m_criticalSection;
    void* m_semaphore;
#if GAME_VERSION >= 53
    bool m_hasSiteConfigUrlOverride;
#endif
    String* m_siteConfigHost;
    String* m_siteConfigUrl;
    String* m_siteConfigHostBackup;
    String* m_siteConfigUrlBackup;
    CommandLineArgs m_args;
    Allocator* m_allocator;
    SiteConfigError m_error;
};

#if GAME_VERSION == 48
static_assert(sizeof(SiteConfig) == 11712);
#elif GAME_VERSION == 52
static_assert(sizeof(SiteConfig) == 11784);
#elif GAME_VERSION == 53
static_assert(sizeof(SiteConfig) == 12080);
#endif

}  // namespace Gazillion
