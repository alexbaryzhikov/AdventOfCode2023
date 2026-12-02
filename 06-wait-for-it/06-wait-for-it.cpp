#include <algorithm>
#include <cstdint>
#include <iostream>
#include <istream>
#include <ranges>
#include <sstream>
#include <string>
#include <unistd.h>
#include <vector>

struct Race {
    int64_t time;
    int64_t distance;
};

std::istream& operator>>(std::istream& is, std::vector<Race>& input) {
    std::string s;
    std::getline(is, s);
    std::stringstream ts(s);
    ts >> s;
    std::getline(is, s);
    std::stringstream ds(s);
    ds >> s;
    for (Race race; ts >> race.time && ds >> race.distance;) {
        input.push_back(race);
    }
    return is;
}

bool wins(Race race, int64_t t) {
    return t * (race.time - t) > race.distance;
}

int part1(std::vector<Race>& input) {
    int result = 1;
    for (Race race : input) {
        int winCount = 0;
        for (int t = 0; t <= race.time; ++t) {
            winCount += wins(race, t);
        }
        result *= winCount;
    }
    return result;
}

Race merge(std::vector<Race>& input) {
    std::string t;
    std::string d;
    for (Race race : input) {
        t += std::to_string(race.time);
        d += std::to_string(race.distance);
    }
    return {std::stoll(t), std::stoll(d)};
}

int64_t part2(std::vector<Race>& input) {
    Race race = merge(input);
    auto ts = std::views::iota(int64_t(0), race.time / 2 + 1);
    auto it = std::ranges::partition_point(ts, [&race](int64_t t) { return !wins(race, t); });
    return it == ts.end() ? 0 : race.time - *it * 2 + 1;
}

int main() {
    std::vector<Race> input;
    std::cin >> input;
    std::cout << "Part 1: " << part1(input) << '\n'; // 2449062
    std::cout << "Part 2: " << part2(input) << '\n'; // 33149631
}
