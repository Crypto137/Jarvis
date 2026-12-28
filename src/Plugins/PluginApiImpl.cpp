#include "Plugins/PluginApiImpl.h"

#include <MinHook.h>

#include "Hooks/HookUtils.h"

namespace Jarvis::PluginApiImpl
{

void* GetPointer(uint64_t rva)
{
    return HookUtils::GetPointer(rva);
}

bool Read(const void* target, void* out, size_t size)
{
    return HookUtils::Read(target, out, size);
}

bool CreateHook(void* target, void* detour, void** original)
{
    if (!s_isHookThread)
        return false;

    return MH_CreateHook(target, detour, original) == MH_OK;
}

bool RemoveHook(void* target)
{
    if (!s_isHookThread)
        return false;

    return MH_RemoveHook(target) == MH_OK;
}

bool QueueEnableHook(void* target)
{
    if (!s_isHookThread)
        return false;

    return MH_QueueEnableHook(target) == MH_OK;
}

bool QueueDisableHook(void* target)
{
    if (!s_isHookThread)
        return false;

    return MH_QueueDisableHook(target) == MH_OK;
}

bool ApplyQueued()
{
    if (!s_isHookThread)
        return false;

    return MH_ApplyQueued() == MH_OK;
}

}  // namespace Jarvis::PluginApiImpl
