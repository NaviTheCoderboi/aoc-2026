#include <cctype>
#include <cstdint>
#include <cstdio>
#include <string_view>
#include <vector>

struct Opr {
    std::uint64_t a;
    std::uint64_t b;

    enum class Kind { Apd, Mul, Div, Rep, Oct, Bks } kind;

    static std::uint64_t apply(Opr opr, std::uint64_t input);
};

extern Opr parseOpr(std::string_view token);

int part2(std::string_view line) {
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

    constexpr std::uint64_t MAX = 9999;

    bool visited[MAX + 1]{};
    visited[0] = true;
    std::vector<std::uint64_t> todo{0};

    std::uint64_t sum = 0;

    while (!todo.empty()) {
        const std::uint64_t value = todo.back();
        todo.pop_back();
        sum += value;

        for (const Opr& button : buttons) {
            const std::uint64_t result = Opr::apply(button, value);

            if (result > MAX) continue;

            if (visited[result]) continue;

            visited[result] = true;
            todo.push_back(result);
        }
    }

    std::printf("%lu\n", sum);

    return 0;
}
