#pragma once

#include <cstdint>
#include <vector>

namespace Jarvis::DataValidation
{

// Hashes pak files currently loaded in the PakFileSystem.
void RefreshPakHashes();

// Retrieves the previously calculated hashes for pak files currently loaded in the PakFileSystem.
const std::vector<uint32_t>& GetPakHashes();

}  // namepsace Jarvis::DataValidation
