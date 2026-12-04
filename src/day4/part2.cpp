#include <cstdint>
#include <cstdio>
#include <string>
#include <string_view>

int part2(std::string_view lines) {
    auto joint = std::string(lines);

    for (std::size_t i = 0; i < joint.size(); ++i) {
        if (joint[i] == '\n') {
            joint.erase(i, 1);
            --i;
        }
    }

    if (joint.empty()) {
        return 1;
    }

    std::uint32_t shortest = 0;

    for (std::size_t p = 1; p <= joint.size(); ++p) {
        std::string pattern(p, '?');
        bool found = true;

        for (std::size_t j = 0; j < joint.size() && found; ++j) {
            const char c = joint[j];
            if (c == '?') continue;

            char& slot = pattern[j % p];
            if (slot == '?') {
                slot = c;
            } else if (slot != c) {
                found = false;
            }
        }

        if (found) {
            shortest = static_cast<std::uint32_t>(p);
            break;
        }
    }

    std::printf("%u\n", shortest);

    return 0;
}
