#include <algorithm>
#include <cstdint>
#include <string_view>
#include <vector>

#include "common.hpp"

class FreqCounterDesc {
    std::vector<std::pair<std::uint16_t, std::uint16_t>> data_;

   public:
    void insert(const std::uint16_t& key) {
        auto it = std::find_if(data_.begin(), data_.end(),
                               [&](const auto& p) { return p.first == key; });

        std::uint16_t count = 1;

        if (it != data_.end()) {
            count = ++it->second;
            data_.erase(it);
        }

        auto pos = std::lower_bound(
            data_.begin(), data_.end(), count,
            [](const auto& p, const std::uint16_t& v) { return p.second > v; });

        data_.insert(pos, {key, count});
    }

    std::pair<std::uint16_t, std::uint16_t> at(const std::size_t& index) const {
        return data_.at(index);
    }
};

int part1(const std::vector<std::string_view>& lines) {
    FreqCounterDesc counter;

    for (const auto line : lines) {
        auto number = toNumber<std::uint16_t>(line);

        counter.insert(number);
    }

    std::uint16_t first = counter.at(0).first;
    std::uint16_t second = counter.at(1).first;
    std::uint16_t third = counter.at(2).first;

    std::printf("%llu\n",
                static_cast<unsigned long long>(first) * second * third);

    return 0;
}
