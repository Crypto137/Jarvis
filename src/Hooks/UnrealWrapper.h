#pragma once

#include "Engine/MarvelGame.h"
#include "Engine/Scaleform.h"
#include "Engine/UnrealEngine3.h"

namespace Jarvis::UnrealWrapper
{

inline UMarvelGFxFrontEnd_VideoSettings::GetOptionValues_ResolutionFn g_UMarvelGFxFrontEnd_VideoSettings_GetOptionValues_ResolutionOriginal = nullptr;
inline UMarvelGFxGameUI::UpdateActorComponentScreenLocationFn g_UMarvelGFxGameUI_UpdateActorComponentScreenLocationOriginal = nullptr;
inline AMarvelHUD::ProjectFromGameToScreenFn g_AMarvelHUD_ProjectFromGameToScreenOriginal = nullptr;
inline AMarvelHUD::UpdateScreenEdgeEntityPointersFn g_AMarvelHUD_UpdateScreenEdgeEntityPointersOriginal = nullptr;
inline UGameViewportClient::GetMousePositionFn g_UGameViewportClient_GetMousePositionOriginal = nullptr;
inline UGameViewportClient::GetViewportSizeFn g_UGameViewportClient_GetViewportSizeOriginal = nullptr;
inline Scaleform::GFx::MovieImpl::SetViewportFn g_Scaleform_GFx_MovieImpl_SetViewportOriginal = nullptr;

// UMarvelGFxFrontEnd_VideoSettings::GetOptionValues_Resolution
void __fastcall UMarvelGFxFrontEnd_VideoSettings_GetOptionValues_Resolution(UMarvelGFxFrontEnd_VideoSettings* videoSettings, void* result);

// UMarvelGFxGameUI::UpdateActorComponentScreenLocation
#if GAME_VERSION >= 53
void __fastcall UMarvelGFxGameUI_UpdateActorComponentScreenLocation(UMarvelGFxGameUI* gameUI, UMarvelGFxActorComp* actorComp,
    UCanvas* canvas, FVector2D offset, float a6);
#else
void __fastcall UMarvelGFxGameUI_UpdateActorComponentScreenLocation(UMarvelGFxGameUI* gameUI, AMarvelHUD* hud, UMarvelGFxActorComp* actorComp,
    UCanvas* canvas, FVector2D offset, float a6);
#endif

// AMarvelHUD::ProjectFromGameToScreen
FVector* __fastcall AMarvelHUD_ProjectFromGameToScreen(AMarvelHUD* hud, FVector* result, FVector* worldPosition);

// AMarvelHUD::UpdateScreenEdgeEntityPointers
void __fastcall AMarvelHUD_UpdateScreenEdgeEntityPointers(AMarvelHUD* hud);

// UGameViewportClient::GetMousePosition
FVector2D* __fastcall UGameViewportClient_GetMousePosition(UGameViewportClient* gameViewportClient, FVector2D* result);

// UGameViewportClient::GetViewportSize
void __fastcall UGameViewportClient_GetViewportSize(UGameViewportClient* gameViewportClient, FVector2D* result);

// Scaleform::GFx::MovieImpl::SetViewport
void __fastcall Scaleform_GFx_MovieImpl_SetViewport(Scaleform::GFx::MovieImpl* movieImpl, Scaleform::GFx::Viewport* viewport);

}  // Jarvis::UnrealWrapper
