#!/bin/bash
set -eu
cd "$(dirname "$0")"

LLVM_BIN="$(/opt/homebrew/bin/brew --prefix llvm)/bin"
BOOST_INCLUDE="$(/opt/homebrew/bin/brew --prefix boost)/include"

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

echo "Собираем Boost-тесты"
"$LLVM_BIN/clang++" -std=c++17 -O0 -g \
    -isysroot "$(xcrun --show-sdk-path)" \
    -fprofile-instr-generate -fcoverage-mapping \
    -I. -isystem "$BOOST_INCLUDE" \
    tests/test_boost_*.cpp "${sources[@]}" \
    -o build/test_boost

echo "Запускаем тесты"
LLVM_PROFILE_FILE=coverage/boost.profraw ./build/test_boost

echo "Создаём HTML-отчёт"
"$LLVM_BIN/llvm-profdata" merge -sparse coverage/boost.profraw \
    -o coverage/boost.profdata

"$LLVM_BIN/llvm-cov" show ./build/test_boost \
    -instr-profile=coverage/boost.profdata \
    -format=html -output-dir=coverage/boost \
    "${sources[@]}"

open coverage/boost/index.html