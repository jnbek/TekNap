# TekNap - Modernized for C17 & Clang/LLVM

A legacy Napster client refactored for modern C standards and contemporary compilers.

## Quick Start

### Build Requirements
- **CMake** 3.16 or later
- **C Compiler** with C11 support minimum (C17 preferred):
  - GCC 9.0+
  - Clang/LLVM 10.0+
- **Optional Libraries**:
  - ncurses/curses (for terminal UI)
  - pthreads (for threading support)
  - GTK 3.0+ (for GTK GUI)

### Building

```bash
# Create build directory
mkdir build && cd build

# Configure and build
cmake ..
make

# Install (optional)
sudo make install
```

### Using Clang/LLVM Explicitly

```bash
CC=clang CXX=clang++ cmake ..
make
```

### Debug Build

```bash
cmake -DCMAKE_BUILD_TYPE=Debug ..
make
```

## What's New

### ✨ Modern Build System
- **CMake** replaces autoconf/automake
- Cross-platform, IDE-friendly configuration
- Better dependency handling
- Simplified platform detection

### ✨ C17 Standard
- Requires C11 minimum, C17 recommended
- Modern compiler optimizations
- Better security features
- Standards compliance

### ✨ Clang/LLVM Support
- Full Clang/LLVM 10+ compatibility
- Improved diagnostics and warnings
- Better static analysis support

### ✨ Safety Improvements
- Bounds-safe string functions
- Safe memory allocation helpers
- Function attribute macros for better checking
- Comprehensive warning flags enabled

### ✨ Compatibility Layer
- New `include/c_compat.h` header
- Portable function attributes
- Compiler detection macros
- Cross-compiler abstractions

## Documentation

- **[BUILD_MODERN.md](BUILD_MODERN.md)** - Detailed build instructions
- **[MODERNIZATION.md](MODERNIZATION.md)** - Migration guide for developers
- **[README](README)** - Original project documentation

## Directory Structure

```
teknap/
├── CMakeLists.txt           # Modern CMake build configuration
├── BUILD_MODERN.md          # Modern build instructions
├── MODERNIZATION.md         # Developer migration guide
├── include/
│   ├── c_compat.h           # C17/Clang compatibility header (NEW)
│   ├── irc_std.h            # Standard includes (MODERNIZED)
│   └── *.h                  # Other headers
├── source/
│   └── *.c                  # Source files
└── doc/
    └── *.1                  # Man pages
```

## Compiler Flags

The build system automatically applies strict compiler flags:

```
-Wall                        # All warnings
-Wextra                       # Extra warnings
-Wpedantic                    # Pedantic warnings
-Wstrict-prototypes           # Require function prototypes
-Wmissing-declarations        # Warn missing declarations
-Wmissing-prototypes          # Warn missing prototypes
-Wconversion                  # Warn on type conversions
-Wshadow                      # Warn on variable shadowing
-Wunused-parameter            # Warn on unused parameters
```

Plus additional Clang-specific checks when using Clang/LLVM.

## Features

- **Threading**: Optional pthreads support (`-DENABLE_THREADS=ON`)
- **Terminal UI**: ncurses support (`-DENABLE_CURSES=ON`, default)
- **GTK UI**: GTK 3.0+ support (`-DENABLE_GTK=ON`)
- **MP3 Support**: Optional MP3 player functionality (`-DENABLE_MP3=ON`)
- **CD-ROM**: Optional CD-ROM drive support (`-DENABLE_CDROM=ON`)

### Example: Debug Build with Threading

```bash
cmake -DCMAKE_BUILD_TYPE=Debug -DENABLE_THREADS=ON ..
make
```

## Changes from Legacy Build

| Aspect | Legacy | Modern |
|--------|--------|--------|
| Build System | autoconf/automake | CMake 3.16+ |
| C Standard | K&R C / C89 | C17 (min C11) |
| GCC Version | 4.6.2+ | 9.0+ |
| Clang | Not supported | 10.0+ |
| Platform Config | ./configure script | CMake options |
| Configuration | config.h auto-generated | CMake cache |

## Known Platforms

| OS | Architecture | Status |
|----|--------------|--------|
| Linux | x86_64, ARM | ✅ Supported |
| macOS | x86_64, ARM64 | ✅ Supported |
| FreeBSD | x86_64 | ✅ Supported |
| OpenBSD | x86_64 | ✅ Supported |
| Windows | x86_64 (Cygwin) | ⚠️ Tested |

## Troubleshooting

### CMake not found
```bash
# Install CMake
# Ubuntu/Debian:
sudo apt-get install cmake

# macOS:
brew install cmake

# Fedora:
sudo dnf install cmake
```

### Compiler too old
```bash
# Check version
gcc --version
clang --version

# Install newer compiler
# Ubuntu: sudo apt-get install gcc-9 g++-9
# macOS: brew install gcc
```

### Build fails with warnings
The strict compiler flags are intentional. Fix warnings instead of ignoring them—they often indicate real issues. See [MODERNIZATION.md](MODERNIZATION.md) for common fixes.

### Missing ncurses
```bash
# Ubuntu/Debian:
sudo apt-get install libncurses-dev

# macOS:
brew install ncurses

# Fedora:
sudo dnf install ncurses-devel
```

## Development Guidelines

See [MODERNIZATION.md](MODERNIZATION.md) for:
- Migration checklist for developers
- Function attribute macros
- Safe allocation helpers
- String function best practices
- Compiler warning solutions

## Performance

### Release Build Optimizations
- Default `-O2` optimization
- Consider `-O3` for performance-critical builds
- Link-Time Optimization (LTO) can be enabled:
  ```bash
  cmake -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON ..
  ```

### Debug Build Features
- Debug symbols (`-g`)
- No optimization (`-O0`)
- Can use sanitizers:
  ```bash
  cmake -DCMAKE_C_FLAGS="-fsanitize=address" ..
  ```

## Testing

Run with Address Sanitizer to find memory issues:
```bash
cmake -DCMAKE_BUILD_TYPE=Debug \
      -DCMAKE_C_FLAGS="-fsanitize=address,undefined" ..
make
./teknap
```

## License

See [COPYRIGHT](COPYRIGHT) for license information.

## Contributing

When adding new code:
1. Include `<c_compat.h>` in your module
2. Add function prototypes to headers
3. Use `PRINTF_LIKE` for printf-style functions
4. Use `xmalloc`/`xcalloc` instead of plain malloc
5. Use `safe_strncpy`/`safe_strncat` for strings
6. Compile with `-Wall -Wextra -Wpedantic` (automatic with CMake)

## Reporting Issues

Include:
- Compiler version (`gcc --version` or `clang --version`)
- CMake version (`cmake --version`)
- Build output (run `make VERBOSE=1`)
- Target platform

## Version

**TekNap 1.3g_3** - Modernized for C17 & Clang/LLVM

## See Also

- [Build Instructions](BUILD_MODERN.md)
- [Modernization Guide](MODERNIZATION.md)
- [CMake Documentation](https://cmake.org/)
- [C17 Standard](https://www.iso.org/standard/63987.html)
- [Clang Documentation](https://clang.llvm.org/)
