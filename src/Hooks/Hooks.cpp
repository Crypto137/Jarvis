#include "hooks.h"

#include <cassert>
#include <atomic>
#include <cstdint>

#include "windows.h"
#include "MinHook.h"

#include "Gazillion/ClientGame/ClientApp.h"
#include "Gazillion/Core/CoreGazillion.h"
#include "Gazillion/Core/Collections/Vector.h"
#include "Gazillion/Core/String/String.h"
#include "Gazillion/Core/Tracing/Tracing.h"
#include "Gazillion/Game/GameDatabase/GameDatabasePaths.h"
#include "GUI/GuiImpl.h"
#include "GUI/GuiTabs.h"
#include "Hooks/ClientAppWrapper.h"
#include "Hooks/D3D9.h"
#include "Hooks/HookUtils.h"
#include "Hooks/ImGuiBridge.h"
#include "Hooks/PakFileSystemWrapper.h"
#include "Hooks/UnrealWrapper.h"
#include "Hooks/VersionInfo.h"
#include "Hooks/WinApiWrapper.h"

namespace Gazillion
{

struct PakFileConfigurationSetting;

}  // namespace Gazillion

namespace Jarvis
{

namespace
{

std::atomic<bool> s_initialized = false;
std::atomic<bool> s_running = false;
bool s_minHookEnabled = false;
const VersionInfo* s_versionInfo = nullptr;

bool DetectVersionInfo()
{
    const uint8_t* base = reinterpret_cast<const uint8_t*>(GetModuleHandleW(nullptr));

    const IMAGE_DOS_HEADER* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE)
        return false;

    const IMAGE_NT_HEADERS64* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE)
        return false;

    DWORD timestamp = nt->FileHeader.TimeDateStamp;
    DWORD sizeOfImage = nt->OptionalHeader.SizeOfImage;

    const VersionInfo* versionInfo = GetVersionInfo(timestamp, sizeOfImage);
    if (!versionInfo)
        return false;

    s_versionInfo = versionInfo;
    return true;
}

void InitPointers()
{
    assert(s_versionInfo);

    Gazillion::Tracing::currentLevel = HookUtils::GetPointer<int>(s_versionInfo->addresses.Tracing_currentLevel);
    Gazillion::Tracing::currentFlags = HookUtils::GetPointer<int>(s_versionInfo->addresses.Tracing_currentFlags);

    Gazillion::Tracing::OutputToLog =
        static_cast<Gazillion::Tracing::OutputToLogFn>(HookUtils::GetPointer(s_versionInfo->addresses.Tracing_OutputToLog));

    Gazillion::basic_string<Gazillion::AllocatorSTL<char>>::s_assign =
        static_cast<Gazillion::basic_string<Gazillion::AllocatorSTL<char>>::AssignFn>(HookUtils::GetPointer(s_versionInfo->addresses.String_assign));

    Gazillion::Vector<Gazillion::PakFileConfigurationSetting*>::s_push_back =
        static_cast<Gazillion::Vector<Gazillion::PakFileConfigurationSetting*>::PushBackFn>(HookUtils::GetPointer(s_versionInfo->addresses.Vector_PushBack8));

    Gazillion::s_clientApp = HookUtils::GetPointer<Gazillion::ClientApp*>(s_versionInfo->addresses.s_clientApp);
    Gazillion::Core::s_singleton = HookUtils::GetPointer<Gazillion::Core*>(s_versionInfo->addresses.Core_s_singleton);
    Gazillion::GameDatabasePaths::s_singleton = HookUtils::GetPointer<Gazillion::GameDatabasePaths*>(s_versionInfo->addresses.GameDatabasePaths_s_singleton);
}

void InitClientAppWrapper()
{
    assert(s_versionInfo);

    if (s_versionInfo->addresses.UnrealClientApp_vtable)
    {
        void** vtable = HookUtils::GetPointer<void*>(s_versionInfo->addresses.UnrealClientApp_vtable);
        HookUtils::Patch(&vtable[Gazillion::ClientApp::eVTS_Initialize], &ClientAppWrapper::Initialize, &ClientAppWrapper::g_InitializeOriginal);
        HookUtils::Patch(&vtable[Gazillion::ClientApp::eVTS_Shutdown], &ClientAppWrapper::Shutdown, &ClientAppWrapper::g_ShutdownOriginal);
        HookUtils::Patch(&vtable[Gazillion::ClientApp::eVTS_Tick], &ClientAppWrapper::Tick, &ClientAppWrapper::g_TickOriginal);
    }

    if (s_versionInfo->addresses.GetSiteConfigFromWeb)
    {
        void* getSiteConfigFromWeb = HookUtils::GetPointer<void>(s_versionInfo->addresses.GetSiteConfigFromWeb);
        HookUtils::CreateDetour(getSiteConfigFromWeb, &ClientAppWrapper::GetSiteConfigFromWeb, &ClientAppWrapper::g_GetSiteConfigFromWebOriginal);
    }
}

