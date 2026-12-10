#pragma once

namespace Jarvis::UnrealWrapper
{

using UMarvelGFxFrontEnd_GetResolutionOptionsFn = void(__fastcall*)(void*, void*);
inline UMarvelGFxFrontEnd_GetResolutionOptionsFn g_UMarvelGFxFrontEnd_GetResolutionOptionsOriginal = nullptr;

// UMarvelGFxFrontEnd_VideoSettings::GetOptionValues_Resolution
void __fastcall UMarvelGFxFrontEnd_GetResolutionOptions(void* videoSettings, void* result);

}  // Jarvis::UnrealWrapper
