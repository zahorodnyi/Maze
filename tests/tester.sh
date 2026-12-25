#!/usr/bin/env bash
N=${1:-100}

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
BUILD="$ROOT/build/tester"
mkdir -p "$BUILD"

g++ -std=c++20 -O2 "$ROOT/src/main.cpp" "$ROOT/src/maze.cpp" -o "$BUILD/maze_generator" || exit 1
g++ -std=c++20 -O2 "$ROOT/tests/checker.cpp" -o "$BUILD/checker" || exit 1

pass=0; fail=0
for i in $(seq 1 "$N"); do
  W=$((7 + RANDOM % 200))
  H=$((7 + RANDOM % 200))
  T=$((RANDOM % 6))
  if "$BUILD/maze_generator" "$W" "$H" "$T" | "$BUILD/checker" --traps "$T" > /dev/null ; then
    pass=$((pass+1))
  else
    echo "FAIL #$i: W=$W H=$H T=$T"
    fail=$((fail+1))
  fi
done

echo "Total: $N  PASS=$pass  FAIL=$fail"