N=${1:-100}

g++ -std=c++20 -O2 main.cpp maze.cpp -o maze_generator
g++ -std=c++20 -O2 checker.cpp -o checker

pass=0; fail=0
for i in $(seq 1 "$N"); do
  W=$((7 + RANDOM % 200))
  H=$((7 + RANDOM % 200))
  T=$((RANDOM % 6))
  if ./maze_generator "$W" "$H" "$T" | ./checker --traps "$T" > /dev/null ; then
    pass=$((pass+1))
  else
    echo "FAIL #$i: W=$W H=$H T=$T"
    fail=$((fail+1))
  fi
done

echo "Total: $N  PASS=$pass  FAIL=$fail"