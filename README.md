# modern-cpp-datastructures

A small header-only starter project with a couple of modern C++ data structures and helpers.

Structure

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

Building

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

Notes

- The headers are header-only; library target `modern_cpp_ds` is an INTERFACE target to make including easy.
- The code targets C++17. Adjust `CMakeLists.txt` to bump the standard if you want features from newer standards.
