#pragma once

#include "Engine/MarvelGame.h"
#include "Engine/Scaleform.h"
#include "Engine/UnrealEngine3.h"

namespace Jarvis::UnrealWrapper
{

// Most of the hooks here resolve various side effects that appear as a result of UI scale and render resolution not matching.

inline UMarvelGFxFrontEnd_VideoSettings::GetOptionValues_ResolutionFn g_UMarvelGFxFrontEnd_VideoSettings_GetOptionValues_ResolutionOriginal = nullptr;
inline UMarvelGFxGameUI::UpdateActorComponentScreenLocationFn g_UMarvelGFxGameUI_UpdateActorComponentScreenLocationOriginal = nullptr;
inline AMarvelHUD::ProjectFromGameToScreenFn g_AMarvelHUD_ProjectFromGameToScreenOriginal = nullptr;
inline AMarvelHUD::UpdateScreenEdgeEntityPointersFn g_AMarvelHUD_UpdateScreenEdgeEntityPointersOriginal = nullptr;
inline UMarvelGFxFloatingNumberComp::OnUpdateScreenPositionFn g_UMarvelGFxFloatingNumberComp_OnUpdateScreenPositionOriginal = nullptr;
inline UGameViewportClient::GetMousePositionFn g_UGameViewportClient_GetMousePositionOriginal = nullptr;
inline UGameViewportClient::GetViewportSizeFn g_UGameViewportClient_GetViewportSizeOriginal = nullptr;
inline Scaleform::GFx::MovieImpl::SetViewportFn g_Scaleform_GFx_MovieImpl_SetViewportOriginal = nullptr;

// Adds high resolution options to the video settings menu.
void __fastcall UMarvelGFxFrontEnd_VideoSettings_GetOptionValues_Resolution(UMarvelGFxFrontEnd_VideoSettings* videoSettings, void* result);

// Translates positions for entity tooltips and overhead indicators.
#if GAME_VERSION >= 53
void __fastcall UMarvelGFxGameUI_UpdateActorComponentScreenLocation(UMarvelGFxGameUI* gameUI, UMarvelGFxActorComp* actorComp,
    UCanvas* Canvas, FVector2D halfResDiff, float RenderDelta);
#else
void __fastcall UMarvelGFxGameUI_UpdateActorComponentScreenLocation(UMarvelGFxGameUI* gameUI, AMarvelHUD* mhud, UMarvelGFxActorComp* actorComp,
    UCanvas* Canvas, FVector2D halfResDiff, float RenderDelta);
#endif

// Translates positions for offscreen entity indicators.
FVector* __fastcall AMarvelHUD_ProjectFromGameToScreen(AMarvelHUD* hud, FVector* result, FVector* worldPosition);

// Flags AMarvelHUD_ProjectFromGameToScreen to apply translation.
void __fastcall AMarvelHUD_UpdateScreenEdgeEntityPointers(AMarvelHUD* hud);

// Scales combat text (damage numbers)
void __fastcall UMarvelGFxFloatingNumberComp_OnUpdateScreenPosition(UMarvelGFxFloatingNumberComp* floatingNumberComp, UCanvas* Canvas, float RenderDelta);

// Translates mouse position for embedded CEF frames.
FVector2D* __fastcall UGameViewportClient_GetMousePosition(UGameViewportClient* gameViewportClient, FVector2D* result);

// Clamps game UI layout to 1080p horizontal resolution.
void __fastcall UGameViewportClient_GetViewportSize(UGameViewportClient* gameViewportClient, FVector2D* result);

// Sets scale factor when rendering Scaleform GFx movies.
void __fastcall Scaleform_GFx_MovieImpl_SetViewport(Scaleform::GFx::MovieImpl* movieImpl, Scaleform::GFx::Viewport* viewport);

}  // Jarvis::UnrealWrapper
