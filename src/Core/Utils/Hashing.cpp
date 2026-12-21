#include "Core/Utils/Hashing.h"

#include <array>
#include <fstream>

namespace Jarvis::Hashing
{

namespace
{

constexpr std::array<uint32_t, 256> GenerateCrc32Table()
{
    std::array<uint32_t, 256> table{};

    for (uint32_t i = 0; i < 256; ++i)
    {
        uint32_t crc = i;

        for (int j = 0; j < 8; ++j)
        {
            if (crc & 1)
                crc = (crc >> 1) ^ 0xEDB88320;
            else
                crc >>= 1;
        }

        table[i] = crc;
    }

    return table;
}

constexpr std::array<uint32_t, 256> Crc32Table = GenerateCrc32Table();

void UpdateCrc32(uint32_t& crc, const uint8_t* data, size_t len)
{
    for (size_t i = 0; i < len; ++i)
    {
        uint8_t index = (crc ^ data[i]) & 0xFF;
        crc = (crc >> 8) ^ Crc32Table[index];
    }
}

}  // namespace

uint32_t Crc32(const uint8_t* buffer, size_t len)
{
    uint32_t crc = 0xFFFFFFFF;

    UpdateCrc32(crc, buffer, len);

    crc ^= 0xFFFFFFFF;

    return crc;
}

uint32_t Crc32File(const char* filename)
{
    std::ifstream file(filename, std::ios::binary);

    if (!file)
        return 0;

    uint32_t crc = 0xFFFFFFFF;
    char buffer[8192];

    while (file)
    {
        file.read(buffer, sizeof(buffer));
        std::streamsize count = file.gcount();

        if (count <= 0)
            break;

        UpdateCrc32(crc, reinterpret_cast<uint8_t*>(buffer), count);
    }

    crc ^= 0xFFFFFFFF;

    return crc;
}

uint32_t Djb2(const char* str)
{
    uint32_t hash = 5381;
    unsigned char c;

    while ((c = *str++) != 0)
        hash = (hash << 5) + hash + c;

    return hash;
}

}  // namespace Jarvis::Hashing
