#pragma once

#include <cstdint>

#include <MinHook.h>

namespace Jarvis::HookUtils
{

void* GetPointer(uint64_t rva);

bool Read(const void* target, void* out, size_t size);

void Patch(void** target, void* hook, void** original);

// Typed sugar templates
template <typename T>
inline T* GetPointer(uint64_t rva)
{
    return static_cast<T*>(GetPointer(rva));
}

template <typename T>
inline void Patch(void** target, T* hook, T** original)
{
    Patch(target, hook, reinterpret_cast<void**>(original));
}

template <typename T>
inline bool CreateDetour(void* target, T* detour, T** original)
{
    return MH_CreateHook(target, detour, reinterpret_cast<void**>(original)) == MH_OK;
}

}  // namespace Jarvis::HookUtils
