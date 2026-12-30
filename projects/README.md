# C Programming Projects

A collection of focused C projects. Each project has its own directory, implementation, build guide, and learning notes.

## Featured project lab

| Project | What makes it interesting | Main C concepts |
|---|---|---|
| **Campus Help-Desk Queue Simulator** | A stable priority queue that models support requests and tracks service metrics | Linked lists, pointers, dynamic memory, structures, file append |
| **Text Signal Analyzer** | Streams through a text file and extracts structural and word-frequency signals | File I/O, strings, character handling, arrays, sorting |
| **Cellular Automata Lab** | Evolves a 2D grid according to neighbour-based rules and compares patterns | 2D arrays, nested loops, boundary checks, state transitions |

## Open a project

- [Campus Help-Desk Queue Simulator](./c-campus-queue/)
- [Text Signal Analyzer](./c-text-signal-analyzer/)
- [Cellular Automata Lab](./c-cellular-automata/)

Each folder contains a `main.c` file and a README with build instructions, concepts, test ideas, and current limitations.

## Build

Open one project folder in a terminal and compile its `main.c` independently:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o app
./app
```

For Text Signal Analyzer, pass a text-file path:

```bash
./app sample.txt
```

## Learning roadmap

The next improvements include automated tests, more robust input handling, modular header/source files, and additional experiments.

> These initial implementations were prepared with AI assistance. Compile, test, understand, and personalise them before presenting them as completed personal work.
