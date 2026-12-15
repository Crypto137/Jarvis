#include "Hooks/UnrealWrapper.h"

#include "Gazillion/Core/Tracing/Tracing.h"

namespace Jarvis::UnrealWrapper
{

constexpr float kMaxUIHeight = 1080.0f;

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

    videoSettings->m_resolutionMax.x = 7680.0f;
    videoSettings->m_resolutionMax.y = 4320.0f;

    g_UMarvelGFxFrontEnd_VideoSettings_GetOptionValues_ResolutionOriginal(videoSettings, result);
}

void __fastcall UGameViewportClient_GetViewportSize(UGameViewportClient* gameViewportClient, FVector2D* result)
{
    g_UGameViewportClient_GetViewportSizeOriginal(gameViewportClient, result);

    // Limit layout to a vertical resolution of 1080.
    // At higher resolutions it means the UI is going to be placed in a 1080p box in the middle of the screen.
    // FIXME: This has various side effects, including breaking overhead bars and offscreen indicators.
    // Not sure yet what is the most appropriate way to handle these problems.
    float& x = result->x;
    float& y = result->y;

    if (y > kMaxUIHeight)
    {
        float factor = y / kMaxUIHeight;
        x /= factor;
        y = kMaxUIHeight;
    }
}

void __fastcall Scaleform_GFx_MovieImpl_SetViewport(Scaleform::GFx::MovieImpl* movieImpl, Scaleform::GFx::Viewport* viewport)
{
    // Scale the viewport to make the UI bigger (which was previously placed in the middle of the screen by UGameViewportClient_GetViewportSize()).
    if (viewport->BufferHeight > kMaxUIHeight)
        viewport->Scale = kMaxUIHeight / viewport->BufferHeight;

    g_Scaleform_GFx_MovieImpl_SetViewportOriginal(movieImpl, viewport);
}

}  // Jarvis::UnrealWrapper
