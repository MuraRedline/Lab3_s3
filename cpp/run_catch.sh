#!/bin/bash
set -eu
cd "$(dirname "$0")"

LLVM_BIN="$(/opt/homebrew/bin/brew --prefix llvm)/bin"
CATCH_PREFIX="$(/opt/homebrew/bin/brew --prefix catch2)"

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

echo "Собираем Catch2"
"$LLVM_BIN/clang++" -std=c++17 -O0 -g \
    -isysroot "$(xcrun --show-sdk-path)" \
    -fprofile-instr-generate -fcoverage-mapping \
    -I. -isystem "$CATCH_PREFIX/include" \
    tests/test_catch_*.cpp "${sources[@]}" \
    -L"$CATCH_PREFIX/lib" -Wl,-rpath,"$CATCH_PREFIX/lib" -lCatch2Main -lCatch2 \
    -o build/test_catch

echo "Запускаем тесты"
LLVM_PROFILE_FILE=coverage/catch.profraw ./build/test_catch

echo "Создаём HTML-отчёт"
"$LLVM_BIN/llvm-profdata" merge -sparse coverage/catch.profraw \
    -o coverage/catch.profdata

"$LLVM_BIN/llvm-cov" show ./build/test_catch \
    -instr-profile=coverage/catch.profdata \
    -format=html -output-dir=coverage/catch \
    "${sources[@]}"

sed -i '' 's/<h2>Coverage Report<\/h2>/<h2>CATCH2<\/h2>/' coverage/catch/index.html
open coverage/catch/index.html
