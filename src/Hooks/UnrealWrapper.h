#pragma once

namespace Scaleform::GFx
{

struct Viewport
{
    int BufferWidth;
    int BufferHeight;
    int Left;
    int Top;
    int Width;
    int Height;
    int ScissorLeft;
    int ScissorTop;
    int ScissorWidth;
    int ScissorHeight;
    unsigned int Flags;
    float Scale;
    float AspectRatio;
};

}

namespace Jarvis::UnrealWrapper
{

// How to find Scaleform::GFx::MovieImpl::SetViewport in the Windows binary:
// - UGFxMoviePlayer::Start() (anchor string flash.utils.getDefinitionByName)
// - FGFxEngine::GetEngineNoRender()
// - FGFxEngine::FGFxEngine()
// - FGFxEngine::InitGFxLoaderCommon()
// - Scaleform::GFx::AS3Support::AS3Support()
// - Scaleform::GFx::AS3Support::CreateMovie() (from vtable)
// - Scaleform::GFx::MovieImpl::MovieImpl()
// - Scaleform::GFx::MovieImpl::SetViewport() (from vtable)

using UMarvelGFxFrontEnd_GetResolutionOptionsFn = void(__fastcall*)(void* videoSettings, void* result);
using UGameViewportClient_GetViewportSizeFn = void(__fastcall*)(void* gameViewportClient, float* result);
using Scaleform_GFx_MovieImpl_SetViewportFn = void(__fastcall*)(void* movie, Scaleform::GFx::Viewport* viewport);

inline UMarvelGFxFrontEnd_GetResolutionOptionsFn g_UMarvelGFxFrontEnd_GetResolutionOptionsOriginal = nullptr;
inline UGameViewportClient_GetViewportSizeFn g_UGameViewportClient_GetViewportSizeOriginal = nullptr;
inline Scaleform_GFx_MovieImpl_SetViewportFn g_Scaleform_GFx_MovieImpl_SetViewportOriginal = nullptr;

// UMarvelGFxFrontEnd_VideoSettings::GetOptionValues_Resolution
void __fastcall UMarvelGFxFrontEnd_GetResolutionOptions(void* videoSettings, void* result);

// UGameViewportClient::GetViewportSize
void __fastcall UGameViewportClient_GetViewportSize(void* gameViewportClient, float* result);

// Scaleform::GFx::MovieImpl::SetViewport
void __fastcall Scaleform_GFx_MovieImpl_SetViewport(void* movie, Scaleform::GFx::Viewport* viewport);

}  // Jarvis::UnrealWrapper
