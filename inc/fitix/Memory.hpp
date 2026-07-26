#pragma once

#include <utility>
#include <cstddef>

namespace fitix {

template<typename T>
class UniquePtr {
public:
    UniquePtr() : m_ptr(nullptr) {}
    explicit UniquePtr(T* ptr) : m_ptr(ptr) {}
    ~UniquePtr() { delete m_ptr; }

    UniquePtr(const UniquePtr&) = delete;
    UniquePtr& operator=(const UniquePtr&) = delete;

    UniquePtr(UniquePtr&& other) noexcept : m_ptr(other.m_ptr) {
        other.m_ptr = nullptr;
    }
    UniquePtr& operator=(UniquePtr&& other) noexcept {
        if (this != &other) {
            delete m_ptr;
            m_ptr = other.m_ptr;
            other.m_ptr = nullptr;
        }
        return *this;
    }

    T* get() const { return m_ptr; }
    T* release() {
        T* ptr = m_ptr;
        m_ptr = nullptr;
        return ptr;
    }
    void reset(T* ptr = nullptr) {
        if (m_ptr != ptr) {
            delete m_ptr;
            m_ptr = ptr;
        }
    }

    T& operator*() const { return *m_ptr; }
    T* operator->() const { return m_ptr; }
    explicit operator bool() const { return m_ptr != nullptr; }

private:
    T* m_ptr;
};

template<typename T>
UniquePtr<T> makeUnique(T* ptr) {
    return UniquePtr<T>(ptr);
}

template<typename T>
class SharedPtr {
public:
    SharedPtr() : m_ptr(nullptr), m_count(nullptr) {}
    explicit SharedPtr(T* ptr)
        : m_ptr(ptr)
        , m_count(new std::size_t(1))
    {}
    ~SharedPtr() { release(); }

    SharedPtr(const SharedPtr& other)
        : m_ptr(other.m_ptr)
        , m_count(other.m_count)
    {
        if (m_count) ++(*m_count);
    }
    SharedPtr& operator=(const SharedPtr& other) {
        if (this != &other) {
            release();
            m_ptr = other.m_ptr;
            m_count = other.m_count;
            if (m_count) ++(*m_count);
        }
        return *this;
    }

    SharedPtr(SharedPtr&& other) noexcept
        : m_ptr(other.m_ptr)
        , m_count(other.m_count)
    {
        other.m_ptr = nullptr;
        other.m_count = nullptr;
    }
    SharedPtr& operator=(SharedPtr&& other) noexcept {
        if (this != &other) {
            release();
            m_ptr = other.m_ptr;
            m_count = other.m_count;
            other.m_ptr = nullptr;
            other.m_count = nullptr;
        }
        return *this;
    }

    T* get() const { return m_ptr; }
    std::size_t useCount() const { return m_count ? *m_count : 0; }
    explicit operator bool() const { return m_ptr != nullptr; }

    T& operator*() const { return *m_ptr; }
    T* operator->() const { return m_ptr; }

private:
    void release() {
        if (m_count && --(*m_count) == 0) {
            delete m_ptr;
            delete m_count;
        }
        m_ptr = nullptr;
        m_count = nullptr;
    }

    T* m_ptr;
    std::size_t* m_count;
};

template<typename T>
SharedPtr<T> makeShared(T* ptr) {
    return SharedPtr<T>(ptr);
}

} // namespace fitix
