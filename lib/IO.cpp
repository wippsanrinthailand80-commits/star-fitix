#include "fitix/IO.hpp"
#include <fstream>
#include <sstream>

namespace fitix {

std::string IO::readFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) return "";
    std::ostringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

bool IO::writeFile(const std::string& path, const std::string& content) {
    std::ofstream file(path);
    if (!file.is_open()) return false;
    file << content;
    return file.good();
}

bool IO::appendFile(const std::string& path, const std::string& content) {
    std::ofstream file(path, std::ios::app);
    if (!file.is_open()) return false;
    file << content;
    return file.good();
}

bool IO::fileExists(const std::string& path) {
    std::ifstream file(path);
    return file.good();
}

std::string IO::directoryName(const std::string& path) {
    auto pos = path.find_last_of("/\\");
    if (pos == std::string::npos) return ".";
    return path.substr(0, pos);
}

std::string IO::fileName(const std::string& path) {
    auto pos = path.find_last_of("/\\");
    if (pos == std::string::npos) return path;
    return path.substr(pos + 1);
}

std::string IO::extension(const std::string& path) {
    auto file = fileName(path);
    auto pos = file.rfind('.');
    if (pos == std::string::npos) return "";
    return file.substr(pos);
}

std::string IO::baseName(const std::string& path) {
    auto name = fileName(path);
    auto pos = name.rfind('.');
    if (pos == std::string::npos) return name;
    return name.substr(0, pos);
}

std::string IO::joinPath(const std::string& a, const std::string& b) {
    if (a.empty()) return b;
    if (a.back() == '/' || a.back() == '\\')
        return a + b;
    return a + "/" + b;
}

} // namespace fitix
