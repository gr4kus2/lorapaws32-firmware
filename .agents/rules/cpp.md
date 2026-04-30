# C++ Rules for AI Agents

## Overview

This project follows the **ISO C++ Core Guidelines** (https://github.com/isocpp/CppCoreGuidelines).
All C++ code must conform to these guidelines with practical adaptations for embedded ESP-IDF development.

## Core Principles (P.0-P.13)

1. **P.1: Express ideas directly in code** - Prefer clear code over clever code
2. **P.2: Write in ISO Standard C++** - Use C++17 or C++20 features
3. **P.3: Express intent** - Use meaningful names and types
4. **P.4: Static type safety** - Avoid casts, use strong types
5. **P.5: Prefer compile-time checking** - Use `constexpr`, `static_assert`
6. **P.8: Don't leak resources** - Use RAII (ESB.1), avoid naked `new`/`delete`
7. **P.9: Don't waste time or space** - Zero-overhead principle

## Code Style & Formatting

- **Indentation**: 4 spaces with tabs for indentation
- **Line Limit**: 120 columns
- **Brace Style**: K&R (same line) - matching existing project style
- **Format**: Use `clang-format` with `.clang-format` configuration

### Naming Conventions

| Construct | Convention | Example |
|-----------|------------|---------|
| Types/Classes | `CamelCase` | `class GpsDriver` |
| Functions/Methods | `snake_case` | `void init()` |
| Member Variables | `snake_case_` | `int baud_rate_` |
| Constants | `UPPER_CASE` | `constexpr int MAX_SIZE = 100` |
| Enums | `CamelCase` (type), `UPPER_CASE` (values) | `enum class Status { OK, ERROR }` |
| Macros | `UPPER_CASE` with project prefix | `#define BOARD_LED_PIN` |

## Safety Rules (Profile: bounds, type, lifetime)

### Type Safety (Type.1-Type.9)
- Use strong types instead of primitive types when possible
- Avoid implicit narrowing conversions (ES.46)
- Prefer `enum class` over plain `enum` (Enum.3)
- Don't use C-style casts (ES.49) - use `static_cast`, `reinterpret_cast`

### Bounds Safety (Bounds.1-Bounds.4)
- Don't use pointer arithmetic without bounds checking
- Prefer `std::array` or `std::vector` over C arrays
- Use `gsl::span` for array parameters (when GSL available)
- Check array bounds before access

### Lifetime Safety (Lifetime.1-Lifetime.6)
- Don't dereference null pointers
- Don't return pointers to local variables
- Don't access dangling pointers
- Use smart pointers (`std::unique_ptr`, `std::shared_ptr`) when dynamic allocation needed

## Resource Management (R.1-R.11)

### RAII (R.1)
- Acquire resources in constructors, release in destructors
- Use `esp_err_t` for ESP-IDF errors, convert to exceptions where appropriate
- Prefer scoped resource management over manual cleanup

### Smart Pointers (R.11, R.20-R.23)
- **Never use naked `new`/`delete`** (R.11)
- Use `std::make_unique` for unique ownership
- Use `std::make_shared` for shared ownership
- Prefer `unique_ptr` over `shared_ptr` unless sharing required

## Functions (F.1-F.21)

- **Single Responsibility**: Functions should do one thing (F.1)
- **Parameter Passing**:
  - Input-only: `const T&` or `T` (if cheap to copy)
  - Output: `T&` or return value (F.15, F.21)
  - Input+Output: `T&` (F.17)
- **Noexcept**: Mark functions that don't throw `noexcept` (F.6)
- **Default Arguments**: Avoid in virtual functions (F.51)

### Example:
```cpp
// Good: Single responsibility, clear parameter passing
esp_err_t read_register(uint8_t addr, uint8_t& out_value) noexcept;

// Good: Return value instead of output parameter
std::optional<GpsData> try_get_fix() noexcept;
```

## Classes (C.1-C.135)

### Construction/Destruction
- **C.21**: If you define or `=delete` any default operation, define or `=delete` them all
- **C.35**: A base class destructor should be either public and virtual, or protected and non-virtual
- **C.40**: Define constructors to initialize all members
- **C.45**: Don't define a default constructor that only initializes data members; use in-class member initializers

### Class Design
- **C.10**: Prefer concrete types over class hierarchies
- **C.11**: Make concrete types regular (copyable, assignable, comparable)
- **C.12**: Don't make all data members `protected` in a base class
- **C.20**: Avoid `virtual` functions in constructors and destructors

### Example:
```cpp
class GpsDriver {
  public:
    // Rule of 5 (C.21)
    GpsDriver() = default;
    ~GpsDriver() = default;
    GpsDriver(const GpsDriver&) = delete;
    GpsDriver& operator=(const GpsDriver&) = delete;
    GpsDriver(GpsDriver&&) noexcept = default;
    GpsDriver& operator=(GpsDriver&&) noexcept = default;

  private:
    // In-class initialization (C.45)
    uart_port_t uart_num_ = UART_NUM_1;
    bool initialized_ = false;
};
```

## Error Handling (E.1-E.6)

- **ESP-IDF Context**: Use `esp_err_t` for ESP-IDF functions
- **Never ignore errors**: Check `esp_err_t` return values (E.1)
- **Use `ESP_ERROR_CHECK`** for critical errors that should abort
- **Prefer exceptions** for C++ code where ESP-IDF allows (FreeRTOS tasks)
- **Design Principle**: Functions should either succeed or fail with an error

### Error Handling Pattern:
```cpp
esp_err_t init() {
    esp_err_t err = uart_driver_install(uart_num_, buffer_size, 0, 0, nullptr, 0);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "UART install failed: %s", esp_err_to_name(err));
        return err;
    }
    return ESP_OK;
}
```

## Expressions and Statements (ES.1-ES.87)

- **ES.11**: Use `auto` to avoid redundant repetition of type names
- **ES.20**: Always initialize an object (ES.20)
- **ES.23**: Prefer the `{}` initializer syntax (ES.23)
- **ES.46**: Avoid lossy arithmetic conversions
- **ES.49**: If you must use a cast, use a named cast
- **ES.71**: Prefer a range-`for` statement to a `for` statement when there is a choice
- **ES.75**: Avoid `do`-statements
- **ES.86**: Avoid modifying loop control variables inside `for` statements

### Initialization Examples:
```cpp
// Good (ES.20, ES.23)
auto buffer = std::array<uint8_t, 256>{};
int value = 42;

// Bad
int x;          // Uninitialized!
char* p = malloc(100);  // C-style, unsafe
```

## Concurrency (CP.1-CP.53)

- **CP.2**: Avoid data races
- **CP.20**: Use RAII, never plain `lock()`/`unlock()`
- **CP.31**: Pass small amounts of data by value
- **CP.43**: Minimize time spent in a critical section
- **FreeRTOS Context**: Use FreeRTOS primitives wrapped in RAII classes

### Thread Safety Pattern:
```cpp
class ThreadSafeBuffer {
  public:
    void push(const Data& data) {
        std::lock_guard<std::mutex> lock(mutex_);  // RAII lock (CP.20)
        buffer_.push_back(data);
    }

  private:
    std::vector<Data> buffer_;
    std::mutex mutex_;
};
```

## Templates and Generic Programming (T.1-T.100)

- **T.1**: Use templates to raise the level of abstraction of code
- **T.12**: Prefer concept names over `auto` where meaningful
- **T.20**: Avoid "concepts" without meaningful semantic requirements
- **T.46**: Require template arguments to be convertible to `bool` if they should be used as conditions
- **T.61**: Don't use `T&&` parameters without concepts (forwarding references)

## C-Style Programming (CPL.1-CPL.3)

- **CPL.1**: Prefer C++ to C
- **CPL.2**: If you must use C, use the common subset
- **CPL.3**: Avoid C-style strings and arrays

**Note**: ESP-IDF requires some C-style code for driver interfaces. Isolate C code and provide C++ wrappers.

## Source Files (SF.1-SF.7)

- **SF.1**: Use `.cpp` for implementation files, `.hpp` for headers
- **SF.2**: Use header files to represent interfaces
- **SF.3**: Use `.h` only for C compatibility headers
- **SF.4**: Include files should be self-contained
- **SF.5**: Use `namespace` to express logical structure
- **SF.7**: Watch out for ODR (One Definition Rule) violations

### Include Order:
```cpp
// 1. Corresponding header (for .cpp files)
#include "my_module.hpp"

// 2. C/C++ standard library
#include <cstdint>
#include <vector>

// 3. Third-party libraries (ESP-IDF, FreeRTOS)
#include "esp_log.h"
#include "freertos/FreeRTOS.h"

// 4. Project headers
#include "config.hpp"
```

## Documentation (P.1, SF.6)

- Document public APIs with Doxygen comments (`///` or `/** */`)
- Explain intent, not implementation
- Use `//` for implementation comments explaining non-obvious logic
- Follow existing project documentation patterns

### Example:
```cpp
/**
 * @brief GPS driver for NEO-6M module
 *
 * Manages UART communication with u-blox NEO-6M GPS module.
 * Thread-safe: internal state protected by mutex.
 *
 * @note This class is not copyable but is movable.
 */
class Gps {
  public:
    /// Initialize UART and configure GPS module
    esp_err_t init();

    /// Get current location data (thread-safe)
    std::optional<GpsData> get_location() const;
};
```

## Linting and Formatting

- **Run `clang-tidy`** before committing (configured in `.clang-tidy`)
- **Run `clang-format`** before committing (configured in `.clang-format`)
- Fix all warnings before submitting PR
- CI will reject code that doesn't pass linting

## Key References

- [C++ Core Guidelines](https://github.com/isocpp/CppCoreGuidelines/blob/master/CppCoreGuidelines.md)
- [C++ Core Guidelines Summary](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)
- [GSL Guidelines Support Library](https://github.com/microsoft/GSL)
- [clang-tidy C++ Core Guidelines Checks](https://clang.llvm.org/extra/clang-tidy/checks/list.html)
