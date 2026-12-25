##  Author : Zahorodnyi Oleksandr

#### For the completion of Task #2 Maze, I used the Growing Tree algorithm. I chose this algorithm because it allows for generating high-quality mazes while also supporting flexible configuration — it can behave more like Prim’s algorithm or like a standard DFS. This is achieved through the parameter p — the probability with which we either take the last node from the list (DFS) or a random one (Prim’s). In the program, this value is chosen randomly within a given range, so each new maze has different settings, and the program is designed in such a way that these settings can be easily adjusted. In general, the program is implemented so that it can be easily extended and improved.
### The algorithm has a time complexity of O(N × M) and a space complexity of O(N × M), where N and M are the dimensions of the maze matrix.


## Project structure:

```
src/     maze generator (main.cpp, maze.cpp, maze.h)
tests/   checker.cpp - maze validator, tester.sh - random tests
```


## Usage maze generator:

### First compile the generator (from the project root):
#### mkdir -p build && g++ -std=c++20 -O2 src/main.cpp src/maze.cpp -o build/maze_generator

### Then run it like this:
#### ./build/maze_generator (width) (height) [traps]

###### (width), (height) : integers >= 7, dimensions of the matrix
###### [traps] : optional integer in [0..5], count of traps in maze


## Usage tester:

### The tester compiles the generator and the checker itself, run it like this:
#### ./tests/tester.sh <num_tests>
###### num_tests - number of random tests


## Output :

### # - wall
### . - passage
### E - entrance
### X - exit
### T - trap
### $ - treasure