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

}  // namespace Gazillion
