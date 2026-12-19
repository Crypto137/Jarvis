#include "Hooks/VersionInfo.h"

namespace Jarvis
{

namespace
{

// Addresses include the image base offset to match IDA/ghidra.
#define IMAGE_BASE 0x140000000
#define RVA(va) (va - IMAGE_BASE)

// We handle major versions with conditional compilation because of data structure differences.
// We can potentially support multiple builds of the same major version in a single build preset.

constexpr VersionInfo s_knownVersions[] =
{
    // name          timestamp   sizeOfImage
#if GAME_VERSION == 48
    { "1.48.0.1712", 0x5857C97E, 0x02F2A000, {
        RVA(0x142AEF310),  // GDynamicRHI
        RVA(0x14210DDE8),  // FD3D9DynamicRHI_vtable
        RVA(0x140597020),  // Tracing_OutputToLog
        RVA(0x142B7D074),  // Tracing_currentLevel
        RVA(0x142B7D078),  // Tracing_currentFlags
        RVA(0x140589270),  // String_assign
        RVA(0x140587200),  // Vector_PushBack8
        RVA(0x142B31930),  // s_clientApp
        RVA(0x142206DD8),  // UnrealClientApp_vtable
        RVA(0x14185F2D0),  // GetSiteConfigFromWeb
        RVA(0x1416DEC30),  // ClientApp_GetVersionString
        RVA(0x142B7ED18),  // Core_s_singleton
        RVA(0x140583860),  // PakFileSystem_Configure
        RVA(0x140583CE0),  // PakFileSystem_GetModTime
        RVA(0x140583DB0),  // PakFileSystem_LoadFromPak
        RVA(0x142B16888),  // GameDatabasePaths_s_singleton
        RVA(0x1407B23B0),  // appOnFailSHAVerification
        RVA(0x1412567C0),  // FGFxFileOpener_OpenFile
        RVA(0x1413E49E0),  // UMarvelGFxFrontEnd_VideoSettings_GetOptionValues_Resolution
        RVA(0x14147B520),  // UMarvelGFxGameUI_UpdateActorComponentScreenLocation
        RVA(0x14149DC00),  // AMarvelHUD_ProjectFromGameToScreen
        RVA(0x1414A6470),  // AMarvelHUD_UpdateScreenEdgeEntityPointers
        RVA(0x1413A4820),  // UMarvelGFxFloatingNumberComp_OnUpdateScreenPosition
        RVA(0x140CACD70),  // UGameViewportClient_GetMousePosition
        RVA(0x140CAD4C0),  // UGameViewportClient_GetViewportSize
        RVA(0x14005D290),  // Scaleform_GFx_MovieImpl_SetViewport
        RVA(0x1400315A0),  // Scaleform_GFx_Loader_Destructor
        RVA(0x141CDA090),  // CryptImportKey
        RVA(0x141CDA820),  // SetUnhandledExceptionFilter
    } },
#elif GAME_VERSION == 52
    { "1.52.0.1700", 0x59A9180B, 0x0308E000, {
        RVA(0x142C25C78),  // GDynamicRHI
        RVA(0x1421F0818),  // FD3D9DynamicRHI_vtable
        RVA(0x1405A3590),  // Tracing_OutputToLog
        RVA(0x142CB5234),  // Tracing_currentLevel
        RVA(0x142CB5238),  // Tracing_currentFlags
        RVA(0x140595960),  // String_assign
        RVA(0x140593830),  // Vector_PushBack8
        RVA(0x142C69880),  // s_clientApp
        RVA(0x1422DB778),  // UnrealClientApp_vtable
        RVA(0x1418EDEE0),  // GetSiteConfigFromWeb
        RVA(0x141754E00),  // ClientApp_GetVersionString
        RVA(0x142CB6ED8),  // Core_s_singleton
        RVA(0x14058FEB0),  // PakFileSystem_Configure
        RVA(0x140590330),  // PakFileSystem_GetModTime
        RVA(0x140590400),  // PakFileSystem_LoadFromPak
        RVA(0x142C4D4A0),  // GameDatabasePaths_s_singleton
        RVA(0x1407D32D0),  // appOnFailSHAVerification
        RVA(0x141278CF0),  // FGFxFileOpener_OpenFile
        RVA(0x141421B30),  // UMarvelGFxFrontEnd_VideoSettings_GetOptionValues_Resolution
        RVA(0x1414C70D0),  // UMarvelGFxGameUI_UpdateActorComponentScreenLocation
        RVA(0x1414F4D70),  // AMarvelHUD_ProjectFromGameToScreen
        RVA(0x1414FE280),  // AMarvelHUD_UpdateScreenEdgeEntityPointers
        RVA(0x1413C11E0),  // UMarvelGFxFloatingNumberComp_OnUpdateScreenPosition
        RVA(0x140CCDDE0),  // UGameViewportClient_GetMousePosition
        RVA(0x140CCE530),  // UGameViewportClient_GetViewportSize
        RVA(0x14005D380),  // Scaleform_GFx_MovieImpl_SetViewport
        0,                 // Scaleform_GFx_Loader_Destructor
        RVA(0x141DBB090),  // CryptImportKey
        0,                 // SetUnhandledExceptionFilter
    } },
#elif GAME_VERSION == 53
    { "1.53.0.203", 0x5A031D73, 0x0302A000, {
        RVA(0x142B97950),  // GDynamicRHI
        RVA(0x142155138),  // FD3D9DynamicRHI_vtable
        RVA(0x140222BA0),  // Tracing_OutputToLog
        RVA(0x142C53804),  // Tracing_currentLevel
        RVA(0x142C53808),  // Tracing_currentFlags
        RVA(0x1402151D0),  // String_assign
        RVA(0x140212C80),  // Vector_PushBack8
        RVA(0x142C06218),  // s_clientApp
        RVA(0x142242120),  // UnrealClientApp_vtable
        RVA(0x141556060),  // GetSiteConfigFromWeb
        RVA(0x1413BC030),  // ClientApp_GetVersionString
        RVA(0x142C554A8),  // Core_s_singleton
        RVA(0x14020FA70),  // PakFileSystem_Configure
        RVA(0x14020FF00),  // PakFileSystem_GetModTime
        RVA(0x14020FFD0),  // PakFileSystem_LoadFromPak
        RVA(0x142BE8B38),  // GameDatabasePaths_s_singleton
        RVA(0x140497C90),  // appOnFailSHAVerification
        RVA(0x140ED6FE0),  // FGFxFileOpener_OpenFile
        RVA(0x14107FB10),  // UMarvelGFxFrontEnd_VideoSettings_GetOptionValues_Resolution
        RVA(0x141142E30),  // UMarvelGFxGameUI_UpdateActorComponentScreenLocation
        0,                 // AMarvelHUD_ProjectFromGameToScreen
        0,                 // AMarvelHUD_UpdateScreenEdgeEntityPointers
        RVA(0x1410261D0),  // UMarvelGFxFloatingNumberComp_OnUpdateScreenPosition
        RVA(0x14098F810),  // UGameViewportClient_GetMousePosition
        RVA(0x14098FF70),  // UGameViewportClient_GetViewportSize
        RVA(0x1418F2F60),  // Scaleform_GFx_MovieImpl_SetViewport
        0,                 // Scaleform_GFx_Loader_Destructor
        0,                 // CryptImportKey
        0,                 // SetUnhandledExceptionFilter
    } },
#endif
};

constexpr size_t kNumKnownVersions = sizeof(s_knownVersions) / sizeof(s_knownVersions[0]);

}  // namespace

const VersionInfo* GetVersionInfo(uint32_t timestamp, uint32_t sizeOfImage)
{
    for (size_t i = 0; i < kNumKnownVersions; ++i)
    {
        const VersionInfo& versionInfo = s_knownVersions[i];
        if (versionInfo.timestamp == timestamp && versionInfo.sizeOfImage == sizeOfImage)
            return &versionInfo;
    }

    return nullptr;
}

}  // namespace Jarvis
