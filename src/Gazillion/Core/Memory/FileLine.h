#pragma once

namespace Gazillion
{

struct FileLine
{
    const char* m_file;
    unsigned int m_line;
};

static_assert(sizeof(FileLine) == 16);

}  // namespace Gazillion
