#pragma once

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

}  // Jarvis::PluginApiImpl
