#pragma once

#include <string>
#include <vector>
#include <cstdint>

namespace fitix {

class String {
public:
    String();
    String(const char* cstr);
    String(const std::string& str);
    String(std::string&& str) noexcept;

    const char* cStr() const;
    std::size_t length() const;
    bool isEmpty() const;

    char at(std::size_t index) const;
    char operator[](std::size_t index) const;

    bool startsWith(const String& prefix) const;
    bool endsWith(const String& suffix) const;
    bool contains(const String& sub) const;

    String trim() const;
    String toLower() const;
    String toUpper() const;

    std::vector<String> split(const String& delimiter) const;
    String replace(const String& from, const String& to) const;

    bool operator==(const String& other) const;
    bool operator!=(const String& other) const;
    bool operator<(const String& other) const;

    String operator+(const String& other) const;
    String& operator+=(const String& other);

    static String format(const char* fmt, ...);

private:
    std::string m_data;
};

} // namespace fitix
