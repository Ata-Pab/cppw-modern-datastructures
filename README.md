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

## Design Principles

* Static buffer: The capacity is compile-time fixed (Embedded system and performance friendly) – No heap allocation.

* Wrap-around indexing: modulo arithmetic.

* Iterator support: random-access iterator for STL compatibility.

## Building

This project uses CMake and FetchContent to pull [GoogleTest](https://github.com/google/googletest) and Google Benchmark for tests and benchmarks.

### Basic build (out-of-source):

```powershell
mkdir build; cd build
cmake ..
cmake --build . --config Release
```

### Run the main.cpp (Locale Test Example)
```powershell
.\source\Release\main.exe
```

Or if using Debug configuration:

```powershell
cmake --build . --config Debug
.\source\Debug\main.exe
```

### Run the Google Tests
```powershell
cmake -B build -S .
cmake --build build
ctest --test-dir build
ctest -C Release --output-on-failure
# OR
cd build
cmake --build . --config Release --target test_ring_buffer bench_ring_buffer
```

### Run benchmarks (after building):

```powershell
cmake -B build -S .
cmake --build build
./build/bench_ring_buffer
```

## Example Usage

```cpp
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
```

## Troubleshooting

- If you encounter with the  ```"cmake : The term 'cmake' is not recognized as the name of a cmdlet..."``` issue after cmake CLI operations, you may have no CMake dist.

    - [Download](https://cmake.org/download/) CMake for appropriate OS.
    - Extract folders from the .zip file (for example: ```cmake-4.1.2-windows-x86_64```)
    - Move the extracted folder to the new appropriate path like ```C:\CMake```
    - Open PowerShell and write ```[Environment]::SetEnvironmentVariable('Path', ([Environment]::GetEnvironmentVariable('Path','Machine') + ';' + 'C:\CMake\cmake-4.1.2-windows-x86_64\bin'), 'Machine')``` to set environment variable


## Reference
[Gömülü sistemlerde Circular/Ring Buffer kullanımı ve tasarımı](https://serbayozkan.medium.com/g%C3%B6m%C3%BCl%C3%BC-sistemlerde-circular-ring-buffer-kullan%C4%B1m%C4%B1-ve-tasar%C4%B1m%C4%B1-8d3ae63c30e3)

[lvalue/rvalue – move/copy assignment](https://www.geeksforgeeks.org/c/lvalue-and-rvalue-in-c-language/)