#!/bin/sh
# Usage: ./run.sh 1-1   -> compiles 1-1.cpp and runs it
set -e
cd "$(dirname "$0")"
mkdir -p build
clang++ -std=c++20 -O2 -Wall -o "build/$1" "$PWD/$1.cpp"
"./build/$1"
