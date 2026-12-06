#include <algorithm>
#include <cmath>
#include <cstdio>
#include <queue>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "common.hpp"

auto buildGraph(std::vector<std::string_view> lines) {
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

    return lights;
}

std::unordered_map<int, int> bfs(
    const std::unordered_map<int, std::vector<int>>& g, int start) {
    std::unordered_map<int, int> dist;
    std::queue<int> q;

    dist[start] = 0;
    q.push(start);

    while (!q.empty()) {
        const int cur = q.front();

        q.pop();

        for (int next : g.at(cur)) {
            if (dist.count(next)) continue;

            dist[next] = dist[cur] + 1;

            q.push(next);
        }
    }

    return dist;
}

struct Vec2 {
    int x, y;
};

int part2(const std::vector<std::string_view>& lines) {
    auto graph = buildGraph(lines);
    const int N = std::lround(std::sqrt(graph.size()));

    int corner1 = -1;
    for (const auto& [id, nbrs] : graph) {
        if (nbrs.size() == 2) {
            corner1 = id;
            break;
        }
    }

    const auto dCorner1 = bfs(graph, corner1);

    int corner2 = -1;
    for (const auto& [id, nbrs] : graph) {
        if (nbrs.size() == 2 && dCorner1.at(id) == N - 1) {
            corner2 = id;
            break;
        }
    }

    const auto dCorner2 = bfs(graph, corner2);

    auto getLocalPoint = [&](int id) {
        const int a = dCorner1.at(id), b = dCorner2.at(id);

        return Vec2{(a - b + N - 1) / 2, (a + b - (N - 1)) / 2};
    };

    const Vec2 want1{47, 30}, want2{29, 59}, want3{56, 35};
    const Vec2 p1 = getLocalPoint(1), p2 = getLocalPoint(2),
               p3 = getLocalPoint(3);

    for (int swap = 0; swap < 2; ++swap) {
        for (int sx : {1, -1}) {
            for (int sy : {1, -1}) {
                auto T = [&](Vec2 p) {
                    if (swap) std::swap(p.x, p.y);

                    return Vec2{sx * p.x, sy * p.y};
                };

                const Vec2 t1 = T(p1);
                const Vec2 shift{want1.x - t1.x, want1.y - t1.y};

                auto place = [&](Vec2 p) {
                    const Vec2 t = T(p);
                    return Vec2{t.x + shift.x, t.y + shift.y};
                };

                const Vec2 r2 = place(p2), r3 = place(p3);

                if (r2.x == want2.x && r2.y == want2.y && r3.x == want3.x &&
                    r3.y == want3.y) {
                    const Vec2 ans = place(getLocalPoint(2026));

                    std::fprintf(stdout, "%d,%d\n", ans.x, ans.y);

                    return 0;
                }
            }
        }
    }

    return 1;
}
