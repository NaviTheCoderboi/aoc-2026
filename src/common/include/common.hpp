#ifndef AOC_COMMON_HPP
#define AOC_COMMON_HPP

#include <charconv>
#include <iostream>
#include <span>
#include <string_view>
#include <system_error>
#include <vector>

template <typename T>
class Matrix {
    std::vector<T> data;
    std::size_t height, width;

   public:
    Matrix(std::size_t height, std::size_t width, const T& init = T{})
        : data(height * width, init), height(height), width(width) {}

    T& operator[](std::size_t y, std::size_t x) { return data[y * width + x]; }

    const T& operator[](std::size_t y, std::size_t x) const {
        return data[y * width + x];
    }

    std::span<T> row(std::size_t y) {
        return {data.data() + (y * width), width};
    }

    std::span<const T> row(std::size_t y) const {
        return {data.data() + (y * width), width};
    }

    std::size_t numRows() const { return height; }
    std::size_t numCols() const { return width; }

    bool empty() const { return data.empty(); }
};

template <typename T>
void printMatrix(const Matrix<T>& m, std::ostream& os = std::cout) {
    const std::size_t rows = m.numRows();
    const std::size_t cols = m.numCols();

    std::vector<std::string> cells;
    cells.reserve(rows * cols);
    std::vector<std::size_t> widths(cols, 0);

    for (std::size_t y = 0; y < rows; ++y) {
        for (std::size_t x = 0; x < cols; ++x) {
            cells.push_back(std::format("{}", m[y, x]));

            widths[x] = std::max(widths[x], cells.back().size());
        }
    }

    for (std::size_t y = 0; y < rows; ++y) {
        for (std::size_t x = 0; x < cols; ++x) {
            if (x != 0) os << ' ';

            os << std::format("{:>{}}", cells[y * cols + x], widths[x]);
        }

        os << '\n';
    }
}

template <typename T>
T toNumber(std::string_view str) {
    T result{};

    auto [ptr, ec] =
        std::from_chars(str.data(), str.data() + str.size(), result);

    if (ec == std::errc() && ptr == str.data() + str.size()) {
        return result;
    } else if (ec == std::errc::result_out_of_range) {
        std::fprintf(stderr,
                     "Error: Value exceeds the limit for the specified type\n");
    } else {
        std::fprintf(stderr, "Error: Invalid input string\n");
    }

    std::exit(EXIT_FAILURE);
}

template <typename T>
T decimalToOctal(T decimal) {
    T octal = 0;
    T place = 1;

    while (decimal > 0) {
        T digit = decimal % 8;
        octal += digit * place;
        place *= 10;
        decimal /= 8;
    }

    return octal;
}

#endif  // AOC_COMMON_HPP