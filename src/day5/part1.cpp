#include <cstdint>
#include <cstdio>
#include <numeric>
#include <set>
#include <string_view>
#include <vector>

#include "common.hpp"

struct Opr {
    std::uint64_t a;
    std::uint64_t b;

    enum class Kind { Apd, Mul, Div, Rep, Oct, Bks } kind;

    static std::uint64_t apply(Opr opr, std::uint64_t input) {
        switch (opr.kind) {
            case Kind::Apd:
                return input * opr.b + opr.a;
            case Kind::Mul:
                return input * opr.a;
            case Kind::Div:
                return input / opr.a;
            case Kind::Oct:
                return decimalToOctal(input);
            case Kind::Bks:
                return input / 10;
            case Kind::Rep:
                if (input == 0 && opr.a == 0) {
                    return opr.b;
                }

                std::uint64_t result = 0;

                std::uint64_t place = 1;
                while (input > 0) {
                    std::uint64_t digit = input % 10;
                    if (digit == opr.a) {
                        digit = opr.b;
                    }

                    result += digit * place;
                    place *= 10;
                    input /= 10;
                }

                return result;
        }

        std::fprintf(stderr, "Error: Unknown operation kind\n");
        std::exit(EXIT_FAILURE);
    }
};

Opr parseOpr(std::string_view token) {
    token.remove_prefix(1);
    token.remove_suffix(1);

    if (token == "oct") return {0, 0, Opr::Kind::Oct};
    if (token == "bksp") return {0, 0, Opr::Kind::Bks};

    if (auto p = token.find("->"); p != std::string_view::npos) {
        return {toNumber<std::uint64_t>(token.substr(0, p)),
                toNumber<std::uint64_t>(token.substr(p + 2)), Opr::Kind::Rep};
    }

    if (token.front() == '*') {
        return {toNumber<std::uint64_t>(token.substr(1)), 0, Opr::Kind::Mul};
    }

    if (token.front() == '/') {
        return {toNumber<std::uint64_t>(token.substr(1)), 0, Opr::Kind::Div};
    }

    std::uint32_t mult = 1;
    for (std::size_t i = 0; i < token.size(); ++i) mult *= 10;

    return {toNumber<std::uint64_t>(token), mult, Opr::Kind::Apd};
}

int part1(std::string_view line) {
    std::vector<Opr> buttons;
    std::size_t i = 0;

    while (i < line.size()) {
        while (i < line.size() &&
               std::isspace(static_cast<unsigned char>(line[i])))
            ++i;

        std::size_t j = i;
        while (i < line.size() &&
               !std::isspace(static_cast<unsigned char>(line[i])))
            ++i;

        if (i > j) buttons.push_back(parseOpr(line.substr(j, i - j)));
    };

    std::set<std::uint64_t> seen{0};
    std::set<std::uint64_t> current{0};

    for (std::uint8_t press = 0; press < 3; ++press) {
        std::set<std::uint64_t> next;

        for (std::uint64_t value : current) {
            for (const Opr& button : buttons) {
                next.insert(Opr::apply(button, value));
            }
        }

        seen.insert(next.begin(), next.end());
        current = std::move(next);
    }

    std::printf("%lu\n",
                std::accumulate(seen.begin(), seen.end(), std::uint64_t(0)));

    return 0;
}
