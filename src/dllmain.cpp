#include <windows.h>
#include <unknwn.h>

#include "Hooks/Hooks.h"

namespace
{

using DirectInput8CreateFn = HRESULT(WINAPI*)(
    HINSTANCE hinst,
    DWORD dwVersion,
    REFIID riidltf,
    LPVOID* ppvOut,
    LPUNKNOWN punkOuter);

DirectInput8CreateFn LoadDirectInput8CreateFn()
{
    wchar_t path[MAX_PATH];
    GetSystemDirectoryW(path, MAX_PATH);
    wcscat_s(path, L"\\dinput8.dll");

    HMODULE module = LoadLibraryW(path);
    if (!module)
        return nullptr;

    return reinterpret_cast<DirectInput8CreateFn>(GetProcAddress(module, "DirectInput8Create"));
}

}  // namespace

extern "C" __declspec(dllexport) HRESULT WINAPI DirectInput8Create(
    HINSTANCE instance,
    DWORD version,
    REFIID riid,
    LPVOID* out,
    LPUNKNOWN outer)
{
    static const DirectInput8CreateFn original = LoadDirectInput8CreateFn();
    if (!original)
        return E_FAIL;

    return original(instance, version, riid, out, outer);
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID)
{
    switch (reason)
    {
        case DLL_PROCESS_ATTACH:
            DisableThreadLibraryCalls(module);
            Jarvis::Init();
            break;

        case DLL_PROCESS_DETACH:
            Jarvis::Shutdown();
            break;

        case DLL_THREAD_ATTACH:
        case DLL_THREAD_DETACH:
            break;
    }

    return TRUE;
}
