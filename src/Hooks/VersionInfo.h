#pragma once

#include <cstdint>

namespace Jarvis
{

struct VersionInfoAddresses
{
    // D3D9 Hooking for ImGui injection
    uint64_t GDynamicRHI;
    uint64_t FD3D9DynamicRHI_vtable;

    // Logging
    uint64_t Tracing_OutputToLog;
    uint64_t Tracing_currentLevel;
    uint64_t Tracing_currentFlags;

    // String
    uint64_t String_assign;

    // Vector
    uint64_t Vector_PushBack8;

    // ClientApp
    uint64_t s_clientApp;
    uint64_t UnrealClientApp_vtable;
    uint64_t GetSiteConfigFromWeb;
    uint64_t ClientApp_GetVersionString;

    // Core
    uint64_t Core_s_singleton;

    // GameDatabase
    uint64_t PakFileSystem_Configure;
    uint64_t PakFileSystem_GetModTime;
    uint64_t PakFileSystem_LoadFromPak;
    uint64_t GameDatabasePaths_s_singleton;

    // Unreal Extensions
    uint64_t appOnFailSHAVerification;
    uint64_t FGFxFileOpener_OpenFile;

    // UI Scaling
    uint64_t UMarvelGFxFrontEnd_VideoSettings_GetOptionValues_Resolution;
    uint64_t UMarvelGFxGameUI_UpdateActorComponentScreenLocation;
    uint64_t AMarvelHUD_ProjectFromGameToScreen;
    uint64_t AMarvelHUD_UpdateScreenEdgeEntityPointers;
    uint64_t UMarvelGFxFloatingNumberComp_OnUpdateScreenPosition;
    uint64_t UGameViewportClient_GetMousePosition;
    uint64_t UGameViewportClient_GetViewportSize;
    uint64_t Scaleform_GFx_MovieImpl_SetViewport;

    // General bug fixes
    uint64_t Scaleform_GFx_Loader_Destructor;   // Fix for crash on exit in 1.48

    // Windows API call fixes
    uint64_t CryptImportKey;                    // Encryption fix for legacy versions of Wine
    uint64_t SetUnhandledExceptionFilter;       // Used to disable crash dump creation
};

struct VersionInfo
{
    const char* name;
    uint32_t timestamp;
    uint32_t sizeOfImage;
    VersionInfoAddresses addresses;
};

const VersionInfo* GetVersionInfo(uint32_t timestamp, uint32_t sizeOfImage);

}  // namespace Jarvis
