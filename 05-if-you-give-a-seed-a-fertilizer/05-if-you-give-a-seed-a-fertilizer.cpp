#include <algorithm>
#include <cstdint>
#include <iostream>
#include <istream>
#include <limits>
#include <sstream>
#include <string>
#include <unistd.h>
#include <vector>

struct Range {
    int64_t start;
    int64_t len;
};

struct RangeMap {
    int64_t dst;
    int64_t src;
    int64_t len;
};

struct SeedMap {
    std::string name;
    std::vector<RangeMap> rangeMaps;

    friend std::istream& operator>>(std::istream& is, SeedMap& seedMap) {
        is >> seedMap.name;
        std::string s;
        std::getline(is, s);
        while (std::getline(is, s) && !s.empty()) {
            std::stringstream ssRange(s);
            RangeMap r;
            ssRange >> r.dst >> r.src >> r.len;
            seedMap.rangeMaps.push_back(r);
        }
        std::ranges::sort(seedMap.rangeMaps, std::less{}, &RangeMap::src);
        return is;
    }
};

struct Input {
    std::vector<int64_t> seeds;
    std::vector<SeedMap> seedMaps;

    friend std::istream& operator>>(std::istream& is, Input& input) {
        std::string s;
        std::getline(is, s);
        std::stringstream ss(s);
        ss >> s;
        for (int64_t seed; ss;) {
            seed = -1;
            ss >> seed;
            if (seed != -1) {
                input.seeds.push_back(seed);
            }
        }
        for (SeedMap sm; is;) {
            sm.name.clear();
            is >> sm;
            if (!sm.name.empty()) {
                input.seedMaps.push_back(std::move(sm));
            }
        }
        return is;
    }
};

bool contains(RangeMap& r, int64_t x) {
    return x >= r.src && x < r.src + r.len;
}

int64_t traceLocation(std::vector<SeedMap>& maps, int64_t seed) {
    for (SeedMap& m : maps) {
        for (RangeMap& r : m.rangeMaps) {
            if (contains(r, seed)) {
                seed += r.dst - r.src;
                break;
            }
        }
    }
    return seed;
}

int64_t part1(Input& input) {
    int64_t minLocation = std::numeric_limits<int64_t>::max();
    for (int64_t seed : input.seeds) {
        int64_t location = traceLocation(input.seedMaps, seed);
        minLocation = std::min(minLocation, location);
    }
    return minLocation;
}

void mapRanges(SeedMap& seedMap, std::vector<Range>& ranges) {
    std::vector<Range> availableRanges = std::move(ranges);
    for (RangeMap& rangeMap : seedMap.rangeMaps) {
        int64_t srcStart = rangeMap.src;
        int64_t srcEnd = rangeMap.src + rangeMap.len;
        int64_t offset = rangeMap.dst - rangeMap.src;
        std::vector<Range> unmappedRanges;
        for (Range& range : availableRanges) {
            int64_t rangeStart = range.start;
            int64_t rangeEnd = range.start + range.len;
            int64_t overlapStart = std::max(rangeStart, srcStart);
            int64_t overlapEnd = std::min(rangeEnd, srcEnd);
            int64_t overlapLeftBound = std::min(rangeEnd, srcStart);
            int64_t overlapRightBound = std::max(rangeStart, srcEnd);
            if (overlapStart < overlapEnd) {
                ranges.emplace_back(overlapStart + offset, overlapEnd - overlapStart);
            }
            if (rangeStart < overlapLeftBound) {
                unmappedRanges.emplace_back(rangeStart, overlapLeftBound - rangeStart);
            }
            if (overlapRightBound < rangeEnd) {
                unmappedRanges.emplace_back(overlapRightBound, rangeEnd - overlapRightBound);
            }
        }
        std::swap(availableRanges, unmappedRanges);
    }
}

int64_t part2(Input& input) {
    std::vector<Range> ranges;
    for (int64_t i = 0; i + 1 < input.seeds.size(); i += 2) {
        ranges.emplace_back(input.seeds[i], input.seeds[i + 1]);
    }
    for (SeedMap& seedMap : input.seedMaps) {
        mapRanges(seedMap, ranges);
    }
    int64_t minLocation = std::numeric_limits<int64_t>::max();
    for (Range& range : ranges) {
        minLocation = std::min(minLocation, range.start);
    }
    return minLocation;
}

int main() {
    Input input;
    std::cin >> input;
    std::cout << "Part 1: " << part1(input) << '\n'; // 282277027
    std::cout << "Part 2: " << part2(input) << '\n'; // 11554135
}
