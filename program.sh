#!/bin/bash

set -e

CXX=g++
CXXFLAGS="-std=c++17 -Wall -Wextra -O2"

SRC="filesys.cpp"
OUTPUT="program"

echo "Compiling project..."
$CXX $CXXFLAGS $SRC -o $OUTPUT

echo "Build successful."
echo "Run with: ./$OUTPUT"