#pragma once

#include "GUI/GuiBase.h"
#include "Hooks/D3D9.h"

namespace Jarvis::ImGuiBridge
{

constexpr int kToggleKey = VK_F8;

inline D3D9::ResetFn g_ResetOriginal = nullptr;
inline D3D9::PresentFn g_PresentOriginal = nullptr;

inline Jarvis::GuiBase* g_Gui = nullptr;

HRESULT STDMETHODCALLTYPE Reset(
    IDirect3DDevice9* pDevice,
    D3DPRESENT_PARAMETERS* pPresentationParameters);

HRESULT STDMETHODCALLTYPE Present(
    IDirect3DDevice9* pDevice,
    const RECT* pSourceRect,
    const RECT* pDestRect,
    HWND hDestWindowOverride,
    const RGNDATA* pDirtyRegion);

}  // namespace Jarvis::ImGuiBridge
