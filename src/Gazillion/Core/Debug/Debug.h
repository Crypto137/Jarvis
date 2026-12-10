#pragma once

namespace Gazillion
{

struct IDebugPolicy
{
    enum VTableSlot
    {
        eVTS_Destructor,
        eVTS_OnVerifyFailShouldFire,
        eVTS_OnAssertFailShouldAssert,
    };

    void** __vftable;
};

struct ConfigurableDebugPolicy : IDebugPolicy
{
    bool m_onVerifyFailShouldFire;
    bool m_onAssertFailShouldAssert;
};

static_assert(sizeof(ConfigurableDebugPolicy) == 16);

}  // namespace Gazillion
