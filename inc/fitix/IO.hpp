#pragma once

#include <string>
#include <vector>
#include <cstdint>

namespace fitix {

class IO {
public:
    static std::string readFile(const std::string& path);
    static bool writeFile(const std::string& path, const std::string& content);
    static bool appendFile(const std::string& path, const std::string& content);
    static bool fileExists(const std::string& path);

    static std::string directoryName(const std::string& path);
    static std::string fileName(const std::string& path);
    static std::string extension(const std::string& path);
    static std::string baseName(const std::string& path);
    static std::string joinPath(const std::string& a, const std::string& b);
};

} // namespace fitix
