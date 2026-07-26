#pragma once

#include <stdexcept>

namespace fitix {

template<typename K, typename V>
HashMap<K, V>::HashMap()
    : m_buckets(16)
    , m_size(0)
    , m_capacity(16)
{
}

template<typename K, typename V>
HashMap<K, V>::HashMap(std::size_t bucketCount)
    : m_buckets(bucketCount)
    , m_size(0)
    , m_capacity(bucketCount)
{
}

template<typename K, typename V>
HashMap<K, V>::HashMap(const HashMap& other)
    : m_buckets(other.m_buckets)
    , m_size(other.m_size)
    , m_capacity(other.m_capacity)
{
}

template<typename K, typename V>
HashMap<K, V>::HashMap(HashMap&& other) noexcept
    : m_buckets(std::move(other.m_buckets))
    , m_size(other.m_size)
    , m_capacity(other.m_capacity)
{
    other.m_size = 0;
    other.m_capacity = 0;
}

template<typename K, typename V>
HashMap<K, V>::~HashMap() = default;

template<typename K, typename V>
HashMap<K, V>& HashMap<K, V>::operator=(const HashMap& other) {
    if (this != &other) {
        m_buckets = other.m_buckets;
        m_size = other.m_size;
        m_capacity = other.m_capacity;
    }
    return *this;
}

template<typename K, typename V>
HashMap<K, V>& HashMap<K, V>::operator=(HashMap&& other) noexcept {
    if (this != &other) {
        m_buckets = std::move(other.m_buckets);
        m_size = other.m_size;
        m_capacity = other.m_capacity;
        other.m_size = 0;
        other.m_capacity = 0;
    }
    return *this;
}

template<typename K, typename V>
void HashMap<K, V>::put(const K& key, const V& value) {
    if (m_size >= m_capacity * 3 / 4)
        rehash();

    std::size_t idx = hash(key) % m_capacity;
    while (m_buckets[idx].occupied) {
        if (m_buckets[idx].key == key) {
            m_buckets[idx].value = value;
            return;
        }
        idx = (idx + 1) % m_capacity;
    }
    m_buckets[idx] = {key, value, true};
    ++m_size;
}

template<typename K, typename V>
bool HashMap<K, V>::get(const K& key, V& outValue) const {
    std::size_t idx = hash(key) % m_capacity;
    while (m_buckets[idx].occupied) {
        if (m_buckets[idx].key == key) {
            outValue = m_buckets[idx].value;
            return true;
        }
        idx = (idx + 1) % m_capacity;
    }
    return false;
}

template<typename K, typename V>
bool HashMap<K, V>::remove(const K& key) {
    std::size_t idx = hash(key) % m_capacity;
    while (m_buckets[idx].occupied) {
        if (m_buckets[idx].key == key) {
            m_buckets[idx].occupied = false;
            --m_size;

            std::size_t next = (idx + 1) % m_capacity;
            while (m_buckets[next].occupied) {
                std::size_t ideal = hash(m_buckets[next].key) % m_capacity;
                bool shouldMove = false;
                if (ideal <= idx)
                    shouldMove = (idx < next) || (next < ideal);
                else
                    shouldMove = (next < ideal);

                if (shouldMove) {
                    m_buckets[idx] = std::move(m_buckets[next]);
                    m_buckets[next].occupied = false;
                    idx = next;
                }
                next = (next + 1) % m_capacity;
            }
            return true;
        }
        idx = (idx + 1) % m_capacity;
    }
    return false;
}

template<typename K, typename V>
bool HashMap<K, V>::contains(const K& key) const {
    std::size_t idx = hash(key) % m_capacity;
    while (m_buckets[idx].occupied) {
        if (m_buckets[idx].key == key)
            return true;
        idx = (idx + 1) % m_capacity;
    }
    return false;
}

template<typename K, typename V>
std::vector<K> HashMap<K, V>::keys() const {
    std::vector<K> result;
    result.reserve(m_size);
    for (std::size_t i = 0; i < m_capacity; ++i) {
        if (m_buckets[i].occupied)
            result.push_back(m_buckets[i].key);
    }
    return result;
}

template<typename K, typename V>
std::vector<V> HashMap<K, V>::values() const {
    std::vector<V> result;
    result.reserve(m_size);
    for (std::size_t i = 0; i < m_capacity; ++i) {
        if (m_buckets[i].occupied)
            result.push_back(m_buckets[i].value);
    }
    return result;
}

template<typename K, typename V>
std::size_t HashMap<K, V>::size() const {
    return m_size;
}

template<typename K, typename V>
bool HashMap<K, V>::isEmpty() const {
    return m_size == 0;
}

template<typename K, typename V>
void HashMap<K, V>::clear() {
    for (auto& bucket : m_buckets)
        bucket.occupied = false;
    m_size = 0;
}

template<typename K, typename V>
V& HashMap<K, V>::operator[](const K& key) {
    std::size_t idx = hash(key) % m_capacity;
    while (m_buckets[idx].occupied) {
        if (m_buckets[idx].key == key)
            return m_buckets[idx].value;
        idx = (idx + 1) % m_capacity;
    }
    put(key, V{});
    idx = hash(key) % m_capacity;
    while (m_buckets[idx].key != key)
        idx = (idx + 1) % m_capacity;
    return m_buckets[idx].value;
}

template<typename K, typename V>
const V& HashMap<K, V>::operator[](const K& key) const {
    std::size_t idx = hash(key) % m_capacity;
    while (m_buckets[idx].occupied) {
        if (m_buckets[idx].key == key)
            return m_buckets[idx].value;
        idx = (idx + 1) % m_capacity;
    }
    throw std::out_of_range("HashMap::operator[]: key not found");
}

template<typename K, typename V>
std::size_t HashMap<K, V>::hash(const K& key) const {
    return std::hash<K>{}(key);
}

template<typename K, typename V>
void HashMap<K, V>::rehash() {
    std::vector<Entry> old = std::move(m_buckets);
    m_capacity *= 2;
    m_buckets.assign(m_capacity, Entry{});
    m_size = 0;
    for (auto& entry : old) {
        if (entry.occupied)
            put(entry.key, entry.value);
    }
}

} // namespace fitix
