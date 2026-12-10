#pragma once

#include "Gazillion/Core/Memory/Allocators/STL/AllocatorSTL.h"

namespace Gazillion
{

template <typename TKey, typename TValue>
struct HashMap
{
    AllocatorSTL<char> m_allocator;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    float m_maxLoadFactor;
    void* field50;
    void* field58;
};

static_assert(sizeof(HashMap<int, int>) == 96);

}  // namespace Gazillion
