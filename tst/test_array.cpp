#include "fitix/Array.hpp"
#include <cassert>
#include <cstdio>

void testArrayBasics() {
    fitix::Array<int> arr;
    assert(arr.isEmpty());
    assert(arr.size() == 0);
    printf("  [PASS] testArrayBasics\n");
}

void testArrayAdd() {
    fitix::Array<int> arr;
    arr.add(10);
    arr.add(20);
    arr.add(30);
    assert(arr.size() == 3);
    assert(arr[0] == 10);
    assert(arr[1] == 20);
    assert(arr[2] == 30);
    printf("  [PASS] testArrayAdd\n");
}

void testArrayInitializerList() {
    fitix::Array<int> arr = {1, 2, 3, 4, 5};
    assert(arr.size() == 5);
    assert(arr[0] == 1);
    assert(arr[4] == 5);
    printf("  [PASS] testArrayInitializerList\n");
}

void testArrayInsert() {
    fitix::Array<int> arr = {1, 3, 4};
    arr.insert(1, 2);
    assert(arr.size() == 4);
    assert(arr[0] == 1);
    assert(arr[1] == 2);
    assert(arr[2] == 3);
    assert(arr[3] == 4);
    printf("  [PASS] testArrayInsert\n");
}

void testArrayRemove() {
    fitix::Array<int> arr = {10, 20, 30, 40};
    arr.removeAt(1);
    assert(arr.size() == 3);
    assert(arr[0] == 10);
    assert(arr[1] == 30);
    assert(arr[2] == 40);

    arr.remove(30);
    assert(arr.size() == 2);
    assert(arr[0] == 10);
    assert(arr[1] == 40);
    printf("  [PASS] testArrayRemove\n");
}

void testArrayClear() {
    fitix::Array<int> arr = {1, 2, 3};
    arr.clear();
    assert(arr.isEmpty());
    assert(arr.size() == 0);
    printf("  [PASS] testArrayClear\n");
}

void testArrayCopy() {
    fitix::Array<int> a = {1, 2, 3};
    fitix::Array<int> b = a;
    assert(b.size() == 3);
    assert(b[0] == 1);
    b[0] = 99;
    assert(a[0] == 1);
    printf("  [PASS] testArrayCopy\n");
}

void testArrayMove() {
    fitix::Array<int> a = {1, 2, 3};
    fitix::Array<int> b = std::move(a);
    assert(b.size() == 3);
    assert(a.isEmpty());
    printf("  [PASS] testArrayMove\n");
}

void testArrayAt() {
    fitix::Array<int> arr = {10, 20, 30};
    assert(arr.at(0) == 10);
    assert(arr.at(2) == 30);
    bool threw = false;
    try { arr.at(5); } catch (const std::out_of_range&) { threw = true; }
    assert(threw);
    printf("  [PASS] testArrayAt\n");
}

void testArrayIterate() {
    fitix::Array<int> arr = {1, 2, 3, 4, 5};
    int sum = 0;
    for (const auto& val : arr)
        sum += val;
    assert(sum == 15);
    printf("  [PASS] testArrayIterate\n");
}

int main() {
    printf("Array tests:\n");
    testArrayBasics();
    testArrayAdd();
    testArrayInitializerList();
    testArrayInsert();
    testArrayRemove();
    testArrayClear();
    testArrayCopy();
    testArrayMove();
    testArrayAt();
    testArrayIterate();
    printf("  All array tests passed!\n");
    return 0;
}
