#pragma once

namespace Gazillion
{

struct AuthTicket
{
#if GAME_VERSION >= 53
    char data[224];
#else
    char data[200];
#endif
};

#if GAME_VERSION >= 53
static_assert(sizeof(AuthTicket) == 224);
#elif GAME_VERSION >= 48 && GAME_VERSION <= 52
static_assert(sizeof(AuthTicket) == 200);
#endif

}  // namespace Gazillion
