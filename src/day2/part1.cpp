#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <string_view>

int part1(std::string_view line) {
    char table[256];
    std::fill_n(table, 256, -1);
    table['r'] = 0, table['o'] = 1, table['y'] = 2, table['g'] = 3,
    table['b'] = 4, table['v'] = 5;

    std::uint64_t distance = 0;
    int current = 0;

    for (std::size_t i = 0; i < line.size(); ++i) {
        if (table[static_cast<unsigned char>(line[i])] == -1) continue;

        distance +=
            ((table[static_cast<unsigned char>(line[i])] - current + 5) % 6) +
            1;
        current = table[static_cast<unsigned char>(line[i])];
    }

    std::printf("%lu\n", distance);

    return 0;
}
