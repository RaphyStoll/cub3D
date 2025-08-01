#!/bin/bash

# Build script for OpenAL Soft static library
# This will create a self-contained OpenAL static library

set -e  # Exit on any error

OPENAL_DIR="openal-soft"
BUILD_DIR="$OPENAL_DIR/build"

echo "Building OpenAL Soft for $(uname -s)..."

# Check if CMake is available
if ! command -v cmake &> /dev/null; then
    echo "Error: CMake is required to build OpenAL Soft"
    echo "Install with: brew install cmake (macOS) or apt install cmake (Linux)"
    exit 1
fi

# Check if OpenAL sources exist
if [ ! -f "$OPENAL_DIR/CMakeLists.txt" ]; then
    echo "Error: OpenAL Soft sources not found in $OPENAL_DIR"
    echo "Make sure to download and extract OpenAL Soft sources"
    exit 1
fi

# Create build directory
mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

# Configure OpenAL Soft for dynamic linking (simpler)
echo "Configuring OpenAL Soft..."
cmake .. \
    -DCMAKE_BUILD_TYPE=Release \
    -DBUILD_SHARED_LIBS=ON \
    -DALSOFT_EXAMPLES=OFF \
    -DALSOFT_TESTS=OFF \
    -DALSOFT_UTILS=OFF \
    -DALSOFT_INSTALL=OFF \
    -DALSOFT_INSTALL_CONFIG=OFF \
    -DALSOFT_INSTALL_HRTF_DATA=OFF \
    -DALSOFT_INSTALL_AMBDEC_DATA=OFF \
    -DALSOFT_INSTALL_EXAMPLES=OFF \
    -DALSOFT_INSTALL_UTILS=OFF

# Build the static library
echo "Building OpenAL Soft..."
make -j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)

# Copy the dynamic library to the parent directory
if [ -f "libopenal.dylib" ]; then
    cp libopenal.dylib ../
    # Create version symlinks for proper loading
    cd ..
    ln -sf libopenal.dylib libopenal.1.dylib
    cd build
    echo "OpenAL Soft dynamic library built successfully at $OPENAL_DIR/libopenal.dylib"
elif [ -f "libopenal.so" ]; then
    cp libopenal.so ../
    # Create version symlinks for Linux
    cd ..
    ln -sf libopenal.so libopenal.so.1
    cd build
    echo "OpenAL Soft dynamic library built successfully at $OPENAL_DIR/libopenal.so"
elif [ -f "libOpenAL.dylib" ]; then
    cp libOpenAL.dylib ../libopenal.dylib
    cd ..
    ln -sf libopenal.dylib libopenal.1.dylib
    cd build
    echo "OpenAL Soft dynamic library built successfully at $OPENAL_DIR/libopenal.dylib"
else
    echo "Error: Could not find dynamic library after build"
    echo "Available files:"
    find . -name "*.a" -o -name "*.dylib" -o -name "*.so" | head -10
    exit 1
fi
