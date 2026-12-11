#include <cstdint>
#include <cstdio>
#include <string_view>
#include <vector>

#include "common.hpp"

char letterAt(std::string_view seed, std::uint64_t p) {
    const std::uint64_t L0 = seed.size();

    while (p > L0) {
        std::uint64_t N = 1;
        while (L0 + N * (N + 1) / 2 < p) ++N;

        const std::uint64_t before = L0 + (N - 1) * N / 2;
        const std::uint64_t k = p - before;

        p = 2 * N - k;
    }

    return seed[p - 1];
}

int part2(const std::vector<std::string_view>& lines) {
    std::string_view seed = lines[0].substr(6);
    auto passwordStart =
        toNumber<std::uint64_t>(lines[1].substr(16)) + 100000000000000;
    auto passwordLength = toNumber<std::uint64_t>(lines[2].substr(17));

    std::string password;
    for (std::uint64_t i = 0; i < passwordLength; ++i) {
        password += letterAt(seed, passwordStart + i);
    }

    std::printf("%s\n", password.c_str());

    return 0;
}