#pragma once

namespace Gazillion
{

// We reimplemented Gazillion's ContainsOption / GetOption functionality
// to make it easier to access command line args in a version agnostic way.

class CommandLineArgs
{
public:
    bool ContainsOption(const char* option) const;

    bool GetOption(const char* option, bool defaultValue) const;
    int GetOption(const char* option, int defaultValue) const;
    const char* GetOption(const char* option, const char* defaultValue) const;

private:
    static constexpr size_t kBufferSize = 8192;
    static constexpr size_t kMaxOptions = 128;

    bool find(const char* option, const char*& outValue) const;

    char m_buffer[kBufferSize];
    size_t m_bufferPosition;

    char* m_options[kMaxOptions];
    size_t m_numOptions;
};

static_assert(sizeof(CommandLineArgs) == 9232);

}  // namespace Gazillion
