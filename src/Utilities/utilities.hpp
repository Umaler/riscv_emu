#ifndef UTILITIES_HPP
#define UTILITIES_HPP

#include <type_traits>

namespace rv_emu {

namespace util {

template <typename E>
constexpr auto to_underlying(E e) {
    return static_cast<std::underlying_type_t<E>>(e);
}

}

}

#endif // UTILITIES_HPP
