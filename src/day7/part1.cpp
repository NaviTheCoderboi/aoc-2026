#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "common.hpp"

// took help from others for this part, was very hard

struct Eq {
    std::vector<std::pair<int, double>> terms;
    double rx = 0, ry = 0;
};

void pair2(std::string_view s, double& x, double& y) {
    auto c = s.find(',');

    auto a = s.substr(0, c);
    auto b = s.substr(c + 1);

    if (a.starts_with("+")) a.remove_prefix(1);
    if (b.starts_with("+")) b.remove_prefix(1);

    x = toNumber<double>(a);
    y = toNumber<double>(b);
}

int part1(const std::vector<std::string_view>& lines) {
    std::unordered_map<std::string, int> ids;
    auto id = [&](std::string_view s) {
        return ids.try_emplace(std::string(s), (int)ids.size()).first->second;
    };

    std::vector<Eq> eqs;
    for (std::string_view line : lines) {
        if (line.empty()) continue;

        auto sp = line.find(" is ");
        int n = id(line.substr(0, sp));
        std::string_view rest = line.substr(sp + 4);
        Eq e;

        if (rest.starts_with("at ")) {
            e.terms = {{n, 1}};

            pair2(rest.substr(3), e.rx, e.ry);
        } else if (rest.starts_with("between ")) {
            rest.remove_prefix(8);

            auto p = rest.find(" and ");

            int a = id(rest.substr(0, p));
            int b = id(rest.substr(p + 5));

            e.terms = {{n, 2}, {a, -1}, {b, -1}};
        } else {
            auto p = rest.find(" from ");

            pair2(rest.substr(0, p), e.rx, e.ry);

            int b = id(rest.substr(p + 6));
            e.terms = {{n, 1}, {b, -1}};
        }

        eqs.push_back(std::move(e));
    }

    const std::size_t vars = ids.size();
    const std::size_t eqCount = eqs.size();
    const std::size_t width = vars + 2;

    Matrix<double> M(eqCount, width, 0.0);
    for (std::size_t r = 0; r < eqCount; ++r) {
        for (auto [v, c] : eqs[r].terms) M[r, v] += c;

        M[r, vars] = eqs[r].rx;
        M[r, vars + 1] = eqs[r].ry;
    }

    std::vector<int> pivotRow(vars, -1);
    std::size_t row = 0;

    for (std::size_t col = 0; col < vars && row < eqCount; ++col) {
        std::size_t best = row;

        for (std::size_t r = row; r < eqCount; ++r)
            if (std::fabs(M[r, col]) > std::fabs(M[best, col])) best = r;

        if (std::fabs(M[best, col]) < 1e-9) continue;

        if (best != row) {
            std::ranges::swap_ranges(M.row(row), M.row(best));
        }

        const double inv = 1.0 / M[row, col];
        for (double& v : M.row(row)) v *= inv;

        for (std::size_t r = 0; r < eqCount; ++r) {
            if (r == row) continue;

            const double f = M[r, col];

            if (std::fabs(f) < 1e-12) continue;

            for (std::size_t c = col; c < width; ++c) M[r, c] -= f * M[row, c];
        }

        pivotRow[col] = static_cast<int>(row++);
    }

    auto it = ids.find("SHOVEL");
    if (it == ids.end() || pivotRow[it->second] < 0) {
        std::printf("SHOVEL is not determined\n");
        return 1;
    }

    std::size_t xr = pivotRow[it->second];
    for (std::size_t c = 0; c < vars; ++c) {
        if (c != static_cast<std::size_t>(it->second) &&
            std::fabs(M[xr, c]) > 1e-9) {
            return 1;
        }
    }

    std::printf("%lld,%lld\n", std::llround(M[xr, vars]),
                std::llround(M[xr, vars + 1]));

    it = ids.find("X");
    if (it == ids.end() || pivotRow[it->second] < 0) {
        std::printf("X is not determined\n");
        return 1;
    }

    xr = pivotRow[it->second];
    for (std::size_t c = 0; c < vars; ++c) {
        if (c != static_cast<std::size_t>(it->second) &&
            std::fabs(M[xr, c]) > 1e-9) {
            return 1;
        }
    }

    std::printf("%lld,%lld\n", std::llround(M[xr, vars]),
                std::llround(M[xr, vars + 1]));

    return 0;
}