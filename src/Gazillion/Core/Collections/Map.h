#pragma once

#include "Gazillion/Core/Memory/Allocators/STL/AllocatorSTL.h"

namespace Gazillion
{

template <typename TKey, typename TValue>
struct Map
{
    void* head;
    __int64 size;
    AllocatorSTL<char> allocator;
};

static_assert(sizeof(Map<int, int>) == 40);

}  // namespace Gazillion
