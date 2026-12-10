#pragma once

#include "Gazillion/Core/Memory/FileLine.h"
#include "Gazillion/Core/Memory/Allocators/Allocator.h"

namespace Gazillion
{

template <typename T>
struct AllocatorSTL
{
    Allocator* m_allocator;
    FileLine m_fileLine;
};

static_assert(sizeof(AllocatorSTL<char>) == 24);

}  // namespace Gazillion
