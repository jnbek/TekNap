# Building TekNap with Modern C & Clang/LLVM

## Requirements

### Minimum
- CMake 3.16+
- Clang 10+ or GCC 9+ (C17 support)
- POSIX-compliant system (Linux, macOS, BSD)

### Optional
- ncurses/curses development libraries (for terminal UI)
- GTK 3.0+ development libraries (for GTK GUI)
- pthreads library (for threading support)

## Installation of Dependencies

### Ubuntu/Debian
```bash
sudo apt-get install build-essential cmake clang
sudo apt-get install libncurses-dev  # For curses support
```

### macOS
```bash
brew install cmake llvm
brew install ncurses  # For curses support
```

### Fedora/RHEL
```bash
sudo dnf install cmake clang ncurses-devel
```

## Building

### Quick Start
```bash
mkdir build
cd build
cmake ..
make
sudo make install
```

### With Clang/LLVM explicitly
```bash
mkdir build
cd build
CC=clang CXX=clang++ cmake ..
make
```

### Debug Build
```bash
mkdir build
cd build
cmake -DCMAKE_BUILD_TYPE=Debug ..
make
```

### Release Build (Optimized)
```bash
mkdir build
cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
make
```

### With Threading Support
```bash
cmake -DENABLE_THREADS=ON ..
```

### With GTK Support
```bash
cmake -DENABLE_GTK=ON ..
```

### Disable Curses (for headless builds)
```bash
cmake -DENABLE_CURSES=OFF ..
```

## Compilation Flags

The build system automatically applies:
- `-Wall -Wextra -Wpedantic` - Standard warnings
- `-Wstrict-prototypes -Wmissing-declarations` - Function declaration strictness
- `-Wconversion -Wshadow -Wunused-parameter` - Quality checks

For Clang, additional checks are enabled via `-Weverything`.

## Compiler Selection

Set compiler before running cmake:
```bash
export CC=clang
export CXX=clang++
cmake ..
```

Or use the CC environment variable:
```bash
CC=clang cmake ..
```

## Troubleshooting

### Curses not found
Install ncurses development files:
- Ubuntu: `sudo apt-get install libncurses-dev`
- macOS: `brew install ncurses`

### Threading issues
Some systems may have threading issues. Disable with:
```bash
cmake -DENABLE_THREADS=OFF ..
```

### Build fails with warnings
The strict warning flags are intentional to ensure code quality. Fix warnings instead of ignoring them - they often indicate real issues.

## Modern C Features Used

TekNap now uses C17 features including:
- `_Generic` for type-generic programming
- `_Alignof` and `_Alignas` for alignment control
- Anonymous structures and unions
- Standard library improvements (stdatomic, threads.h when available)

## Porting from Old Build System

If you were using the old autoconf build:
```bash
# Old way (no longer recommended)
# ./configure && make

# New way
mkdir build && cd build && cmake .. && make
```

## Performance Notes

- Release builds include `-O2` optimization
- Debug builds use `-g -O0` for better debugging
- Link-Time Optimization (LTO) can be enabled with:
  ```bash
  cmake -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON ..
  ```
