#include "fitix/Math.hpp"
#include <cassert>
#include <cstdio>

void testClamp() {
    assert(fitix::clamp(5.0f, 0.0f, 10.0f) == 5.0f);
    assert(fitix::clamp(-1.0f, 0.0f, 10.0f) == 0.0f);
    assert(fitix::clamp(15.0f, 0.0f, 10.0f) == 10.0f);
    printf("  [PASS] testClamp\n");
}

void testLerp() {
    float a = fitix::lerp(0.0f, 10.0f, 0.0f);
    float b = fitix::lerp(0.0f, 10.0f, 1.0f);
    float c = fitix::lerp(0.0f, 10.0f, 0.5f);
    assert(a == 0.0f);
    assert(b == 10.0f);
    assert(c == 5.0f);
    printf("  [PASS] testLerp\n");
}

void testMinMax() {
    assert(fitix::min(3.0f, 7.0f) == 3.0f);
    assert(fitix::max(3.0f, 7.0f) == 7.0f);
    assert(fitix::min(7.0f, 3.0f) == 3.0f);
    assert(fitix::max(7.0f, 3.0f) == 7.0f);
    printf("  [PASS] testMinMax\n");
}

void testAbsolute() {
    assert(fitix::absolute(-5.0f) == 5.0f);
    assert(fitix::absolute(5.0f) == 5.0f);
    assert(fitix::absolute(0.0f) == 0.0f);
    printf("  [PASS] testAbsolute\n");
}

void testAngleConversion() {
    float pi = 3.14159265358979323846f;
    float deg = fitix::radiansToDegrees(pi);
    assert(deg > 179.0f && deg < 181.0f);

    float rad = fitix::degreesToRadians(180.0f);
    assert(rad > pi - 0.001f && rad < pi + 0.001f);
    printf("  [PASS] testAngleConversion\n");
}

void testRandom() {
    fitix::Random rng(42);
    int val = rng.nextInt();
    (void)val;

    int ranged = rng.nextIntRange(10, 20);
    assert(ranged >= 10 && ranged <= 20);

    float fval = rng.nextFloat();
    assert(fval >= 0.0f && fval <= 1.0f);

    float franged = rng.nextFloatRange(5.0f, 10.0f);
    assert(franged >= 5.0f && franged <= 10.0f);
    printf("  [PASS] testRandom\n");
}

int main() {
    printf("Math tests:\n");
    testClamp();
    testLerp();
    testMinMax();
    testAbsolute();
    testAngleConversion();
    testRandom();
    printf("  All math tests passed!\n");
    return 0;
}
