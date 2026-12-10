#pragma once

#include "Gazillion/Core/CommandLineArgs.h"
#include "Gazillion/Core/Configuration.h"

namespace Gazillion
{

struct ClientAppSettingsPostCoreInit : ConfigurationBase
{
    ConfigurationString SiteConfigLocation;         // 1
    ConfigurationString PlatformAuthToken;          // 2
    ConfigurationString ServerOverride;             // 3
    ConfigurationString DefaultRegionOverride;      // 4
    ConfigurationString DefaultCellOverride;        // 5
    ConfigurationString EnvOverride;                // 6
    bool AllowDebugDialogs;                         // 7
    ConfigurationString EmailAddress;               // 8
    ConfigurationString Password;                   // 9
    ConfigurationString DbServerName;               // 10
    ConfigurationString CollectionName;             // 11
    bool RequestPlayerWipe;                         // 12
    bool PowersArtMode;                             // 13
    bool RegionsArtMode;                            // 14
    bool SkipMotionComics;                          // 15
    bool KioskMode;                                 // 16
    ConfigurationString PlayerImportFile;           // 17
    bool DisplayNameToggle;                         // 18
    bool FloatingNumbersToggle;                     // 19
    bool XPNumbersToggle;                           // 20
    bool CombatLogToggle;                           // 21
    bool LogInAsAnotherPlayer;                      // 22
    ConfigurationString LogInAsPlayer;              // 23
    bool NoPersistenceThisSession;                  // 24
    int ClientDownloader;                           // 25
    ConfigurationString MachineId;                  // 26
    bool NoCatalog;                                 // 27
    ConfigurationString StartingRegionOverride;     // 28
    ConfigurationString StartingCellOverride;       // 29
    bool UINotificationsDisabled;                   // 30
    ConfigurationString TwoFactorAuthCode;          // 31
    ConfigurationString TwoFactorAuthName;          // 32
    ConfigurationString TwoFactorTrustMachine;      // 33
    bool AchievementPopupsEnabled;                  // 34
    bool NoAccount;                                 // 35
    bool NoLogout;                                  // 36
    bool NoNews;                                    // 37
    bool NoOptions;                                 // 38
    bool NoStore;                                   // 39
    bool Streaming;                                 // 40
    ConfigurationString SiteConfigLocationBackup;   // 41
    bool KoreanFlaggedAccount;                      // 42
#if GAME_VERSION >= 52
    bool BypassConsoleAuth;                         // 43
#else
    bool BypassPSN;                                 // 43
#endif
    int PresenceUpdateFrequencyMS;                  // 44
#if GAME_VERSION >= 52
    bool TargetingPS4Data;                          // 45
    bool TargetingXboxOneData;                      // 46
    bool NoRosterCatalog;                           // 47
#endif
#if GAME_VERSION >= 53
    ConfigurationString TitleIdOverride;            // 48
#endif

    ConfigurationString field5E8;
    bool flag630;
    CommandLineArgs m_commandLine;
};

#if GAME_VERSION == 48
static_assert(sizeof(ClientAppSettingsPostCoreInit) == 10824);
#elif GAME_VERSION == 52
static_assert(sizeof(ClientAppSettingsPostCoreInit) == 10832);
#elif GAME_VERSION == 53
static_assert(sizeof(ClientAppSettingsPostCoreInit) == 10904);
#endif

}  // Gazillion
