#include <array>
#include <boost/multiprecision/cpp_int.hpp>
#include <iostream>
#include <map>
#include <optional>
#include <ostream>
#include <simd/simd.h>
#include <string>
#include <unistd.h>

#define X 0
#define Y 1
#define Z 2

#define TEST_LOWER_BOUND 7
#define TEST_UPPER_BOUND 27
#define LOWER_BOUND 200000000000000
#define UPPER_BOUND 400000000000000

using R = boost::multiprecision::cpp_rational;
using V2 = std::array<R, 2>;
using V3 = std::array<R, 3>;

V2 add(const V2& a, const V2& b) { return {a[X] + b[X], a[Y] + b[Y]}; }
V2 sub(const V2& a, const V2& b) { return {a[X] - b[X], a[Y] - b[Y]}; }
V2 mul(const V2& a, const R& k) { return {a[X] * k, a[Y] * k}; }
R dot(const V2& a, const V2& b) { return a[X] * b[X] + a[Y] * b[Y]; }
R cross(const V2& a, const V2& b) { return a[X] * b[Y] - a[Y] * b[X]; }
bool isZero(const V2& a) { return a[X] == 0 && a[Y] == 0; }

V3 add(const V3& a, const V3& b) { return {a[X] + b[X], a[Y] + b[Y], a[Z] + b[Z]}; }
V3 sub(const V3& a, const V3& b) { return {a[X] - b[X], a[Y] - b[Y], a[Z] - b[Z]}; }
V3 mul(const V3& a, const R& k) { return {a[X] * k, a[Y] * k, a[Z] * k}; }
R dot(const V3& a, const V3& b) { return a[X] * b[X] + a[Y] * b[Y] + a[Z] * b[Z]; }
V3 cross(const V3& a, const V3& b) { return {a[Y] * b[Z] - a[Z] * b[Y], a[Z] * b[X] - a[X] * b[Z], a[X] * b[Y] - a[Y] * b[X]}; }
bool isZero(const V3& a) { return a[X] == 0 && a[Y] == 0 && a[Z] == 0; }

struct Particle2D {
    V2 position;
    V2 velocity;
};

struct Particle3D {
    V3 position;
    V3 velocity;

    friend std::ostream& operator<<(std::ostream& os, const Particle3D& particle) {
        V3 p = particle.position;
        V3 v = particle.velocity;
        os << "(" << p[X] << ", " << p[Y] << ", " << p[Z] << " @ " << v[X] << ", " << v[Y] << ", " << v[Z] << ")";
        return os;
    }
};

struct Intersection2D {
    R t;
    R u;
    V2 point;
};

struct Intersection3D {
    R t;
    R u;
    V3 point;
};

std::optional<Intersection2D> pathIntersection(const Particle2D& a, const Particle2D& b) {
    R n = cross(a.velocity, b.velocity);
    if (n == 0) return std::nullopt;
    V2 dp = sub(b.position, a.position);
    R t = cross(dp, b.velocity) / n;
    R u = cross(dp, a.velocity) / n;
    return Intersection2D(t, u, add(a.position, mul(a.velocity, t)));
}

std::optional<Intersection3D> pathIntersection(const Particle3D& a, const Particle3D& b) {
    V3 n = cross(a.velocity, b.velocity);
    if (isZero(n)) return std::nullopt;
    V3 dp = sub(b.position, a.position);
    if (dot(dp, n) != 0) return std::nullopt;
    R nn = dot(n, n);
    R t = dot(cross(dp, b.velocity), n) / nn;
    R u = dot(cross(dp, a.velocity), n) / nn;
    return Intersection3D(t, u, add(a.position, mul(a.velocity, t)));
}

Particle2D convert(const Particle3D& src) {
    return {{src.position[X], src.position[Y]}, {src.velocity[X], src.velocity[Y]}};
}

bool inTestBounds(const V2& point) {
    return point[X] >= TEST_LOWER_BOUND && point[X] <= TEST_UPPER_BOUND &&
           point[Y] >= TEST_LOWER_BOUND && point[Y] <= TEST_UPPER_BOUND;
}

