#ifndef AOC_COMMON_HPP
#define AOC_COMMON_HPP

#include <charconv>
#include <string_view>
#include <system_error>

template <typename T>
T toNumber(std::string_view str) {
    T result{};

    auto [ptr, ec] =
        std::from_chars(str.data(), str.data() + str.size(), result);

    if (ec == std::errc() && ptr == str.data() + str.size()) {
        return result;
    } else if (ec == std::errc::result_out_of_range) {
        std::fprintf(stderr,
                     "Error: Value exceeds the limit for the specified type\n");
    } else {
        std::fprintf(stderr, "Error: Invalid input string\n");
    }

    std::exit(EXIT_FAILURE);
}

#endif  // AOC_COMMON_HPP