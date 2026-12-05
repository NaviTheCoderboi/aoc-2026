#include <cstdio>
#include <fstream>
#include <string>
#include <string_view>

// Day 5 - https://adventofcode.com/2026/day/5

int part1(std::string_view lines);
int part2(std::string_view lines);

bool read_file(const char* path, std::string& data) {
    std::ifstream input(path, std::ios::binary | std::ios::ate);
    if (!input) {
        return false;
    }

    const std::streamsize size = input.tellg();
    if (size < 0) {
        return false;
    }

    data.resize(static_cast<std::size_t>(size));
    input.seekg(0);

    return static_cast<bool>(input.read(data.data(), size));
}

int main(int argc, char** argv) {
    int part = 0;
    int arg = 1;

    const std::string_view first = argc > 1 ? argv[1] : "";
    if (first == "1") {
        part = 1;
        arg = 2;
    } else if (first == "2") {
        part = 2;
        arg = 2;
    } else if (first == "both") {
        arg = 2;
    }

    const char* path = arg < argc ? argv[arg] : "input.txt";

    std::string data;
    if (!read_file(path, data)) {
        std::fprintf(stderr, "cannot read %s\n", path);

        return 1;
    }

    int code = 0;

    if (part != 2) {
        if (int exitCode = part1(data); exitCode != 0) {
            code = exitCode;
        }
    }

    if (part != 1) {
        if (int exitCode = part2(data); exitCode != 0) {
            code = exitCode;
        }
    }

    return code;
}
