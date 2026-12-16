#pragma once

#include "Engine/UnrealEngine3.h"

// Contains Marvel Heroes specific Unreal Engine side structures.
// Generic Unreal Engine structures belong in UnrealEngine3.h.

struct AMarvelHUD : AHUD
{
    using ProjectFromGameToScreenFn = FVector* (__fastcall *)(AMarvelHUD* hud, FVector* result, FVector* worldPosition);
    using UpdateScreenEdgeEntityPointersFn = void (__fastcall *)(AMarvelHUD* hud);

    char data[640];
};

static_assert(sizeof(AMarvelHUD) == 2016);

// Class hierarchy (to be confirmed): UObject -> UGFxObject -> UMarvelGFxPanel -> UMarvelGFxPanelFrontEnd -> UMarvelGFxFrontEnd_SettingsBase -> UMarvelGFxFrontEnd_VideoSettings
// TODO: Restore structures for the entire hierarchy?
struct UMarvelGFxFrontEnd_VideoSettings
{
    using GetOptionValues_ResolutionFn = void (__fastcall *)(UMarvelGFxFrontEnd_VideoSettings* videoSettings, void* result);

#if GAME_VERSION == 48
    char baseData[368];
#elif GAME_VERSION == 52
    char baseData[628];
#elif GAME_VERSION == 53
    char baseData[632];
#endif
    FVector2D m_resolutionMin;  // Defaults to 1152x768
    FVector2D m_resolutionMax;  // Defaults to 2560x1600
    char unkData[16];
};

#if GAME_VERSION == 48
static_assert(sizeof(UMarvelGFxFrontEnd_VideoSettings) == 400);
#elif GAME_VERSION == 52
static_assert(sizeof(UMarvelGFxFrontEnd_VideoSettings) == 660);
#elif GAME_VERSION == 53
static_assert(sizeof(UMarvelGFxFrontEnd_VideoSettings) == 664);
#endif

struct UMarvelGFxActorComp;

struct UMarvelGFxGameUI
{
#if GAME_VERSION >= 53
    using UpdateActorComponentScreenLocationFn = void(__fastcall*)(UMarvelGFxGameUI* gameUI, UMarvelGFxActorComp* actorComp,
        UCanvas* canvas, FVector2D offset, float a6);
#else
    using UpdateActorComponentScreenLocationFn = void (__fastcall *)(UMarvelGFxGameUI* gameUI, AMarvelHUD* hud, UMarvelGFxActorComp* actorComp,
        UCanvas* canvas, FVector2D offset, float a6);
#endif
};
