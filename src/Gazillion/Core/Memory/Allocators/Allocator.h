#pragma once

namespace Gazillion
{

struct Allocator
{
    enum VTableSlot
    {
        eVTS_Destructor,
        eVTS_Allocate,
        eVTS_AllocateAligned,
        eVTS_Deallocate_size,
        eVTS_Deallocate,
        eVTS_DeallocateAligned_size,
        eVTS_DeallocateAligned,
        eVTS_Reallocate,
        eVTS_ReallocateAligned,
        eVTS_GetSize,
        eVTS_GetSizeAligned,
        eVTS_Trace,
        eVTS_DebugSetAllocationCountBreakpoint,
        eVTS_Validate,
        eVTS_SetThreadOwner,
        eVTS_GetAllocatorStateInfo,
    };

    void** __vftable;
    void* field8;
    void* field10;
    char m_name[32];
};

static_assert(sizeof(Allocator) == 56);

}  // namespace Gazillion
