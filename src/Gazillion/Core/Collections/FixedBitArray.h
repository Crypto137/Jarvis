#pragma once

#include <cstdint>
#include <limits>
#include <type_traits>

namespace Gazillion
{

template <size_t kNumber, size_t kMult>
struct const_round_up_mult : std::integral_constant<size_t, ((kNumber + kMult - 1) / kMult) * kMult>
{
};

template <size_t kMaxBits, typename T = uint64_t>
struct fixed_bitarray
{
    static constexpr size_t kBitsPerWord = std::numeric_limits<T>::digits;
    static constexpr size_t kArrayLength = const_round_up_mult<kMaxBits, kBitsPerWord>::value / kBitsPerWord;

    T m_data[kArrayLength];
};

}  // namespace Gazillion
