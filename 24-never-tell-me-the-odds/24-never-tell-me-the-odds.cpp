#include <cfloat>
#include <iostream>
#include <map>
#include <simd/simd.h>
#include <string>
#include <unistd.h>
#include <utility>
#include <vector>

#define AXIS_X 0
#define AXIS_Y 1
#define AXIS_Z 2

#define TEST_LOWER_BOUND 7
#define TEST_UPPER_BOUND 27
#define LOWER_BOUND 200000000000000
#define UPPER_BOUND 400000000000000

constexpr simd::double2 OOB2 = {DBL_MAX, DBL_MAX};
constexpr simd::long3 OOB3 = {LONG_MAX, LONG_MAX, LONG_MAX};

struct Particle {
    simd::long3 position;
    simd::long3 velocity;
};

void print(Particle particle) {
    simd::long3 p = particle.position;
    simd::long3 v = particle.velocity;
    printf("(%ld, %ld, %ld @ %ld, %ld, %ld) ", p.x, p.y, p.z, v.x, v.y, v.z);
}

long cross2(simd::long3 a, simd::long3 b) {
    return a.x * b.y - a.y * b.x;
}

simd::double2 toDouble2(simd::long2 a) {
    return {double(a.x), double(a.y)};
}

simd::double2 intersection2(Particle a, Particle b) {
    long denom = cross2(a.velocity, b.velocity);
    if (denom == 0) return OOB2;
    double t = cross2(b.position - a.position, b.velocity) / double(denom);
    double u = cross2(b.position - a.position, a.velocity) / double(denom);
    if (t < 0 || u < 0) return OOB2;
    return toDouble2(a.position.xy) + t * toDouble2(a.velocity.xy);
}

simd::long3 intersection3(Particle a, Particle b) {
    long denom = cross2(a.velocity, b.velocity);
    if (denom == 0) return OOB3;
    long t = cross2(b.position - a.position, b.velocity) / denom;
    long u = cross2(b.position - a.position, a.velocity) / denom;
    if (t < 0 || u < 0) return OOB3;
    simd::long3 pa = a.position + t * a.velocity;
    simd::long3 pb = b.position + u * b.velocity;
    if (!simd::all(pa == pb)) return OOB3;
    return pa;
}

bool inTestBounds(simd::double2 p) {
    return p.x >= TEST_LOWER_BOUND && p.x <= TEST_UPPER_BOUND &&
           p.y >= TEST_LOWER_BOUND && p.y <= TEST_UPPER_BOUND;
}

bool inBounds(simd::double2 p) {
    return p.x >= LOWER_BOUND && p.x <= UPPER_BOUND &&
           p.y >= LOWER_BOUND && p.y <= UPPER_BOUND;
}

int part1(std::vector<Particle>& input) {
    int result = 0;
    for (int i = 0; i < input.size() - 1; ++i) {
        for (int j = i + 1; j < input.size(); ++j) {
            auto p = intersection2(input[i], input[j]);
            result += inBounds(p);
        }
    }
    return result;
}

void extractAxisSlice(const std::vector<Particle>& input, int axis, std::vector<std::pair<long, long>>& axisSlice) {
    axisSlice.clear();
    for (int i = 0; i < input.size(); ++i) {
        axisSlice.emplace_back(input[i].position[axis], input[i].velocity[axis]);
    }
}

bool isFeasibleVelocity(std::vector<std::pair<long, long>>& axisSlice, long v) {
    long lo = LONG_MIN;
    long hi = LONG_MAX;
    std::map<long, long> p4v; // First position seen for velocity.
    for (int i = 0; i < axisSlice.size(); ++i) {
        auto [pi, vi] = axisSlice[i];
        long dv = vi - v;
        if (dv >= 0) lo = std::max(lo, pi);
        if (dv <= 0) hi = std::min(hi, pi);
        auto [it, inserted] = p4v.emplace(vi, pi);
        long dp = pi - it->second;
        if (!inserted && dv != 0 && dp % dv != 0) return false;
    }
    return lo <= hi;
}

bool isValidSolution(std::vector<Particle>& input, Particle freeParticle) {
    for (Particle particle : input) {
        if (simd::all(intersection3(freeParticle, particle) == OOB3)) return false;
    }
    return true;
}

long part2(std::vector<Particle>& input) {
    std::vector<std::pair<long, long>> axisSlice;
    std::array<std::vector<long>, 3> feasibleVelocity;
    for (int axis : {AXIS_X, AXIS_Y, AXIS_Z}) {
        extractAxisSlice(input, axis, axisSlice);
        for (int v = -999; v < 1000; ++v) {
            if (isFeasibleVelocity(axisSlice, v)) {
                feasibleVelocity[axis].push_back(v);
            }
        }
    }
    for (long vx : feasibleVelocity[AXIS_X]) {
        for (long vy : feasibleVelocity[AXIS_Y]) {
            for (long vz : feasibleVelocity[AXIS_Z]) {
                simd::long3 v = {vx, vy, vz};
                Particle particle0 = input[0];
                Particle particle1 = input[1];
                particle0.velocity -= v;
                particle1.velocity -= v;
                simd::long3 p = intersection3(particle0, particle1);
                if (!simd::all(p == OOB3) && isValidSolution(input, {p, v})) {
                    print({p, v});
                    return p.x + p.y + p.z;
                }
            }
        }
    }
    return 0;
}

int main() {
    std::vector<Particle> input;
    for (std::string s; std::getline(std::cin, s);) {
        long px, py, pz, vx, vy, vz;
        if (std::sscanf(s.c_str(), "%ld, %ld, %ld @ %ld, %ld, %ld", &px, &py, &pz, &vx, &vy, &vz) == 6) {
            Particle stone({px, py, pz}, {vx, vy, vz});
            input.push_back(stone);
        }
    }
    std::cout << "Part 1: " << part1(input) << '\n'; // 16812
    std::cout << "Part 2: " << part2(input) << '\n'; // 880547248556435
}
