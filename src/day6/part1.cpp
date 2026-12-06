#include <algorithm>
#include <cstdio>
#include <queue>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "common.hpp"

int part1(const std::vector<std::string_view>& lines) {
    std::unordered_map<int, std::vector<int>> lights;

    for (std::string_view line : lines) {
        if (line.empty()) continue;

        const std::size_t dash = line.find('-');
        const int from = toNumber<int>(line.substr(0, dash));

        std::string_view rest = line.substr(dash + 1);

        while (!rest.empty()) {
            const std::size_t comma = rest.find(',');
            const int to = toNumber<int>(rest.substr(0, comma));

            lights[from].push_back(to);
            lights[to].push_back(from);

            if (comma == std::string_view::npos) break;

            rest.remove_prefix(comma + 1);
        }
    }

    for (auto& [id, neighbors] : lights) {
        std::sort(neighbors.begin(), neighbors.end());

        neighbors.erase(std::unique(neighbors.begin(), neighbors.end()),
                        neighbors.end());
    }

    std::unordered_map<int, int> dist;
    std::queue<int> q;

    for (const auto& [id, neighbors] : lights) {
        if (neighbors.size() < 4) {
            dist[id] = 0;

            q.push(id);
        }
    }

    int last = -1;
    while (!q.empty()) {
        const int current = q.front();
        q.pop();

        last = current;

        for (int next : lights[current]) {
            if (dist.count(next)) continue;

            dist[next] = dist[current] + 1;
            q.push(next);
        }
    }

    std::printf("%d\n", last);

    return 0;
}
