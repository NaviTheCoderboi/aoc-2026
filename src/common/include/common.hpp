#ifndef AOC_COMMON_HPP
#define AOC_COMMON_HPP

#include <charconv>
#include <span>
#include <string_view>
#include <system_error>
#include <vector>

template <typename T>
class Matrix {
    std::vector<T> data;
    std::size_t rows, cols;

   public:
    Matrix(std::size_t r, std::size_t c, const T& init = T{})
        : rows(r), cols(c), data(r * c, init) {}

    T& operator[](std::size_t row, std::size_t col) {
        return data[row * cols + col];
    }

    const T& operator[](std::size_t row, std::size_t col) const {
        return data[row * cols + col];
    }

    std::span<T> row(std::size_t r) { return {data.data() + (r * cols), cols}; }

    std::span<const T> row(std::size_t r) const {
        return {data.data() + (r * cols), cols};
    }

    std::size_t numRows() const { return rows; }
    std::size_t numCols() const { return cols; }

    bool empty() const { return data.empty(); }
};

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