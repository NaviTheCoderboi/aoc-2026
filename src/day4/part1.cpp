#include <cstdint>
#include <cstdio>
#include <string>
#include <string_view>
#include <vector>

int part1(const std::vector<std::string_view>& lines) {
    std::uint32_t total = 0;

    for (const auto& line : lines) {
        if (line.empty()) continue;

        for (std::size_t p = 1; p <= line.size(); ++p) {
            std::string pattern(p, '?');
            bool found = true;

            for (std::size_t j = 0; j < line.size() && found; ++j) {
                const char c = line[j];
                if (c == '?') continue;

                char& slot = pattern[j % p];
                if (slot == '?') {
                    slot = c;
                } else if (slot != c) {
                    found = false;
                }
            }

            if (found) {
                total += p;
                break;
            }
        }
    }

    std::printf("%u\n", total);

    return 0;
}
