#pragma once

#include <cstdint>
#include <functional>
#include <vector>
#include <utility>

namespace fitix {

template<typename K, typename V>
class HashMap {
public:
    struct Entry {
        K key;
        V value;
        bool occupied;
    };

    HashMap();
    explicit HashMap(std::size_t bucketCount);
    HashMap(const HashMap& other);
    HashMap(HashMap&& other) noexcept;
    ~HashMap();

    HashMap& operator=(const HashMap& other);
    HashMap& operator=(HashMap&& other) noexcept;

    void put(const K& key, const V& value);
    bool get(const K& key, V& outValue) const;
    bool remove(const K& key);
    bool contains(const K& key) const;

    std::vector<K> keys() const;
    std::vector<V> values() const;
    std::size_t size() const;
    bool isEmpty() const;
    void clear();

    V& operator[](const K& key);
    const V& operator[](const K& key) const;

private:
    std::size_t hash(const K& key) const;
    void rehash();

    std::vector<Entry> m_buckets;
    std::size_t m_size;
    std::size_t m_capacity;
};

} // namespace fitix

#include "HashMap.inl"
