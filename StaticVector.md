# StaticVector

## Concepts Covered

* Manual memory management
* Proper object lifetime handling (`placement new`, `destroy`)
* Iterators
* Error handling
* STL-style design
* Exception-safety
* Const-correctness
* Compile-time capacity
* C++20 features

---

## StaticVector<T, Capacity>

Just like LLVM’s `SmallVector`, EASTL’s `fixed_vector`, or embedded static containers.

### Features:

* No heap allocation — memory lives inside the object.
* Manual construction / destruction → `std::aligned_storage` or `std::byte` buffer.
* STL-like interface:

  * `push_back`, `emplace_back`
  * `pop_back`
  * `operator[]`
  * `front`, `back`
  * `begin()` / `end()`
  * `size()`, `capacity()`, `clear()`
* Strong exception guarantees.

### Example:

```cpp
mcds::StaticVector<int, 10> vec;
vec.push_back(10);
vec.push_back(20);

for (auto v : vec) {
    std::cout << v << " ";
}
```

## Unit Tests (GoogleTest)
The unit tests cover the following aspects of `StaticVector`:
- Construction & destruction
- Push / pop / emplace
- Iterator behavior
- Exception safety
- Move semantics
- Complex type behavior (objects with custom constructors)
