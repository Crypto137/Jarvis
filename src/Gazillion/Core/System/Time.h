#pragma once

#include <cstdint>

namespace Gazillion
{

template <typename T>
struct Time
{
    void** __vftable;
    int64_t m_microseconds;
};

struct TimeSpan : Time<TimeSpan>
{
};

struct DateTime : Time<DateTime>
{
};

struct CoreGameTime : Time<CoreGameTime>
{
};

struct FixedQuantumGameTime : CoreGameTime
{
    TimeSpan m_quantum;
};

}  // namespace Gazillion