bool inBounds(const V2& point) {
    return point[X] >= LOWER_BOUND && point[X] <= UPPER_BOUND &&
           point[Y] >= LOWER_BOUND && point[Y] <= UPPER_BOUND;
}

int part1(const std::vector<Particle3D>& input) {
    int result = 0;
    for (int i = 0; i < input.size() - 1; ++i) {
        for (int j = i + 1; j < input.size(); ++j) {
            auto intersection = pathIntersection(convert(input[i]), convert(input[j]));
            result += intersection.has_value() && intersection->t >= 0 && intersection->u >= 0 && inBounds(intersection->point);
        }
    }
    return result;
}

void extractAxisSlice(const std::vector<Particle3D>& input, int axis, std::vector<std::pair<R, R>>& axisSlice) {
    axisSlice.clear();
    for (int i = 0; i < input.size(); ++i) {
        axisSlice.emplace_back(input[i].position[axis], input[i].velocity[axis]);
    }
}

bool isFeasibleVelocity(const std::vector<std::pair<R, R>>& axisSlice, R v) {
    R lo = LONG_MIN;
    R hi = LONG_MAX;
    std::map<R, R> p4v; // First position seen for velocity.
    for (int i = 0; i < axisSlice.size(); ++i) {
        auto [pi, vi] = axisSlice[i];
        R dv = vi - v;
        if (dv >= 0) lo = std::max(lo, pi);
        if (dv <= 0) hi = std::min(hi, pi);
        auto [it, inserted] = p4v.emplace(vi, pi);
        R dp = pi - it->second;
        if (!inserted && dv != 0 && numerator(dp) % numerator(dv) != 0) return false;
    }
    return lo <= hi;
}

bool isCollision(const Intersection3D& intersection) {
    return intersection.t == intersection.u && intersection.t >= 0;
}

bool isValidSolution(const std::vector<Particle3D>& input, Particle3D freeParticle) {
    for (Particle3D particle : input) {
        auto intersection = pathIntersection(freeParticle, particle);
        if (!intersection.has_value() || !isCollision(*intersection)) return false;
    }
    return true;
}

R part2(const std::vector<Particle3D>& input) {
    std::vector<std::pair<R, R>> axisSlice;
    std::array<std::vector<R>, 3> feasibleVelocity;
    for (int axis : {X, Y, Z}) {
        extractAxisSlice(input, axis, axisSlice);
        for (R v = -999; v < 1000; ++v) {
            if (isFeasibleVelocity(axisSlice, v)) {
                feasibleVelocity[axis].push_back(v);
            }
        }
    }
    for (R vx : feasibleVelocity[X]) {
        for (R vy : feasibleVelocity[Y]) {
            for (R vz : feasibleVelocity[Z]) {
                V3 v = {vx, vy, vz};
                Particle3D particle0 = input[0];
                Particle3D particle1 = input[1];
                particle0.velocity = sub(particle0.velocity, v);
                particle1.velocity = sub(particle1.velocity, v);
                auto intersection = pathIntersection(particle0, particle1);
                if (!intersection.has_value()) continue;
                if (Particle3D freeParticle = {intersection->point, v}; isValidSolution(input, freeParticle)) {
                    std::cout << freeParticle << " ";
                    return freeParticle.position[X] + freeParticle.position[Y] + freeParticle.position[Z];
                }
            }
        }
    }
    return 0;
}

int main() {
    std::vector<Particle3D> input;
    for (std::string s; std::getline(std::cin, s);) {
        long px, py, pz, vx, vy, vz;
        if (std::sscanf(s.c_str(), "%ld, %ld, %ld @ %ld, %ld, %ld", &px, &py, &pz, &vx, &vy, &vz) == 6) {
            input.emplace_back(V3{px, py, pz}, V3{vx, vy, vz});
        }
    }
    std::cout << "Part 1: " << part1(input) << '\n'; // 16812
    std::cout << "Part 2: " << part2(input) << '\n'; // 880547248556435
}
