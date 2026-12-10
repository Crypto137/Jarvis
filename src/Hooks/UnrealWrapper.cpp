#include "Hooks/UnrealWrapper.h"

#include "Gazillion/Core/Tracing/Tracing.h"

namespace Jarvis::UnrealWrapper
{

void UMarvelGFxFrontEnd_GetResolutionOptions(void* videoSettings, void* result)
{
    // The game clamps resolution options to the range from 1152x768 to 2560x1600.
    // We patch these values here in the video settings object here before they
    // get passed to the UI code.

#if GAME_VERSION == 48
    constexpr size_t ResolutionMinMaxOffset = 368;
#elif GAME_VERSION == 52
    constexpr size_t ResolutionMinMaxOffset = 628;
#elif GAME_VERSION == 53
    constexpr size_t ResolutionMinMaxOffset = 632;
#else
    // quick and dirty way to find offsets for unknown versions
    constexpr size_t ResolutionMinMaxOffset = 0;
    for (int i = 0; i < 512; ++i)
    {
        float value = static_cast<float*>(videoSettings)[i];
        Gazillion::Tracing::OutputToLog(TRACE_LEVEL_INFORMATION, "[Jarvis]", TRACE_FLAG_CORE, "[%d] = %f", i, value);
    }
    return;
#endif

    float* resolutionMinMax = reinterpret_cast<float*>(static_cast<char*>(videoSettings) + ResolutionMinMaxOffset);
    //resolutionMinMax[0] = 1152.0f;  // min x, default 1152
    //resolutionMinMax[1] = 768.0f;   // min y, default 768
    resolutionMinMax[2] = 7680.0f;    // max x, default 2560
    resolutionMinMax[3] = 4320.0f;    // max y, default 1600

    g_UMarvelGFxFrontEnd_GetResolutionOptionsOriginal(videoSettings, result);
}

}  // Jarvis::UnrealWrapper
