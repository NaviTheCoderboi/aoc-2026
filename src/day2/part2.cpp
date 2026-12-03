#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <string_view>

int part2(std::string_view line) {
    char table[256];
    std::fill_n(table, 256, -1);
    table['r'] = 0, table['o'] = 1, table['y'] = 2, table['g'] = 3,
    table['b'] = 4, table['v'] = 5;

    std::uint64_t counts[6] = {0};
    std::uint64_t moves = 0;

    for (char c : line) {
        int color = table[static_cast<unsigned char>(c)];
        if (color == -1) continue;

        counts[color]++;
        moves++;
    }

    std::uint8_t current = 0;
    std::uint64_t distance = 0;

    for (std::uint32_t i = 0; i < moves; ++i) {
        for (int dist = 6; dist > 0; --dist) {
            int color = (current + dist) % 6;

            if (counts[color] > 0) {
                counts[color]--;

                distance += dist;
                current = color;

                break;
            }
        }
    }

    std::printf("%lu\n", distance);

    return 0;
}