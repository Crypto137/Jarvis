#pragma once

#include <cstdint>

namespace Jarvis::Hashing
{

// Calculates CRC32 for an in-memory buffer.
uint32_t Crc32(const uint8_t* buffer, size_t len);

// Calculates CRC32 for a file on the disk.
uint32_t Crc32File(const char* filename);

}  // namespace Jarvis::Hashing
