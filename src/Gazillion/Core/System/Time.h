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

static_assert(sizeof(TimeSpan) == 16);

struct DateTime : Time<DateTime>
{
};

static_assert(sizeof(DateTime) == 16);

struct CoreGameTime : Time<CoreGameTime>
{
};

static_assert(sizeof(CoreGameTime) == 16);

struct FixedQuantumGameTime : CoreGameTime
{
    TimeSpan m_quantum;
};

static_assert(sizeof(FixedQuantumGameTime) == 32);

}  // namespace Gazillion
