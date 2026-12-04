#include <cstdint>
#include <cstdio>
#include <string_view>
#include <vector>

struct Vec2 {
    int x = 0;
    int y = 0;
};

constexpr Vec2 operator+(const Vec2& lhs, const Vec2& rhs) {
    return {lhs.x + rhs.x, lhs.y + rhs.y};
}

constexpr Vec2 rotate90(const Vec2& v) { return {-v.y, v.x}; }

inline bool isTree(const char c) { return c == '#'; }

inline bool isInside(const Vec2& v, int width, int height) {
    return v.x >= 0 && v.x < width && v.y >= 0 && v.y < height;
}

int part2(const std::vector<std::string_view>& lines) {
    std::uint32_t sqCount = 0;

    const int height = static_cast<int>(lines.size());
    const int width = static_cast<int>(lines[0].size());
    const int maxStep = std::min(width, height) - 1;

    for (std::size_t row = 0; row < lines.size(); ++row) {
        for (std::size_t col = 0; col < lines[row].size(); ++col) {
            char c = lines[row][col];

            if (!isTree(c)) continue;

            Vec2 a{static_cast<int>(col), static_cast<int>(row)};

            for (int rightStep = 1; rightStep <= maxStep; ++rightStep) {
                for (int downStep = 0; downStep <= maxStep; ++downStep) {
                    Vec2 walk{rightStep, downStep};
                    Vec2 turn = rotate90(walk);

                    Vec2 b = a + walk;
                    Vec2 c = b + turn;
                    Vec2 d = a + turn;

                    if (!isInside(b, width, height) ||
                        !isInside(c, width, height) ||
                        !isInside(d, width, height)) {
                        continue;
                    }

                    if (isTree(lines[b.y][b.x]) && isTree(lines[c.y][c.x]) &&
                        isTree(lines[d.y][d.x])) {
                        ++sqCount;
                    }
                }
            }
        }
    }

    std::printf("%u\n", sqCount);

    return 0;
}