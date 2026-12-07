#!/bin/bash
set -eu
cd "$(dirname "$0")"

LLVM_BIN="$(/opt/homebrew/bin/brew --prefix llvm)/bin"
GTEST_PREFIX="$(/opt/homebrew/bin/brew --prefix googletest)"

mkdir -p build coverage

# Все исходники структур, покрытие которых хотим увидеть.
sources=(
    hashtable.cpp
    queue.cpp
    stack.cpp
    tree.cpp
    list.cpp
    dlist.cpp
    array.cpp
)

echo "Собираем Google Test"
"$LLVM_BIN/clang++" -std=c++17 -O0 -g \
    -isysroot "$(xcrun --show-sdk-path)" \
    -fprofile-instr-generate -fcoverage-mapping \
    -I. -isystem "$GTEST_PREFIX/include" \
    tests/test_google_*.cpp "${sources[@]}" \
    -L"$GTEST_PREFIX/lib" -Wl,-rpath,"$GTEST_PREFIX/lib" -lgtest_main -lgtest -pthread \
    -o build/test_google

echo "Запускаем тесты"
LLVM_PROFILE_FILE=coverage/google.profraw ./build/test_google

echo "Создаём HTML-отчёт"
"$LLVM_BIN/llvm-profdata" merge -sparse coverage/google.profraw \
    -o coverage/google.profdata

"$LLVM_BIN/llvm-cov" show ./build/test_google \
    -instr-profile=coverage/google.profdata \
    -format=html -output-dir=coverage/google \
    "${sources[@]}"

open coverage/google/index.html