void InitPakFileSystemWrapper()
{
    assert(s_versionInfo);

    if (s_versionInfo->addresses.PakFileSystem_Configure)
    {
        void* pakFileSystemConfigure = HookUtils::GetPointer<void>(s_versionInfo->addresses.PakFileSystem_Configure);
        HookUtils::CreateDetour(pakFileSystemConfigure, &PakFileSystemWrapper::PakFileSystem_Configure, &PakFileSystemWrapper::g_PakFileSystem_Configure);
    }

    if (s_versionInfo->addresses.PakFileSystem_LoadFromPak)
    {
        void* pakFileSystemLoadFromPak = HookUtils::GetPointer<void>(s_versionInfo->addresses.PakFileSystem_LoadFromPak);
        HookUtils::CreateDetour(pakFileSystemLoadFromPak, &PakFileSystemWrapper::PakFileSystem_LoadFromPak, &PakFileSystemWrapper::g_PakFileSystem_LoadFromPak);
    }

    Jarvis::PakFileSystemWrapper::g_PakFileSystem_GetModTime =
        static_cast<Gazillion::PakFileSystem::GetModTimeFn>(HookUtils::GetPointer(s_versionInfo->addresses.PakFileSystem_GetModTime));
}

void InitUnrealWrapper()
{
    assert(s_versionInfo);

    void* getOptionValuesResolution = HookUtils::GetPointer<void>(s_versionInfo->addresses.UMarvelGFxFrontEnd_VideoSettings_GetOptionValues_Resolution);
    if (getOptionValuesResolution)
    {
        HookUtils::CreateDetour(getOptionValuesResolution,
            &UnrealWrapper::UMarvelGFxFrontEnd_VideoSettings_GetOptionValues_Resolution,
            &UnrealWrapper::g_UMarvelGFxFrontEnd_VideoSettings_GetOptionValues_ResolutionOriginal);
    }

    void* updateActorComponentScreenLocation = HookUtils::GetPointer<void>(s_versionInfo->addresses.UMarvelGFxGameUI_UpdateActorComponentScreenLocation);
    if (updateActorComponentScreenLocation)
    {
        HookUtils::CreateDetour(updateActorComponentScreenLocation,
            &UnrealWrapper::UMarvelGFxGameUI_UpdateActorComponentScreenLocation,
            &UnrealWrapper::g_UMarvelGFxGameUI_UpdateActorComponentScreenLocationOriginal);
    }

    void* projectFromGameToScreen = HookUtils::GetPointer<void>(s_versionInfo->addresses.AMarvelHUD_ProjectFromGameToScreen);
    if (projectFromGameToScreen)
    {
        HookUtils::CreateDetour(projectFromGameToScreen,
            &UnrealWrapper::AMarvelHUD_ProjectFromGameToScreen,
            &UnrealWrapper::g_AMarvelHUD_ProjectFromGameToScreenOriginal);
    }

    void* updateScreenEdgeEntityPointers = HookUtils::GetPointer<void>(s_versionInfo->addresses.AMarvelHUD_UpdateScreenEdgeEntityPointers);
    if (updateScreenEdgeEntityPointers)
    {
        HookUtils::CreateDetour(updateScreenEdgeEntityPointers,
            &UnrealWrapper::AMarvelHUD_UpdateScreenEdgeEntityPointers,
            &UnrealWrapper::g_AMarvelHUD_UpdateScreenEdgeEntityPointersOriginal);
    }

    void* floatingNumberCompOnUpdateScreenPosition = HookUtils::GetPointer<void>(s_versionInfo->addresses.UMarvelGFxFloatingNumberComp_OnUpdateScreenPosition);
    if (floatingNumberCompOnUpdateScreenPosition)
    {
        HookUtils::CreateDetour(floatingNumberCompOnUpdateScreenPosition,
            &UnrealWrapper::UMarvelGFxFloatingNumberComp_OnUpdateScreenPosition,
            &UnrealWrapper::g_UMarvelGFxFloatingNumberComp_OnUpdateScreenPositionOriginal);
    }

    void* getMousePosition = HookUtils::GetPointer<void>(s_versionInfo->addresses.UGameViewportClient_GetMousePosition);
    if (getMousePosition)
    {
        HookUtils::CreateDetour(getMousePosition,
            &UnrealWrapper::UGameViewportClient_GetMousePosition,
            &UnrealWrapper::g_UGameViewportClient_GetMousePositionOriginal);
    }

    void* getViewportSize = HookUtils::GetPointer<void>(s_versionInfo->addresses.UGameViewportClient_GetViewportSize);
    if (getViewportSize)
    {
        HookUtils::CreateDetour(getViewportSize,
            &UnrealWrapper::UGameViewportClient_GetViewportSize,
            &UnrealWrapper::g_UGameViewportClient_GetViewportSizeOriginal);
    }

    void* setViewport = HookUtils::GetPointer<void>(s_versionInfo->addresses.Scaleform_GFx_MovieImpl_SetViewport);
    if (setViewport)
    {
        HookUtils::CreateDetour(setViewport,
            &UnrealWrapper::Scaleform_GFx_MovieImpl_SetViewport,
            &UnrealWrapper::g_Scaleform_GFx_MovieImpl_SetViewportOriginal);
    }
}

