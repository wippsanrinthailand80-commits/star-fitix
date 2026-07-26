#include "fitix/IO.hpp"
#include <cassert>
#include <cstdio>

const std::string TEST_FILE = "/tmp/fitix_test_file.txt";

void testFileReadWrite() {
    assert(fitix::IO::writeFile(TEST_FILE, "hello world"));
    std::string content = fitix::IO::readFile(TEST_FILE);
    assert(content == "hello world");
    printf("  [PASS] testFileReadWrite\n");
}

void testFileAppend() {
    fitix::IO::writeFile(TEST_FILE, "start");
    fitix::IO::appendFile(TEST_FILE, " end");
    std::string content = fitix::IO::readFile(TEST_FILE);
    assert(content == "start end");
    printf("  [PASS] testFileAppend\n");
}

void testFileExists() {
    assert(fitix::IO::fileExists(TEST_FILE));
    assert(!fitix::IO::fileExists("/tmp/nonexistent_file_xyz.txt"));
    printf("  [PASS] testFileExists\n");
}

void testDirectory() {
    assert(fitix::IO::directoryName("/foo/bar/baz.txt") == "/foo/bar");
    assert(fitix::IO::fileName("/foo/bar/baz.txt") == "baz.txt");
    assert(fitix::IO::baseName("/foo/bar/baz.txt") == "baz");
    assert(fitix::IO::extension("/foo/bar/baz.txt") == ".txt");
    printf("  [PASS] testDirectory\n");
}

void testJoinPath() {
    assert(fitix::IO::joinPath("/foo", "bar") == "/foo/bar");
    assert(fitix::IO::joinPath("/foo/", "bar") == "/foo/bar");
    assert(fitix::IO::joinPath("", "bar") == "bar");
    printf("  [PASS] testJoinPath\n");
}

int main() {
    printf("IO tests:\n");
    testFileReadWrite();
    testFileAppend();
    testFileExists();
    testDirectory();
    testJoinPath();
    remove(TEST_FILE.c_str());
    printf("  All IO tests passed!\n");
    return 0;
}
