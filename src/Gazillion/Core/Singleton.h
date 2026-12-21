#pragma once

#include <cstdint>

namespace Gazillion
{

struct SingletonBase
{
    void** __vftable;
    void* m_listNode;
    uint32_t m_sortOrder;
};

static_assert(sizeof(SingletonBase) == 24);

template <typename T, uint32_t kSortOrder = 0>
class Singleton : SingletonBase
{
};

}  // namespace Gazillion
