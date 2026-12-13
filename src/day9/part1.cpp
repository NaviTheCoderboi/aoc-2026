#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <string_view>
#include <vector>

#include "common.hpp"

namespace Dir {

constexpr std::uint8_t NONE = 0b0000;
constexpr std::uint8_t UP = 0b0001;
constexpr std::uint8_t RIGHT = 0b0010;
constexpr std::uint8_t DOWN = 0b0100;
constexpr std::uint8_t LEFT = 0b1000;

};  // namespace Dir

constexpr std::uint8_t mask(char c) noexcept {
    switch (c) {
        case '|':
            return Dir::UP | Dir::DOWN;
        case '-':
            return Dir::LEFT | Dir::RIGHT;
        case 'F':
            return Dir::DOWN | Dir::RIGHT;
        case '7':
            return Dir::DOWN | Dir::LEFT;
        case 'L':
            return Dir::UP | Dir::RIGHT;
        case 'J':
            return Dir::UP | Dir::LEFT;
        default:
            return Dir::NONE;
    }
}

constexpr int baseTime(char c) noexcept {
    switch (c) {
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

constexpr std::uint8_t opposite(std::uint8_t d) noexcept {
    switch (d) {
        case Dir::UP:
            return Dir::DOWN;
        case Dir::DOWN:
            return Dir::UP;
        case Dir::LEFT:
            return Dir::RIGHT;
        case Dir::RIGHT:
            return Dir::LEFT;
        default:
            return Dir::NONE;
    }
}

int part1(const std::vector<std::string_view>& lines) {
    std::array<char, 6> shapes = {'|', '-', 'F', '7', 'L', 'J'};

    auto gridWidth = lines[0].size();
    auto gridHeight = lines.size();
    Matrix<char> grid(gridHeight, gridWidth);

    for (std::size_t y = 0; y < gridHeight; ++y) {
        for (std::size_t x = 0; x < gridWidth; ++x) {
            grid[y, x] = lines[y][x];
        }
    }

    using Analysis = std::pair<std::uint8_t, std::uint8_t>;
    auto analyse = [&](std::size_t y, std::size_t x) -> Analysis {
        std::uint8_t forbidden = 0b0000;
        std::uint8_t required = 0b0000;

        for (auto direction : {Dir::UP, Dir::RIGHT, Dir::DOWN, Dir::LEFT}) {
            std::size_t newY = y, newX = x;

            switch (direction) {
                case Dir::UP:
                    newY--;
                    break;
                case Dir::RIGHT:
                    newX++;
                    break;
                case Dir::DOWN:
                    newY++;
                    break;
                case Dir::LEFT:
                    newX--;
                    break;
                default:
                    break;
            }

            if (newY >= gridHeight || newY < 0 || newX >= gridWidth ||
                newX < 0) {
                forbidden |= direction;
                continue;
            }

            char neighbor = grid[newY, newX];
            if (neighbor == '#') {
                forbidden |= direction;
            } else if (neighbor != '.') {
                if ((mask(neighbor) & opposite(direction)) != Dir::NONE) {
                    required |= direction;
                } else {
                    forbidden |= direction;
                }
            }
        }

        return {forbidden, required};
    };

    auto fits = [&](std::size_t y, std::size_t x) {
        auto [forbidden, required] = analyse(y, x);
        std::vector<char> found;

        for (char shape : shapes) {
            auto m = mask(shape);

            if ((m & forbidden) == Dir::NONE && (m & required) == required) {
                found.push_back(shape);
            }
        };

        return found;
    };

    bool changed = true;
    while (changed) {
        changed = false;

        for (std::size_t y = 0; y < gridHeight; ++y) {
            for (std::size_t x = 0; x < gridWidth; ++x) {
                if (grid[y, x] == '.') {
                    auto shapes = fits(y, x);
                    if (shapes.size() == 1) {
                        grid[y, x] = shapes[0];
                        changed = true;
                    }
                }
            }
        }
    };

    std::uint64_t totalTime = 0;

    for (std::size_t y = 0; y < gridHeight; ++y) {
        for (std::size_t x = 0; x < gridWidth; ++x) {
            if (std::find(shapes.begin(), shapes.end(), grid[y, x]) !=
                shapes.end()) {
                totalTime += baseTime(grid[y, x]) * (1 + y + 1000 * x);
            }
        }
    }

    std::printf("%lu\n", totalTime);

    return 0;
}