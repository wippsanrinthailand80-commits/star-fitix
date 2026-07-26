# star-fitix

A general-purpose C++17 utilities library.

## Modules

| Module | Description |
|--------|-------------|
| **String** | Split, trim, replace, contains, format, case conversion |
| **Array** | Type-safe dynamic array with RAII and move semantics |
| **HashMap** | Open-addressing hash map with rehashing |
| **Math** | Clamp, lerp, min/max, random number generation |
| **Memory** | `UniquePtr` and `SharedPtr` smart pointers |
| **IO** | File read/write, path manipulation |

## Requirements

- C++17 compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- CMake 3.14+

## Build

```bash
cmake -S . -B build -DBUILD_TESTS=ON
cmake --build build
```

## Run Tests

```bash
./build/test_string
./build/test_array
./build/test_hashmap
./build/test_math
./build/test_memory
./build/test_io
```

Or run all at once:

```bash
ctest --test-dir build
```

## Usage

### C++

```cpp
#include <fitix/String.hpp>
#include <fitix/Array.hpp>
#include <fitix/HashMap.hpp>

int main() {
    // String
    fitix::String s("hello world");
    auto words = s.split(" ");
    assert(words[0] == "hello");

    // Array
    fitix::Array<int> arr = {1, 2, 3, 4, 5};
    arr.add(6);

    // HashMap
    fitix::HashMap<std::string, int> map;
    map["key"] = 42;

    return 0;
}
```

### C

```c
#include <fitix.h>

int main() {
    size_t len = fitix_str_length("hello");
    float clamped = fitix_clamp(15.0f, 0.0f, 10.0f);
    return 0;
}
```

### Integration

Add as a subdirectory in your CMake project:

```cmake
add_subdirectory(star-fitix)
target_link_libraries(your_target PRIVATE fitix)
```

## Project Structure

```
star-fitix/
├── CMakeLists.txt
├── inc/
│   ├── fitix.h           # C umbrella header
│   └── fitix/            # C++ headers
│       ├── String.hpp
│       ├── Array.hpp
│       ├── Array.inl
│       ├── HashMap.hpp
│       ├── HashMap.inl
│       ├── Math.hpp
│       ├── Memory.hpp
│       └── IO.hpp
├── lib/                  # Implementations
└── tst/                  # Tests
```

## License

MIT
