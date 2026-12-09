#pragma once

#include <cstdint>

#include <MinHook.h>

namespace Jarvis::HookUtils
{

void* GetPointer(uint64_t fileOffset);

bool Read(const void* address, void* out, size_t size);

void Patch(void** target, void* hook, void** original);

// Typed sugar templates
template <typename T>
inline T* GetPointer(uint64_t fileOffset)
{
    return static_cast<T*>(GetPointer(fileOffset));
}

template <typename T>
inline void Patch(void** target, T* hook, T** original)
{
    Patch(target, hook, reinterpret_cast<void**>(original));
}

template <typename T>
inline void CreateDetour(void* target, T* detour, T** original)
{
    MH_CreateHook(target, detour, reinterpret_cast<void**>(original));
}

}  // namespace Jarvis::HookUtils
