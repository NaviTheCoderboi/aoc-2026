#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <string_view>
#include <vector>

#include "common.hpp"

int part1(const std::vector<std::string_view>& lines) {
    std::string_view seed = lines[0].substr(6);
    auto passwordStart = toNumber<std::uint32_t>(lines[1].substr(16));
    auto passwordLength = toNumber<std::uint32_t>(lines[2].substr(17));

    std::string out(seed);

    std::uint32_t N = 1;
    while (out.size() < passwordStart + passwordLength - 1) {
        std::string strs = out.substr(N - 1, N);

        std::ranges::reverse(strs);

        out.append(strs);
        N++;
    }

    auto password = out.substr(passwordStart - 1, passwordLength);
    std::printf("%s\n", password.data());

    return 0;
}