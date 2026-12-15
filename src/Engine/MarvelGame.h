#pragma once

// Contains Marvel Heroes specific Unreal Engine side structures.
// Generic Unreal Engine structures belong in UnrealEngine3.h.

struct UMarvelGFxFrontEnd_VideoSettings
{
    using GetOptionValues_ResolutionFn = void (__fastcall *)(UMarvelGFxFrontEnd_VideoSettings* videoSettings, void* result);
};
