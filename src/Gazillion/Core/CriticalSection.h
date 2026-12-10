#pragma once

namespace Gazillion
{

struct CriticalSection
{
    char data[40];
};

static_assert(sizeof(CriticalSection) == 40);

}  // namespace Gazillion
