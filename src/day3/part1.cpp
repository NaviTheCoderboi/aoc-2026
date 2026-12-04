#include <cstdint>
#include <cstdio>
#include <string_view>
#include <vector>

inline bool isTree(const char c) { return c == '#'; }

int part1(const std::vector<std::string_view>& lines) {
    std::uint32_t sqCount = 0;

    for (std::size_t row = 0; row < lines.size(); ++row) {
        for (std::size_t col = 0; col < lines[row].size(); ++col) {
            char c = lines[row][col];

            if (!isTree(c)) continue;

            for (std::size_t side = 1; (side < lines[row].size() - col) &&
                                       (side < lines.size() - row);
                 ++side) {
                if (isTree(lines[row][col + side]) &&
                    isTree(lines[row + side][col]) &&
                    isTree(lines[row + side][col + side])) {
                    ++sqCount;
                }
            }
        }
    }

    std::printf("%u\n", sqCount);

    return 0;
}
