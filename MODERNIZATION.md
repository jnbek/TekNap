# TekNap C Modernization Guide

This document explains the modernization changes made to TekNap to support modern C (C11/C17) and Clang/LLVM.

## Overview of Changes

### 1. Build System
- **Replaced**: Old autoconf/automake build system
- **New**: CMake 3.16+ for cross-platform building
- **Benefits**: 
  - Easier configuration
  - Better IDE integration
  - Cleaner multi-platform support

### 2. C Standard Upgrade
- **Old**: K&R C / C89 with GCC extensions
- **New**: C17 (C2018) standard
- **Minimum**: C11 required
- **Compiler Support**: 
  - GCC 9.0+
  - Clang 10.0+

### 3. Header Modernization (`include/irc_std.h`)

#### Compiler Detection
- ✅ **Before**: Runtime detection of compiler features
- ✅ **After**: Compile-time detection with proper macros
- **Change**: Simplified attribute macros for print format checking

#### NULL Pointer Handling
- ✅ **Before**: Custom `NULL` definition `(void *) 0`
- ✅ **After**: Standard `NULL` from `<stddef.h>`
- **Why**: Proper C11 NULL handling, better type safety

#### Memory Allocation (alloca)
- ✅ **Before**: Platform-specific pragma handling
- ✅ **After**: Built-in `__builtin_alloca` with fallback
- **Note**: C11+ prefers VLAs (Variable Length Arrays) where possible

#### errno Declaration
- ✅ **Before**: Manual `extern int errno` declaration
- ✅ **After**: Included via `<errno.h>` only
- **Why**: Modern C properly declares errno in headers

### 4. New Compatibility Header (`include/c_compat.h`)

A comprehensive header providing:

#### Compiler Detection
```c
#if COMPILER_CLANG
    // Clang-specific code
#endif

#if COMPILER_GCC
    // GCC-specific code
#endif
```

#### C Standard Detection
```c
#if HAS_C17
    // Use C17 features
#endif
```

#### Function Attributes
- `PRINTF_LIKE(fmt, args)` - Printf format checking
- `SCANF_LIKE(fmt, args)` - Scanf format checking
- `NORETURN` - Function never returns
- `PURE` - Function has no side effects
- `CONST` - Function is constant (can be moved)
- `COLD` - Code path rarely executed
- `UNUSED` - Variable/parameter intentionally unused
- `NONNULL(...)` - Pointer arguments must not be NULL
- `DEPRECATED` - Function is deprecated

#### Type Annotations
- `RESTRICT` - Pointer restriction (C99+)
- `ALIGNED(n)` - Alignment requirements (C11+)
- `THREAD_LOCAL` - Thread-local storage (C11+)

#### Safe Memory Functions
```c
void *xmalloc(size_t size);        // Never-fails malloc
void *xcalloc(size_t n, size_t s); // Never-fails calloc
void *xrealloc(void *p, size_t s); // Never-fails realloc
```

#### Bounds-Safe String Functions
```c
char *safe_strncpy(char *dst, const char *src, size_t size);
size_t safe_strncat(char *dst, const char *src, size_t size);
```

#### Static Assertions (C11+)
```c
STATIC_ASSERT(sizeof(int) >= 4);
STATIC_ASSERT_MSG(1 == 1, "World is broken");
```

### 5. Migration Checklist for Developers

#### For New Code
- [ ] Include `<c_compat.h>` before other project headers
- [ ] Use `PRINTF_LIKE` on printf-like functions
- [ ] Use `NONNULL(1, 2)` for functions requiring non-NULL pointers
- [ ] Use `xmalloc`/`xcalloc`/`xrealloc` instead of plain malloc
- [ ] Use `safe_strncpy`/`safe_strncat` for string operations
- [ ] Add `UNUSED` to intentionally unused parameters
- [ ] Mark noreturn functions with `NORETURN`

#### For Existing Code
- [ ] Fix implicit function declarations (add `#include "module.h"`)
- [ ] Replace `strcpy` with `safe_strncpy`
- [ ] Replace `strcat` with `safe_strncat`
- [ ] Remove `malloc` NULL checks where using `xmalloc`
- [ ] Add function prototypes to headers
- [ ] Replace variable-length arrays with `xmalloc` if needed
- [ ] Fix pointer casts for better type safety

#### Compiler Warnings to Address

Modern compilers with `-Wall -Wextra -Wpedantic` will flag:

1. **Implicit function declarations**
   ```c
   // ❌ Bad
   some_function();  // Warning: implicit declaration
   
   // ✅ Good
   #include "module.h"  // Declares some_function()
   some_function();
   ```

