#include "Hooks/HookUtils.h"

#include "windows.h"

namespace Jarvis::HookUtils
{

void* GetPointer(uint64_t rva)
{
    if (!rva)
        return nullptr;

    static uint8_t* base = reinterpret_cast<uint8_t*>(GetModuleHandleW(nullptr));
    return reinterpret_cast<void*>(base + rva);
}

bool Read(const void* target, void* out, size_t size)
{
    SIZE_T bytesRead = 0;

    if (!ReadProcessMemory(GetCurrentProcess(), target, out, size, &bytesRead))
        return false;

    return bytesRead == size;
}

void Patch(void** target, void* hook, void** original)
{
    if (!target)
        return;

    DWORD oldProtection = 0;

    if (!VirtualProtect(target, sizeof(void*), PAGE_READWRITE, &oldProtection))
        return;

    if (original)
        *original = *target;

    InterlockedExchangePointer(reinterpret_cast<PVOID volatile*>(target), hook);

    VirtualProtect(target, sizeof(void*), oldProtection, &oldProtection);
}

}  // namespace Jarvis::HookUtils
