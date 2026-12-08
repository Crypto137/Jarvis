#pragma once

#include <cstdint>

namespace Jarvis::HookUtils
{

void* GetPointer(uint64_t fileOffset);

bool Read(const void* address, void* out, size_t size);

void Patch(void** slot, void* hook, void** original);

// Typed sugar templates
template <typename T>
inline T* GetPointer(uint64_t fileOffset)
{
    return static_cast<T*>(GetPointer(fileOffset));
}

template <typename T>
inline void Patch(void** slot, T* hook, T** original)
{
    Patch(slot, hook, reinterpret_cast<void**>(original));
}

}  // namespace Jarvis::HookUtils
