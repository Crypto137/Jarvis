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
    FVector2D MIN_RESOLUTION;  // Defaults to 1152x768
    FVector2D MAX_RESOLUTION;  // Defaults to 2560x1600
    char __ResolutionSort__Delegate[16];
};

#if GAME_VERSION == 48
static_assert(sizeof(UMarvelGFxFrontEnd_VideoSettings) == 400);
#elif GAME_VERSION == 52
static_assert(sizeof(UMarvelGFxFrontEnd_VideoSettings) == 660);
#elif GAME_VERSION == 53
static_assert(sizeof(UMarvelGFxFrontEnd_VideoSettings) == 664);
#endif

struct UMarvelGFxFloatingNumberComp : UActorComponent
{
    // Renamed to Update() in 1.53.
    using OnUpdateScreenPositionFn = void (__fastcall *)(UMarvelGFxFloatingNumberComp* floatingNumberComp, UCanvas* Canvas, float RenderDelta);

    INT m_damageNumbersCount;
    INT m_uninitializedDamageTexts;
    FColor Green;
    FColor Cyan;
    FColor Red;
    FColor LightPurple;
    FColor Orange;
    FColor LightOrange;
    FColor White;
    FColor Yellow;
    UFont* defaultFont;
    UFont* defaultRussianFont;
    UFont* italicFont;
    FFontRenderInfo m_defaultFontRenderInfo;
    FLOAT m_defaultFontScale;
    FLOAT m_fontScale;
    FLOAT m_damageNumberYOffset;
    FLOAT m_damageToPlayerColorScaler;
    FLOAT m_incomingPlayerDamageColorScalar;
    UTexture2D* critTexture;
    UTexture2D* superCritTexture;
    UTexture2D* lastHitTexture;
    // Somehow this is 296 bytes on Windows (304 bytes on Mac as expected), some compiler voodoo is going on.
    //BITFIELD damageNumberMoveLeftOrRight : 1;
    //BITFIELD criticalNumberMoveLeftOrRight : 1;
};

static_assert(sizeof(UMarvelGFxFloatingNumberComp) == 296);

struct UMarvelGFxActorComp;

struct UMarvelGFxGameUI
{
#if GAME_VERSION >= 53
    using UpdateActorComponentScreenLocationFn = void(__fastcall*)(UMarvelGFxGameUI* gameUI, UMarvelGFxActorComp* actorComp,
        UCanvas* Canvas, FVector2D halfResDiff, float RenderDelta);
#else
    using UpdateActorComponentScreenLocationFn = void (__fastcall *)(UMarvelGFxGameUI* gameUI, AMarvelHUD* mhud, UMarvelGFxActorComp* actorComp,
        UCanvas* Canvas, FVector2D halfResDiff, float RenderDelta);
#endif
};