void InitWinApiWrapper()
{
    assert(s_versionInfo);

    if (s_versionInfo->addresses.CryptImportKey)
    {
        void** slot = HookUtils::GetPointer<void*>(s_versionInfo->addresses.CryptImportKey);
        HookUtils::Patch(slot, &WinApiWrapper::CryptImportKey, &WinApiWrapper::g_CryptImportKeyOriginal);
    }

    if (s_versionInfo->addresses.SetUnhandledExceptionFilter)
    {
        void** slot = HookUtils::GetPointer<void*>(s_versionInfo->addresses.SetUnhandledExceptionFilter);
        HookUtils::Patch(slot, &WinApiWrapper::SetUnhandledExceptionFilter, &WinApiWrapper::g_SetUnhandledExceptionFilterOriginal);
    }
}

void UpdateImGuiBridge()
{
    assert(s_versionInfo);

    if (!s_versionInfo->addresses.GDynamicRHI || !s_versionInfo->addresses.FD3D9DynamicRHI_vtable)
        return;

    // Vtables are per device, so this identifies the device that was patched.
    static void* patchedVtable = nullptr;

    void* rhi = nullptr;
    void* rhiVtable = nullptr;
    void* dev = nullptr;
    void** vtable = nullptr;

    if (!HookUtils::Read(HookUtils::GetPointer(s_versionInfo->addresses.GDynamicRHI), &rhi, sizeof(rhi)) || !rhi)
        return;

    // Not the D3D9 RHI: either another renderer, or a different build.
    if (!HookUtils::Read(rhi, &rhiVtable, sizeof(rhiVtable)) || rhiVtable != HookUtils::GetPointer(s_versionInfo->addresses.FD3D9DynamicRHI_vtable))
        return;

    // IDirect3DDevice9* inside the D3D9 RHI. Move this to VersionInfo if it's actually different.
    constexpr size_t kRhiDevice = 0x34;

    if (!HookUtils::Read(static_cast<uint8_t*>(rhi) + kRhiDevice, &dev, sizeof(dev)) || !dev)
        return;

    if (!HookUtils::Read(dev, &vtable, sizeof(vtable)) || !vtable || vtable == patchedVtable)
        return;

    void* slots[D3D9::eDMS_Present + 1];

    if (!HookUtils::Read(vtable, slots, sizeof(slots)) || !slots[D3D9::eDMS_Reset] || !slots[D3D9::eDMS_Present])
        return;

    ImGuiBridge::g_Gui = &GuiImpl::Instance();

    HookUtils::Patch(&vtable[D3D9::eDMS_Reset], &ImGuiBridge::Reset, &ImGuiBridge::g_ResetOriginal);
    HookUtils::Patch(&vtable[D3D9::eDMS_Present], &ImGuiBridge::Present, &ImGuiBridge::g_PresentOriginal);

    patchedVtable = vtable;
}

DWORD WINAPI HookThread(LPVOID)
{
    // The device doesn't exist yet at startup, and may be recreated later.
    while (s_running)
    {
        UpdateImGuiBridge();
        Sleep(500);
    }

    return 0;
}

} // namespace

void Init()
{
    bool initialized = s_initialized.exchange(true);
    if (initialized)
        return;

    if (!DetectVersionInfo())
        return;

    if (MH_Initialize() == MH_OK)
        s_minHookEnabled = true;

    InitPointers();
    InitClientAppWrapper();
    InitPakFileSystemWrapper();
    InitUnrealWrapper();
    InitWinApiWrapper();
    
    GuiTabs::Initialize();

    if (s_minHookEnabled)
        MH_EnableHook(MH_ALL_HOOKS);

    s_running = true;

    HANDLE thread = CreateThread(nullptr, 0, HookThread, nullptr, 0, nullptr);
    if (thread)
        CloseHandle(thread);
}

void Shutdown()
{
    bool running = s_running.exchange(false);
    if (!running)
        return;

    if (s_minHookEnabled)
    {
        MH_DisableHook(MH_ALL_HOOKS);
        MH_Uninitialize();
        s_minHookEnabled = false;
    }
}

}  // namespace Jarvis