2. **Incompatible pointer types**
   ```c
   // ❌ Bad
   char *p = malloc(100);  // malloc returns void*
   
   // ✅ Good
   char *p = xmalloc(100);
   ```

3. **Comparison between signed and unsigned**
   ```c
   // ❌ Bad
   for (int i = 0; i < (size_t)array_size; i++)
   
   // ✅ Good
   for (size_t i = 0; i < array_size; i++)
   ```

4. **Missing prototypes**
   ```c
   // ❌ Bad
   void my_function(x) { }  // Old-style declaration
   
   // ✅ Good
   void my_function(int x) { }  // Modern declaration
   ```

### 6. Platform Support Matrix

| Platform | GCC | Clang | Status |
|----------|-----|-------|--------|
| Linux    | 9+  | 10+   | ✅ Full |
| macOS    | -   | 12+   | ✅ Full |
| BSD      | 9+  | 10+   | ✅ Full |
| Windows  | 9+  | 10+   | ⚠️ Tested with Cygwin |

### 7. Breaking Changes from Old Build

1. **Configuration Method**
   - Old: `./configure && make`
   - New: `cmake .. && make`

2. **Minimum Compiler Version**
   - Old: GCC 4.6.2+
   - New: GCC 9.0+ or Clang 10.0+

3. **C Standard**
   - Old: C89 (or older)
   - New: C11 minimum, C17 preferred

4. **Platform Support**
   - Dropped: AIX, Rhapsody, HPUX (unmaintained)
   - Kept: Linux, BSD, macOS, Solaris, Windows

### 8. Compiler Command Examples

#### Clean compile with all warnings
```bash
cmake -DCMAKE_BUILD_TYPE=Debug ..
make VERBOSE=1
```

#### With Clang/LLVM explicitly
```bash
CC=clang CXX=clang++ cmake ..
make
```

#### Enable Address Sanitizer (find memory bugs)
```bash
cmake -DCMAKE_C_FLAGS="-fsanitize=address" ..
make
```

#### Enable UndefinedBehaviorSanitizer
```bash
cmake -DCMAKE_C_FLAGS="-fsanitize=undefined" ..
make
```

#### Static analysis with Clang
```bash
scan-build cmake ..
scan-build make
```

### 9. Common Issues and Solutions

#### "error: C11 or later required"
**Solution**: Use `-std=c11`, `-std=c17`, or `-std=c2x` flag
- CMake automatically sets this via `CMAKE_C_STANDARD`

#### "warning: implicit declaration of function"
**Solution**: Add the appropriate `#include` statement
- Check `include/*.h` for the declaration
- Ensure header is included before first use

#### "error: assignment from incompatible pointer type"
**Solution**: Use proper type casting or adjust declaration
- Replace `malloc()` with `xmalloc()`
- Use explicit `(char *)` casts only when necessary

#### "warning: unused parameter"
**Solution**: Mark parameter with `UNUSED` macro
```c
void my_func(int UNUSED unused_param) { }
```

#### Linker errors with pthread
**Solution**: Enable threads in CMake
```bash
cmake -DENABLE_THREADS=ON ..
```

### 10. Performance Considerations

Modern C compiler optimizations:
- **LTO (Link-Time Optimization)**: Enable with `-flto`
- **Inlining**: Automatic for small functions
- **Vectorization**: `-mavx2` or architecture-specific flags
- **PGO (Profile-Guided Optimization)**: `-fprofile-generate` / `-fprofile-use`

CMake enable LTO:
```bash
cmake -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON ..
```

### 11. Future Improvements

Planned modernizations:
- [ ] Migrate from pthreads to C11 `<threads.h>` (where available)
- [ ] Use `_Generic` for type-generic programming
- [ ] Atomics with `<stdatomic.h>`
- [ ] Replace custom assertions with `<assert.h>`
- [ ] Unicode support via `<uchar.h>`

### 12. References

- [C11 Standard (ISO/IEC 9899:2011)](https://www.iso.org/standard/57853.html)
- [C17 Standard (ISO/IEC 9899:2018)](https://www.iso.org/standard/63987.html)
- [Clang Documentation](https://clang.llvm.org/docs/)
- [GCC Documentation](https://gcc.gnu.org/documentation.html)
- [CMake Documentation](https://cmake.org/cmake/help/latest/)

## Summary

This modernization enables:
✅ Better compiler support (Clang/LLVM, modern GCC)
✅ Improved code safety with modern C features
✅ Easier cross-platform development
✅ Better IDE integration via CMake
✅ Access to modern optimization techniques
✅ Compliance with modern coding standards
