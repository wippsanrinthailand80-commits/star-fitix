#include "fitix/Memory.hpp"
#include <cassert>
#include <cstdio>

struct Widget {
    int id;
    static int count;

    Widget(int id) : id(id) { ++count; }
    ~Widget() { --count; }
};

int Widget::count = 0;

void testUniquePtr() {
    Widget::count = 0;
    {
        fitix::UniquePtr<Widget> ptr(new Widget(42));
        assert(ptr->id == 42);
        assert((*ptr).id == 42);
        assert(ptr.get() != nullptr);
        assert(static_cast<bool>(ptr));
    }
    assert(Widget::count == 0);
    printf("  [PASS] testUniquePtr\n");
}

void testUniquePtrMove() {
    Widget::count = 0;
    {
        fitix::UniquePtr<Widget> a(new Widget(1));
        fitix::UniquePtr<Widget> b = std::move(a);
        assert(b->id == 1);
        assert(!a);
        assert(a.get() == nullptr);
    }
    assert(Widget::count == 0);
    printf("  [PASS] testUniquePtrMove\n");
}

void testUniquePtrRelease() {
    Widget::count = 0;
    {
        fitix::UniquePtr<Widget> ptr(new Widget(99));
        Widget* raw = ptr.release();
        assert(!ptr);
        assert(raw->id == 99);
        delete raw;
    }
    assert(Widget::count == 0);
    printf("  [PASS] testUniquePtrRelease\n");
}

void testUniquePtrReset() {
    Widget::count = 0;
    {
        fitix::UniquePtr<Widget> ptr(new Widget(1));
        assert(Widget::count == 1);
        ptr.reset(new Widget(2));
        assert(Widget::count == 1);
        assert(ptr->id == 2);
        ptr.reset();
        assert(!ptr);
    }
    assert(Widget::count == 0);
    printf("  [PASS] testUniquePtrReset\n");
}

void testSharedPtr() {
    Widget::count = 0;
    {
        fitix::SharedPtr<Widget> a(new Widget(10));
        assert(a.useCount() == 1);
        assert(a->id == 10);
        {
            fitix::SharedPtr<Widget> b = a;
            assert(a.useCount() == 2);
            assert(b.useCount() == 2);
        }
        assert(a.useCount() == 1);
    }
    assert(Widget::count == 0);
    printf("  [PASS] testSharedPtr\n");
}

void testSharedPtrMove() {
    Widget::count = 0;
    {
        fitix::SharedPtr<Widget> a(new Widget(20));
        fitix::SharedPtr<Widget> b = std::move(a);
        assert(b->id == 20);
        assert(b.useCount() == 1);
        assert(!a);
    }
    assert(Widget::count == 0);
    printf("  [PASS] testSharedPtrMove\n");
}

int main() {
    printf("Memory tests:\n");
    testUniquePtr();
    testUniquePtrMove();
    testUniquePtrRelease();
    testUniquePtrReset();
    testSharedPtr();
    testSharedPtrMove();
    printf("  All memory tests passed!\n");
    return 0;
}
