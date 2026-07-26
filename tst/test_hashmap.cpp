#include "fitix/HashMap.hpp"
#include <cassert>
#include <cstdio>
#include <string>

void testHashMapBasics() {
    fitix::HashMap<std::string, int> map;
    assert(map.isEmpty());
    assert(map.size() == 0);
    printf("  [PASS] testHashMapBasics\n");
}

void testHashMapPutGet() {
    fitix::HashMap<std::string, int> map;
    map.put("one", 1);
    map.put("two", 2);
    map.put("three", 3);

    assert(map.size() == 3);

    int val = 0;
    assert(map.get("one", val) && val == 1);
    assert(map.get("two", val) && val == 2);
    assert(map.get("three", val) && val == 3);
    assert(!map.get("four", val));
    printf("  [PASS] testHashMapPutGet\n");
}

void testHashMapOverwrite() {
    fitix::HashMap<std::string, int> map;
    map.put("key", 10);
    map.put("key", 20);
    assert(map.size() == 1);

    int val = 0;
    assert(map.get("key", val) && val == 20);
    printf("  [PASS] testHashMapOverwrite\n");
}

void testHashMapRemove() {
    fitix::HashMap<std::string, int> map;
    map.put("a", 1);
    map.put("b", 2);
    map.put("c", 3);

    assert(map.remove("b"));
    assert(map.size() == 2);
    assert(!map.contains("b"));

    int val = 0;
    assert(map.get("a", val) && val == 1);
    assert(map.get("c", val) && val == 3);
    assert(!map.remove("nonexistent"));
    printf("  [PASS] testHashMapRemove\n");
}

void testHashMapContains() {
    fitix::HashMap<std::string, int> map;
    map.put("hello", 42);
    assert(map.contains("hello"));
    assert(!map.contains("world"));
    printf("  [PASS] testHashMapContains\n");
}

void testHashMapKeysValues() {
    fitix::HashMap<std::string, int> map;
    map.put("x", 1);
    map.put("y", 2);
    map.put("z", 3);

    auto keys = map.keys();
    auto vals = map.values();
    assert(keys.size() == 3);
    assert(vals.size() == 3);
    printf("  [PASS] testHashMapKeysValues\n");
}

void testHashMapOperator() {
    fitix::HashMap<std::string, int> map;
    map["a"] = 10;
    map["b"] = 20;
    assert(map["a"] == 10);
    assert(map["b"] == 20);
    printf("  [PASS] testHashMapOperator\n");
}

void testHashMapLarge() {
    fitix::HashMap<int, int> map;
    for (int i = 0; i < 1000; ++i)
        map.put(i, i * 10);

    assert(map.size() == 1000);

    for (int i = 0; i < 1000; ++i) {
        int val = 0;
        assert(map.get(i, val) && val == i * 10);
    }
    printf("  [PASS] testHashMapLarge\n");
}

void testHashMapClear() {
    fitix::HashMap<std::string, int> map;
    map.put("a", 1);
    map.put("b", 2);
    map.clear();
    assert(map.isEmpty());
    assert(map.size() == 0);
    printf("  [PASS] testHashMapClear\n");
}

int main() {
    printf("HashMap tests:\n");
    testHashMapBasics();
    testHashMapPutGet();
    testHashMapOverwrite();
    testHashMapRemove();
    testHashMapContains();
    testHashMapKeysValues();
    testHashMapOperator();
    testHashMapLarge();
    testHashMapClear();
    printf("  All hashmap tests passed!\n");
    return 0;
}
