#pragma once

#include <cstdint>
#include <cmath>
#include <random>

namespace fitix {

inline float clamp(float value, float min, float max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

inline float lerp(float a, float b, float t) {
    return a + t * (b - a);
}

inline float absolute(float value) {
    return std::fabs(value);
}

inline float squareRoot(float value) {
    return std::sqrt(value);
}

inline float power(float base, float exp) {
    return std::pow(base, exp);
}

inline float min(float a, float b) {
    return (a < b) ? a : b;
}

inline float max(float a, float b) {
    return (a > b) ? a : b;
}

inline float degreesToRadians(float degrees) {
    return degrees * 3.14159265358979323846f / 180.0f;
}

inline float radiansToDegrees(float radians) {
    return radians * 180.0f / 3.14159265358979323846f;
}

class Random {
public:
    Random();
    explicit Random(uint32_t seed);

    void seed(uint32_t seed);
    int32_t nextInt();
    int32_t nextIntRange(int32_t min, int32_t max);
    float nextFloat();
    float nextFloatRange(float min, float max);

private:
    std::mt19937 m_engine;
};

} // namespace fitix
