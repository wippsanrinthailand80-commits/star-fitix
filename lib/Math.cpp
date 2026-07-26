#include "fitix/Math.hpp"

namespace fitix {

Random::Random()
    : m_engine(std::random_device{}())
{
}

Random::Random(uint32_t seed)
    : m_engine(seed)
{
}

void Random::seed(uint32_t seed) {
    m_engine.seed(seed);
}

int32_t Random::nextInt() {
    std::uniform_int_distribution<int32_t> dist;
    return dist(m_engine);
}

int32_t Random::nextIntRange(int32_t min, int32_t max) {
    std::uniform_int_distribution<int32_t> dist(min, max);
    return dist(m_engine);
}

float Random::nextFloat() {
    std::uniform_real_distribution<float> dist(0.0f, 1.0f);
    return dist(m_engine);
}

float Random::nextFloatRange(float min, float max) {
    std::uniform_real_distribution<float> dist(min, max);
    return dist(m_engine);
}

} // namespace fitix

extern "C" {

float fitix_clamp(float value, float lo, float hi) {
    if (value < lo) return lo;
    if (value > hi) return hi;
    return value;
}

float fitix_lerp(float a, float b, float t) {
    return a + t * (b - a);
}

} // extern "C"
