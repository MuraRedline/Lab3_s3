#!/bin/bash
set -eu
cd "$(dirname "$0")"

mkdir -p build

run_benchmark() {
    local name="$1"    # Имя в файлах, например queue.cpp
    local title="$2"   # Заголовок для вывода, например «Очередь»

    printf '\n=== %s ===\n' "$title"

    clang++ -std=c++17 -O2 -I. \
        "benchmarks/bench_${name}.cpp" "${name}.cpp" \
        -o "build/bench_${name}"

    "./build/bench_${name}" > /dev/null
}

run_benchmark hashtable "Хеш-таблица"
run_benchmark queue     "Очередь"
run_benchmark stack     "Стек"
run_benchmark tree      "Дерево"
run_benchmark list      "Односвязный список"
run_benchmark dlist     "Двусвязный список"
run_benchmark array     "Массив"