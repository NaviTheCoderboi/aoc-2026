#include <array>
#include <cstdint>
#include <cstdio>
#include <string_view>
#include <vector>

// took help from others for this part, fk harder than part 1 which was baby
// steps

namespace {

namespace Dir {
constexpr std::uint8_t UP = 0b0001;
constexpr std::uint8_t RIGHT = 0b0010;
constexpr std::uint8_t DOWN = 0b0100;
constexpr std::uint8_t LEFT = 0b1000;
}  // namespace Dir

constexpr std::array<char, 6> shapes = {'|', '-', 'F', '7', 'L', 'J'};

constexpr std::array<std::uint8_t, 6> shapeMasks = {
    Dir::UP | Dir::DOWN,   Dir::RIGHT | Dir::LEFT, Dir::RIGHT | Dir::DOWN,
    Dir::DOWN | Dir::LEFT, Dir::UP | Dir::RIGHT,   Dir::UP | Dir::LEFT};

constexpr std::array<std::uint8_t, 4> directions = {Dir::UP, Dir::RIGHT,
                                                    Dir::DOWN, Dir::LEFT};

constexpr std::array<std::uint8_t, 4> opposites = {Dir::DOWN, Dir::LEFT,
                                                   Dir::UP, Dir::RIGHT};

constexpr std::array<int, 4> dy = {-1, 0, 1, 0};
constexpr std::array<int, 4> dx = {0, 1, 0, -1};

std::uint8_t mask(char shape) {
    for (std::size_t i = 0; i < shapes.size(); ++i)
        if (shapes[i] == shape) return shapeMasks[i];

    return 0;
}

constexpr int baseTime(char shape) {
    switch (shape) {
        case '|':
            return 2;
        case '-':
            return 3;
        case 'F':
            return 5;
        case '7':
            return 7;
        case 'L':
            return 11;
        case 'J':
            return 13;
        default:
            return 0;
    }
}

bool hasLink(char shape, std::uint8_t side) {
    return (mask(shape) & side) != 0;
}

}  // namespace

int part2(const std::vector<std::string_view>& lines) {
    const int height = static_cast<int>(lines.size());
    const int width = static_cast<int>(lines[0].size());
    const int cells = height * width;

    std::vector<std::uint8_t> initial(cells);
    int traceCount = 0;

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const char tile = lines[y][x];
            const int cell = y * width + x;

            if (tile == '#') continue;

            ++traceCount;
            initial[cell] = 0b111111;

            for (int s = 0; s < 6; ++s) {
                if (shapes[s] == tile) initial[cell] = 1u << s;
            }
        }
    }

    auto solve = [&](this auto&& self,
                     std::vector<std::uint8_t>& domains) -> bool {
        bool changed;

        do {
            changed = false;

            for (int y = 0; y < height; ++y) {
                for (int x = 0; x < width; ++x) {
                    const int cell = y * width + x;

                    if (!domains[cell]) continue;

                    std::uint8_t allowed = domains[cell];

                    for (int d = 0; d < 4; ++d) {
                        const int ny = y + dy[d], nx = x + dx[d];
                        std::uint8_t neighbor = 0;

                        if (ny >= 0 && ny < height && nx >= 0 && nx < width)
                            neighbor = domains[ny * width + nx];

                        unsigned supported = 0;
                        for (int s = 0; s < 6; ++s) {
                            if (!(allowed & (1u << s))) continue;

                            const bool connects =
                                hasLink(shapes[s], directions[d]);

                            if (!neighbor) {
                                if (!connects) supported |= 1u << s;

                                continue;
                            }

                            for (int t = 0; t < 6; ++t) {
                                if ((neighbor & (1u << t)) &&
                                    connects ==
                                        hasLink(shapes[t], opposites[d])) {
                                    supported |= 1u << s;

                                    break;
                                }
                            }
                        }

                        if (supported != allowed) {
                            allowed = supported;
                            changed = true;
                        }
                    }

                    if (!allowed) return false;

                    domains[cell] = allowed;
                }
            }
        } while (changed);

        std::vector<char> seen(cells, false);

        for (int start = 0; start < cells; ++start) {
            if (!domains[start] || seen[start]) continue;

            std::vector<int> component{start};
            seen[start] = true;

            bool closed = true;
            for (std::size_t i = 0; i < component.size(); ++i) {
                const int cell = component[i], y = cell / width,
                          x = cell % width;

                for (int d = 0; d < 4; ++d) {
                    bool any = false, all = true;
                    for (int s = 0; s < 6; ++s) {
                        if (!(domains[cell] & (1u << s))) continue;

                        if (hasLink(shapes[s], directions[d]))
                            any = true;
                        else
                            all = false;
                    }

                    if (!all) {
                        if (any) closed = false;

                        continue;
                    }

                    const int ny = y + dy[d], nx = x + dx[d];
                    if (ny < 0 || ny >= height || nx < 0 || nx >= width)
                        return false;

                    const int next = ny * width + nx;

                    if (!domains[next]) return false;

                    bool neighborAlways = true;
                    for (int s = 0; s < 6; ++s)
                        if ((domains[next] & (1u << s)) &&
                            !hasLink(shapes[s], opposites[d]))
                            neighborAlways = false;

                    if (!neighborAlways) closed = false;

                    if (!seen[next]) {
                        seen[next] = true;
                        component.push_back(next);
                    }
                }
            }

            if (closed && static_cast<int>(component.size()) != traceCount)
                return false;
        }

        int branch = -1;
        for (int i = 0; i < cells; ++i) {
            if (domains[i] && (domains[i] & (domains[i] - 1)) &&
                (branch < 0 || __builtin_popcount(domains[i]) <
                                   __builtin_popcount(domains[branch])))
                branch = i;
        }

        if (branch < 0) return true;

        for (int s = 0; s < 6; ++s) {
            if (!(domains[branch] & (1u << s))) continue;

            auto attempt = domains;
            attempt[branch] = 1u << s;

            if (self(attempt)) {
                domains = std::move(attempt);

                return true;
            }
        }

        return false;
    };

    solve(initial);
    std::uint64_t total = 0;

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const std::uint8_t domain = initial[y * width + x];

            if (!domain) continue;

            for (int s = 0; s < 6; ++s)
                if (domain == (1u << s))
                    total += baseTime(shapes[s]) * (1 + y + 1000 * x);
        }
    }

    std::printf("%llu\n", (unsigned long long)total);

    return 0;
}
