# Cellular Automata Lab

An interactive terminal simulation of a small two-dimensional cellular automaton inspired by Conway's Game of Life.

## How it works

Every cell is either alive or empty. On each generation, the program counts the eight neighbouring cells and applies four rules:

- A living cell with fewer than two neighbours becomes empty.
- A living cell with two or three neighbours stays alive.
- A living cell with more than three neighbours becomes empty.
- An empty cell with exactly three neighbours becomes alive.

The simulation uses a finite grid; cells beyond the edges are treated as empty.

## Features

- Displays the grid using \`#\` for alive and \`.\` for empty.
- Advances one generation or ten generations at a time.
- Shows the generation number and living-cell count.
- Loads two built-in patterns: a glider and a blinker.

## Build and run

\`\`\`bash
gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o cellular-automata
./cellular-automata
\`\`\`

## Concepts demonstrated

- Two-dimensional arrays
- Nested loops and boundary checks
- Neighbour counting
- State transitions using a second buffer
- Functions and simulation state

## Try it

1. Start with the glider and advance one generation repeatedly.
2. Load the blinker and advance one generation; observe its orientation change.
3. Run ten generations and watch the generation counter.
4. Reset the simulation to compare the starting patterns.

## Design notes and limitations

- The grid is 18 by 36 cells.
- The edges do not wrap around.
- Patterns are built into the source code; interactive editing and file-based pattern loading are not included yet.

## Project status

Prepared with AI assistance as a learning starter. Compile and explore the rules, verify the patterns, and add your own experiments before presenting it as completed personal work.
