#pragma once

#include <thread>

#include "Plugins/PluginApi.h"

namespace Jarvis::PluginApiImpl
{

void* GetPointer(uint64_t rva);
bool Read(const void* target, void* out, size_t size);

bool CreateHook(void* target, void* detour, void** original);
bool RemoveHook(void* target);
bool QueueEnableHook(void* target);
bool QueueDisableHook(void* target);
bool ApplyQueued();

inline PluginApi g_Instance =
{
    &GetPointer,
    &Read,
    &CreateHook,
    &RemoveHook,
    &QueueEnableHook,
    &QueueDisableHook,
    &ApplyQueued,
};

inline thread_local bool s_isHookThread = false;

class HookThreadScope
{
public:
    HookThreadScope()
    {
        m_prev = s_isHookThread;
        s_isHookThread = true;
    }

    ~HookThreadScope()
    {
        s_isHookThread = m_prev;
    }

    HookThreadScope(const HookThreadScope&) = delete;
    HookThreadScope& operator=(const HookThreadScope&) = delete;

private:
    bool m_prev;
};

}  // Jarvis::PluginApiImpl
