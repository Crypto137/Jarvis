#pragma once

#include "Gazillion/Core/String/String.h"

namespace Gazillion
{

struct ConfigurationBase
{
    using ConfigurationString = String;

    void** __vftable;
    String m_name;
};

static_assert(sizeof(ConfigurationBase) == 80);

}  // namespace Gazillion
