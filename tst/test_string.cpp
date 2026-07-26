#include "fitix/String.hpp"
#include <cassert>
#include <cstdio>

void testStringBasics() {
    fitix::String empty;
    assert(empty.isEmpty());
    assert(empty.length() == 0);

    fitix::String hello("hello");
    assert(hello.length() == 5);
    assert(!hello.isEmpty());
    assert(hello.cStr()[0] == 'h');
    printf("  [PASS] testStringBasics\n");
}

void testStringComparison() {
    fitix::String a("abc");
    fitix::String b("abc");
    fitix::String c("def");
    assert(a == b);
    assert(a != c);
    assert(a < c);
    printf("  [PASS] testStringComparison\n");
}

void testStringSearch() {
    fitix::String s("hello world");
    assert(s.startsWith("hello"));
    assert(!s.startsWith("xyz"));
    assert(s.endsWith("world"));
    assert(!s.endsWith("hello"));
    assert(s.contains("lo wo"));
    assert(!s.contains("xyz"));
    printf("  [PASS] testStringSearch\n");
}

void testStringTransform() {
    fitix::String s("  Hello World  ");
    fitix::String trimmed = s.trim();
    assert(trimmed == fitix::String("Hello World"));

    fitix::String lower = trimmed.toLower();
    assert(lower == fitix::String("hello world"));

    fitix::String upper = trimmed.toUpper();
    assert(upper == fitix::String("HELLO WORLD"));
    printf("  [PASS] testStringTransform\n");
}

void testStringSplit() {
    fitix::String s("a,b,c,d");
    auto parts = s.split(fitix::String(","));
    assert(parts.size() == 4);
    assert(parts[0] == fitix::String("a"));
    assert(parts[3] == fitix::String("d"));
    printf("  [PASS] testStringSplit\n");
}

void testStringReplace() {
    fitix::String s("hello world world");
    fitix::String result = s.replace("world", "there");
    assert(result == fitix::String("hello there there"));
    printf("  [PASS] testStringReplace\n");
}

void testStringConcat() {
    fitix::String a("hello");
    fitix::String b(" world");
    fitix::String c = a + b;
    assert(c == fitix::String("hello world"));

    a += b;
    assert(a == fitix::String("hello world"));
    printf("  [PASS] testStringConcat\n");
}

int main() {
    printf("String tests:\n");
    testStringBasics();
    testStringComparison();
    testStringSearch();
    testStringTransform();
    testStringSplit();
    testStringReplace();
    testStringConcat();
    printf("  All string tests passed!\n");
    return 0;
}
