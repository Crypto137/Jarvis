#pragma once

namespace Gazillion
{

struct NetMessageLiveTuningUpdate
{
    char data[48];
};

static_assert(sizeof(NetMessageLiveTuningUpdate) == 48);

}  // namespace Gazillion
