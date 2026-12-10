#pragma once

namespace Gazillion
{

struct LiveTuningData
{
    char data[720]; // 1.48.0.1712
};

#if GAME_VERSION == 48
static_assert(sizeof(LiveTuningData) == 720);
#endif

}  // namespace Gazillion
