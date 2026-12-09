#pragma once

#include <cstdint>

namespace Gazillion
{

struct Random
{
    uint64_t seed;
    uint64_t state;
};

}  // namespace Gazillion
