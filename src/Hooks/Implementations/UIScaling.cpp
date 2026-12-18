#include "Hooks/Implementations/UIScaling.h"

#include "Gazillion/Core/Tracing/Tracing.h"

namespace Jarvis::UIScaling
{

constexpr float kMaxUIHeight = 1080.0f;

static bool s_updatingScreenEdgeEntityPointers = false;
static float s_currentScaleformViewportScale = 1.0f;

void __fastcall UMarvelGFxFrontEnd_VideoSettings_GetOptionValues_Resolution(UMarvelGFxFrontEnd_VideoSettings* videoSettings, void* result)
{
    // The game clamps resolution options to the range from 1152x768 to 2560x1600.
    // We patch these values here in the video settings object here before they
    // get passed to the UI code.

    /*
    // quick and dirty way to find offsets for unknown versions
    for (int i = 0; i < 512; ++i)
    {
        float value = static_cast<float*>(videoSettings)[i];
        Gazillion::Tracing::OutputToLog(TRACE_LEVEL_INFORMATION, "[Jarvis]", TRACE_FLAG_CORE, "[%d] = %f", i, value);
    }
    return;
    */

    videoSettings->MAX_RESOLUTION.X = 7680.0f;
    videoSettings->MAX_RESOLUTION.Y = 4320.0f;

    g_UMarvelGFxFrontEnd_VideoSettings_GetOptionValues_ResolutionOriginal(videoSettings, result);
}

#if GAME_VERSION >= 53
void __fastcall UMarvelGFxGameUI_UpdateActorComponentScreenLocation(UMarvelGFxGameUI* gameUI, UMarvelGFxActorComp* actorComp,
    UCanvas* Canvas, FVector2D halfResDiff, float RenderDelta)
#else
void __fastcall UMarvelGFxGameUI_UpdateActorComponentScreenLocation(UMarvelGFxGameUI* gameUI, AMarvelHUD* mhud, UMarvelGFxActorComp* actorComp,
    UCanvas* Canvas, FVector2D halfResDiff, float RenderDelta)
#endif
{
    // Here we temporarily scale UCanvas to make sure actor overhead bars / tooltips are correctly placed when we're scaling the UI.
    // Here we assume that ClipX/Y are equal to SizeX/Y, which theoretically may not be accurate with non-zero origin values.
    // In practice I don't think the game uses non-zero origin values, so I believe it should be fine.
    float clipX, clipY;
    int sizeX, sizeY;

    bool translate = Canvas->ClipY > kMaxUIHeight;

    if (translate)
    {
        clipX = Canvas->ClipX;
        clipY = Canvas->ClipY;
        sizeX = Canvas->SizeX;
        sizeY = Canvas->SizeY;

        float factor = clipY / kMaxUIHeight;

        Canvas->ClipX = clipX / factor;
        Canvas->ClipY = kMaxUIHeight;
        Canvas->SizeX = static_cast<int>(sizeX / factor);
        Canvas->SizeY = static_cast<int>(kMaxUIHeight);
    }
    
#if GAME_VERSION >= 53
    g_UMarvelGFxGameUI_UpdateActorComponentScreenLocationOriginal(gameUI, actorComp, Canvas, halfResDiff, RenderDelta);
#else
    g_UMarvelGFxGameUI_UpdateActorComponentScreenLocationOriginal(gameUI, mhud, actorComp, Canvas, halfResDiff, RenderDelta);
#endif

    if (translate)
    {
        Canvas->ClipX = clipX;
        Canvas->ClipY = clipY;
        Canvas->SizeX = sizeX;
        Canvas->SizeY = sizeY;
    }
}

FVector* __fastcall AMarvelHUD_ProjectFromGameToScreen(AMarvelHUD* hud, FVector* result, FVector* worldPosition)
{
    g_AMarvelHUD_ProjectFromGameToScreenOriginal(hud, result, worldPosition);

    // s_updatingScreenEdgeEntityPointers prevents position translation from being applied when
    // ProjectFromGameToScreen is called in cases where translation is already applied.
    if (s_updatingScreenEdgeEntityPointers && hud->SizeY > kMaxUIHeight)
    {
        float factor = hud->SizeY / kMaxUIHeight;
        result->X /= factor;
        result->Y /= factor;
    }

    return result;
}

void __fastcall AMarvelHUD_UpdateScreenEdgeEntityPointers(AMarvelHUD* hud)
{
    s_updatingScreenEdgeEntityPointers = true;

    g_AMarvelHUD_UpdateScreenEdgeEntityPointersOriginal(hud);

    s_updatingScreenEdgeEntityPointers = false;
}

void __fastcall UMarvelGFxFloatingNumberComp_OnUpdateScreenPosition(UMarvelGFxFloatingNumberComp* floatingNumberComp, UCanvas* Canvas, float RenderDelta)
{
    float fontScale = floatingNumberComp->m_defaultFontScale;
    floatingNumberComp->m_defaultFontScale = fontScale / s_currentScaleformViewportScale;

    g_UMarvelGFxFloatingNumberComp_OnUpdateScreenPositionOriginal(floatingNumberComp, Canvas, RenderDelta);

    floatingNumberComp->m_defaultFontScale = fontScale;
}

FVector2D* __fastcall UGameViewportClient_GetMousePosition(UGameViewportClient* gameViewportClient, FVector2D* result)
{
    g_UGameViewportClient_GetMousePositionOriginal(gameViewportClient, result);

    // Translate mouse position down to 1080p if we are currently doing UI upscaling.
    // This fixes input for CEF panels, like the MTX store home tab.
    FVector2D viewportSize{};
    g_UGameViewportClient_GetViewportSizeOriginal(gameViewportClient, &viewportSize);

    if (viewportSize.Y > kMaxUIHeight)
    {
        float factor = viewportSize.Y / kMaxUIHeight;
        result->X /= factor;
        result->Y /= factor;
    }

    return result;
}

void __fastcall UGameViewportClient_GetViewportSize(UGameViewportClient* gameViewportClient, FVector2D* result)
{
    g_UGameViewportClient_GetViewportSizeOriginal(gameViewportClient, result);

    // UI layout scripts call UGameViewportClient::GetViewportSize() to get boundaries for positioning panels/widgets.
    // Here we cap vertical resolution at 1080p to limit UI to a box in the middle of the screen that will get scaled
    // up in Scaleform::GFx::MovieImpl::SetViewport() if necessary.
    FVector2D& viewportSize = *result;

    if (viewportSize.Y > kMaxUIHeight)
    {
        float factor = viewportSize.Y / kMaxUIHeight;
        viewportSize.X /= factor;
        viewportSize.Y = kMaxUIHeight;
    }
}

void __fastcall Scaleform_GFx_MovieImpl_SetViewport(Scaleform::GFx::MovieImpl* movieImpl, Scaleform::GFx::Viewport* viewport)
{
    // Scale the viewport to make the UI bigger (which was previously placed in the middle of the screen by UGameViewportClient_GetViewportSize()).
    if (viewport->BufferHeight > kMaxUIHeight)
        viewport->Scale = kMaxUIHeight / viewport->BufferHeight;

    s_currentScaleformViewportScale = viewport->Scale;

    g_Scaleform_GFx_MovieImpl_SetViewportOriginal(movieImpl, viewport);
}

}  // Jarvis::UnrealWrapper
