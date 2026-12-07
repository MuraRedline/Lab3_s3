#!/bin/bash
set -eu
set -o pipefail
cd "$(dirname "$0")"

BREW=/opt/homebrew/bin/brew
if [[ ! -x "$BREW" ]]; then
    echo "Homebrew не найден по пути $BREW." >&2
    exit 1
fi

LLVM_BIN="$("$BREW" --prefix llvm)/bin"
if [[ ! -x "$LLVM_BIN/clang-tidy" ]]; then
    echo "Установи LLVM командой: $BREW install llvm" >&2
    exit 1
fi

SDK="$(xcrun --show-sdk-path)"

echo "Запускаем clang-tidy"
"$LLVM_BIN/clang-tidy" --checks='-*,clang-analyzer-*' --header-filter='.*' \
    ./*.cpp -- -std=c++17 -isysroot "$SDK" 2>&1 | tee lint-cpp.txt

echo "Журнал линтера сохранён в lint-cpp.txt."
