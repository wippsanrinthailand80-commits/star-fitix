#include "fitix/String.hpp"
#include <cstdarg>
#include <cctype>
#include <cstdio>

namespace fitix {

String::String() = default;

String::String(const char* cstr)
    : m_data(cstr ? cstr : "")
{
}

String::String(const std::string& str)
    : m_data(str)
{
}

String::String(std::string&& str) noexcept
    : m_data(std::move(str))
{
}

const char* String::cStr() const {
    return m_data.c_str();
}

std::size_t String::length() const {
    return m_data.size();
}

bool String::isEmpty() const {
    return m_data.empty();
}

char String::at(std::size_t index) const {
    return m_data.at(index);
}

char String::operator[](std::size_t index) const {
    return m_data[index];
}

bool String::startsWith(const String& prefix) const {
    if (prefix.length() > length()) return false;
    return m_data.compare(0, prefix.length(), prefix.m_data) == 0;
}

bool String::endsWith(const String& suffix) const {
    if (suffix.length() > length()) return false;
    return m_data.compare(length() - suffix.length(), suffix.length(), suffix.m_data) == 0;
}

bool String::contains(const String& sub) const {
    return m_data.find(sub.m_data) != std::string::npos;
}

String String::trim() const {
    std::size_t start = m_data.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) return String("");
    std::size_t end = m_data.find_last_not_of(" \t\n\r");
    return String(m_data.substr(start, end - start + 1));
}

String String::toLower() const {
    std::string result = m_data;
    for (auto& c : result)
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return String(std::move(result));
}

String String::toUpper() const {
    std::string result = m_data;
    for (auto& c : result)
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    return String(std::move(result));
}

std::vector<String> String::split(const String& delimiter) const {
    std::vector<String> result;
    std::size_t start = 0;
    std::size_t pos;
    while ((pos = m_data.find(delimiter.m_data, start)) != std::string::npos) {
        result.push_back(String(m_data.substr(start, pos - start)));
        start = pos + delimiter.length();
    }
    result.push_back(String(m_data.substr(start)));
    return result;
}

String String::replace(const String& from, const String& to) const {
    std::string result = m_data;
    std::size_t pos = 0;
    while ((pos = result.find(from.m_data, pos)) != std::string::npos) {
        result.replace(pos, from.length(), to.m_data);
        pos += to.length();
    }
    return String(std::move(result));
}

bool String::operator==(const String& other) const {
    return m_data == other.m_data;
}

bool String::operator!=(const String& other) const {
    return m_data != other.m_data;
}

bool String::operator<(const String& other) const {
    return m_data < other.m_data;
}

String String::operator+(const String& other) const {
    return String(m_data + other.m_data);
}

String& String::operator+=(const String& other) {
    m_data += other.m_data;
    return *this;
}

String String::format(const char* fmt, ...) {
    char buffer[1024];
    va_list args;
    va_start(args, fmt);
    std::vsnprintf(buffer, sizeof(buffer), fmt, args);
    va_end(args);
    return String(buffer);
}

} // namespace fitix

extern "C" {

size_t fitix_str_length(const char* str) {
    if (!str) return 0;
    size_t len = 0;
    while (*str++) ++len;
    return len;
}

int fitix_str_starts_with(const char* str, const char* prefix) {
    if (!str || !prefix) return 0;
    while (*prefix) {
        if (*str != *prefix) return 0;
        ++str;
        ++prefix;
    }
    return 1;
}

int fitix_str_ends_with(const char* str, const char* suffix) {
    if (!str || !suffix) return 0;
    size_t strLen = fitix_str_length(str);
    size_t sufLen = fitix_str_length(suffix);
    if (sufLen > strLen) return 0;
    return fitix_str_length(str + strLen - sufLen) == sufLen;
}

} // extern "C"
