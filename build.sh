#!/bin/bash
# Build script for Ring Buffer Unit Tests
# This script helps avoid Anaconda compiler conflicts

# Clear conda environment variables that interfere with compilation
unset CFLAGS CXXFLAGS LDFLAGS

# Print a compiler's version as a fixed-width, sortable key (15.2.0 -> 001500020000).
# Fails if the compiler doesn't run or is really Clang (e.g. /usr/bin/gcc on macOS).
gcc_version_key() {
    local version major minor patch
    if "$1" --version 2>/dev/null | grep -qi clang; then
        return 1
    fi
    version=$("$1" -dumpfullversion -dumpversion 2>/dev/null) || return 1
    [[ $version =~ ^[0-9]+(\.[0-9]+)*$ ]] || return 1
    IFS=. read -r major minor patch <<< "$version"
    printf '%04d%04d%04d' "$major" "${minor:-0}" "${patch:-0}"
}

# Find the newest GCC on the PATH: checks "gcc" and every "gcc-<version>"
GCC_COMPILER=""
BEST_KEY=""
IFS=: read -r -a PATH_DIRS <<< "$PATH"
for dir in "${PATH_DIRS[@]}"; do
    for candidate in "$dir"/gcc "$dir"/gcc-[0-9]*; do
        [[ ${candidate##*/} =~ ^gcc(-[0-9.]+)?$ ]] || continue
        [[ -f $candidate && -x $candidate ]] || continue
        key=$(gcc_version_key "$candidate") || continue
        if [[ $key > $BEST_KEY ]]; then
            BEST_KEY=$key
            GCC_COMPILER=$candidate
        fi
    done
done

if [[ -n $GCC_COMPILER ]]; then
    echo "Using GCC $("$GCC_COMPILER" -dumpfullversion -dumpversion): $GCC_COMPILER"
elif GCC_COMPILER=$(command -v gcc); then
    echo "Using $GCC_COMPILER (system default; not GNU GCC)"
else
    echo "ERROR: No GCC compiler found!"
    echo "Please install GCC:"
    echo "  macOS: brew install gcc"
    echo "  Linux: sudo apt-get install gcc (Debian/Ubuntu)"
    echo "         sudo yum install gcc (RHEL/CentOS)"
    exit 1
fi

# Create build directory if it doesn't exist
mkdir -p build
cd build || exit 1

# CMake remembers its first compiler and ignores CC afterward, so discard the
# cached configuration if it was made with a different compiler
if [[ -f CMakeCache.txt ]] &&
   ! grep '^CMAKE_C_COMPILER:' CMakeCache.txt | cut -d= -f2- | grep -Fxq -- "$GCC_COMPILER"; then
    echo "Compiler changed; reconfiguring from scratch"
    rm -rf CMakeCache.txt CMakeFiles
fi

# Configure with CMake using found GCC compiler
CC=$GCC_COMPILER cmake .. || exit 1

# Build the project
make || exit 1

echo ""
echo "Build complete! Run tests with:"
echo "  cd build && ./test_runner"
echo "Or:"
echo "  cd build && make run_tests"
