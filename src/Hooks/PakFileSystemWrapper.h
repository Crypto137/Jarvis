#pragma once

#include "Gazillion/Core/IO/Pakfile.h"

namespace Jarvis::PakFileSystemWrapper
{

inline const char* g_PatchPakFileName = nullptr;

inline Gazillion::PakFileSystem::ConfigureFn g_PakFileSystem_Configure = nullptr;
inline Gazillion::PakFileSystem::GetModTimeFn g_PakFileSystem_GetModTime = nullptr;
inline Gazillion::PakFileSystem::LoadFromPakFn g_PakFileSystem_LoadFromPak = nullptr;

bool __fastcall PakFileSystem_Configure(Gazillion::PakFileSystem* pakFileSystem, Gazillion::Vector<Gazillion::PakFileConfigurationSetting*>& settings, bool maxLoad);

void* __fastcall PakFileSystem_LoadFromPak(Gazillion::PakFileSystem* pakFileSystem, Gazillion::String* fname, uint8_t flags, int pakId);

}  // namespace Jarvis::PakFileSystemWrapper
