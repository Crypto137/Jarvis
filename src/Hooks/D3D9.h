#pragma once

#include <windows.h>
#include <d3d9.h>

namespace D3D9
{

enum DeviceMethodSlot
{
    eDMS_Reset = 16,
    eDMS_Present = 17,
};

using ResetFn = HRESULT (STDMETHODCALLTYPE *)(
    IDirect3DDevice9* pDevice,
    D3DPRESENT_PARAMETERS* pPresentationParameters);

using PresentFn = HRESULT (STDMETHODCALLTYPE *)(
    IDirect3DDevice9* pDevice,
    const RECT* pSourceRect,
    const RECT* pDestRect,
    HWND hDestWindowOverride,
    const RGNDATA* pDirtyRegion);

}  // namespace D3D9
