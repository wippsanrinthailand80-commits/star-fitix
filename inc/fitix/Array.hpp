#pragma once

#include <cstdint>
#include <stdexcept>
#include <initializer_list>

namespace fitix {

template<typename T>
class Array {
public:
    Array();
    explicit Array(std::size_t capacity);
    Array(std::initializer_list<T> init);
    Array(const Array& other);
    Array(Array&& other) noexcept;
    ~Array();

    Array& operator=(const Array& other);
    Array& operator=(Array&& other) noexcept;

    void add(const T& value);
    void add(T&& value);
    void insert(std::size_t index, const T& value);
    void removeAt(std::size_t index);
    void remove(const T& value);
    void clear();

    T& at(std::size_t index);
    const T& at(std::size_t index) const;
    T& operator[](std::size_t index);
    const T& operator[](std::size_t index) const;

    std::size_t size() const;
    bool isEmpty() const;

    const T* data() const;

    T* begin();
    T* end();
    const T* begin() const;
    const T* end() const;

private:
    void grow();

    T* m_data;
    std::size_t m_size;
    std::size_t m_capacity;
};

} // namespace fitix

#include "Array.inl"
