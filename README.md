# Modern Cpp Datastructures

A small header-only starter project with modern C++ data structures.

## Structure

    modern-cpp-datastructures/
    ├─ include/
    │   └─ mcds/
    │       ├─ ring_buffer.hpp
    │       ├─ static_vector.hpp
    │       └─ algorithms.hpp
    ├─ tests/
    │   └─ test_ring_buffer.cpp
    ├─ benchmarks/
    │   └─ bench_ring_buffer.cpp
    ├─ CMakeLists.txt
    ├─ README.md
    └─ LICENSE

## Building

This project uses CMake and FetchContent to pull GoogleTest and Google Benchmark for tests and benchmarks.

Basic build (out-of-source):

```powershell
mkdir build; cd build
cmake ..
cmake --build . --config Release
ctest -C Release --output-on-failure
```

Run benchmarks (after building):

```powershell
.\bench_ring_buffer.exe
```

## Example Usage

#include "mcds/ring_buffer.hpp"
#include <iostream>

int main() {
    mcds::RingBuffer<int, 5> buffer;
    buffer.push_back(10);
    buffer.push_back(20);
    buffer.push_back(30);

    std::cout << buffer.front() << "\n";  // 10
    buffer.pop_front();

    for (auto& v : buffer)
        std::cout << v << " ";  // 20 30
}

## Notes
