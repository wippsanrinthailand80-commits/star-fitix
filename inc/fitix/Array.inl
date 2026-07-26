#pragma once

namespace fitix {

template<typename T>
Array<T>::Array()
    : m_data(nullptr)
    , m_size(0)
    , m_capacity(0)
{
}

template<typename T>
Array<T>::Array(std::size_t capacity)
    : m_data(new T[capacity])
    , m_size(0)
    , m_capacity(capacity)
{
}

template<typename T>
Array<T>::Array(std::initializer_list<T> init)
    : m_data(new T[init.size()])
    , m_size(init.size())
    , m_capacity(init.size())
{
    std::size_t i = 0;
    for (const auto& val : init)
        m_data[i++] = val;
}

template<typename T>
Array<T>::Array(const Array& other)
    : m_data(new T[other.m_capacity])
    , m_size(other.m_size)
    , m_capacity(other.m_capacity)
{
    for (std::size_t i = 0; i < m_size; ++i)
        m_data[i] = other.m_data[i];
}

template<typename T>
Array<T>::Array(Array&& other) noexcept
    : m_data(other.m_data)
    , m_size(other.m_size)
    , m_capacity(other.m_capacity)
{
    other.m_data = nullptr;
    other.m_size = 0;
    other.m_capacity = 0;
}

template<typename T>
Array<T>::~Array() {
    delete[] m_data;
}

template<typename T>
Array<T>& Array<T>::operator=(const Array& other) {
    if (this != &other) {
        delete[] m_data;
        m_capacity = other.m_capacity;
        m_size = other.m_size;
        m_data = new T[m_capacity];
        for (std::size_t i = 0; i < m_size; ++i)
            m_data[i] = other.m_data[i];
    }
    return *this;
}

template<typename T>
Array<T>& Array<T>::operator=(Array&& other) noexcept {
    if (this != &other) {
        delete[] m_data;
        m_data = other.m_data;
        m_size = other.m_size;
        m_capacity = other.m_capacity;
        other.m_data = nullptr;
        other.m_size = 0;
        other.m_capacity = 0;
    }
    return *this;
}

template<typename T>
void Array<T>::add(const T& value) {
    if (m_size == m_capacity)
        grow();
    m_data[m_size++] = value;
}

template<typename T>
void Array<T>::add(T&& value) {
    if (m_size == m_capacity)
        grow();
    m_data[m_size++] = std::move(value);
}

template<typename T>
void Array<T>::insert(std::size_t index, const T& value) {
    if (index > m_size)
        throw std::out_of_range("Array::insert: index out of range");
    if (m_size == m_capacity)
        grow();
    for (std::size_t i = m_size; i > index; --i)
        m_data[i] = std::move(m_data[i - 1]);
    m_data[index] = value;
    ++m_size;
}

template<typename T>
void Array<T>::removeAt(std::size_t index) {
    if (index >= m_size)
        throw std::out_of_range("Array::removeAt: index out of range");
    for (std::size_t i = index; i < m_size - 1; ++i)
        m_data[i] = std::move(m_data[i + 1]);
    --m_size;
}

template<typename T>
void Array<T>::remove(const T& value) {
    for (std::size_t i = 0; i < m_size; ++i) {
        if (m_data[i] == value) {
            removeAt(i);
            return;
        }
    }
}

template<typename T>
void Array<T>::clear() {
    m_size = 0;
}

template<typename T>
T& Array<T>::at(std::size_t index) {
    if (index >= m_size)
        throw std::out_of_range("Array::at: index out of range");
    return m_data[index];
}

template<typename T>
const T& Array<T>::at(std::size_t index) const {
    if (index >= m_size)
        throw std::out_of_range("Array::at: index out of range");
    return m_data[index];
}

template<typename T>
T& Array<T>::operator[](std::size_t index) {
    return m_data[index];
}

template<typename T>
const T& Array<T>::operator[](std::size_t index) const {
    return m_data[index];
}

template<typename T>
std::size_t Array<T>::size() const {
    return m_size;
}

template<typename T>
bool Array<T>::isEmpty() const {
    return m_size == 0;
}

template<typename T>
const T* Array<T>::data() const {
    return m_data;
}

template<typename T>
T* Array<T>::begin() {
    return m_data;
}

template<typename T>
T* Array<T>::end() {
    return m_data + m_size;
}

template<typename T>
const T* Array<T>::begin() const {
    return m_data;
}

template<typename T>
const T* Array<T>::end() const {
    return m_data + m_size;
}

template<typename T>
void Array<T>::grow() {
    std::size_t newCapacity = m_capacity == 0 ? 4 : m_capacity * 2;
    T* newData = new T[newCapacity];
    for (std::size_t i = 0; i < m_size; ++i)
        newData[i] = std::move(m_data[i]);
    delete[] m_data;
    m_data = newData;
    m_capacity = newCapacity;
}

} // namespace fitix
