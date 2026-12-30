<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:090014,35:4C1D95,70:7E22CE,100:EC4899&height=190&section=header&text=PROJECT%20SHOWCASE&fontSize=42&fontColor=FFFFFF&animation=twinkling&fontAlignY=38&desc=Small%20systems%20%7C%20Clear%20logic%20%7C%20C%20programming&descSize=15&descAlignY=62" width="100%" alt="Animated purple project showcase banner" />

<a href="./README.md"><img src="https://img.shields.io/badge/←_PROFILE-7C3AED?style=for-the-badge&logo=github" alt="Back to profile" /></a>
<a href="./projects/"><img src="https://img.shields.io/badge/C_PROJECT_LAB-C026D3?style=for-the-badge&logo= C" alt="C project lab" /></a>
<a href="https://github.com/sanskarsingh583-tech?tab=repositories"><img src="https://img.shields.io/badge/ALL_REPOSITORIES-6D28D9?style=for-the-badge&logo=github" alt="All repositories" /></a>

</div>

# Project Showcase

A visual index of focused C programming projects. Each card links to its source and project notes. The diagrams below are concept previews, not screenshots of a running application.

---

## 🧭 01 · Campus Help-Desk Queue Simulator

<sub>DATA STRUCTURES · LINKED LISTS · PRIORITY SCHEDULING</sub>

A terminal-based support-desk model. Higher-priority requests move ahead, while requests at the same priority keep their arrival order.

**Highlights**
- Create tickets with requester, topic and priority.
- Insert tickets in stable priority order.
- Serve the next ticket and review queue metrics.
- Append completed-ticket events to a log file.

**Logic preview**

```mermaid
flowchart TD
    A[New support ticket] --> B{Priority}
    B -->|High| C[Insert near front]
    B -->|Medium| D[Insert after higher priority]
    B -->|Low| E[Insert after medium priority]
    C --> F[Preserve arrival order within priority]
    D --> F
    E --> F
    F --> G[Serve next ticket]
    G --> H[Append service event to log]
```

**Concepts:** structures · pointers · dynamic memory · linked-list insertion/deletion · file append

**Build**
```bash
cd projects/c-campus-queue
gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o campus-queue
./campus-queue
```

[Source code](./projects/c-campus-queue/main.c) · [Project README](./projects/c-campus-queue/README.md)

---

## 🔎 02 · Text Signal Analyzer

<sub>FILE PROCESSING · STREAMING · STRING ANALYSIS</sub>

A command-line tool that reads a plain-text file character by character and reports useful structural signals without loading the entire document into memory.

**Highlights**
- Counts bytes, lines, words and blank lines.
- Finds the longest line.
- Tracks a compact frequency table of common terms.
- Accepts a file path as a command-line argument.

**Processing preview**

```mermaid
flowchart TD
    A[Text file path] --> B[Open input stream]
    B --> C[Read next character]
    C --> D[Update line and word counters]
    D --> E[Update retained term frequency]
    E --> F{End of file?}
    F -->|No| C
    F -->|Yes| G[Sort frequency table]
    G --> H[Print analysis report]
```

**Concepts:** argc/argv · file I/O · ctype · strings · arrays · structures · qsort

**Build**
```bash
cd projects/c-text-signal-analyzer
gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o text-signal
./text-signal sample.txt
```

[Source code](./projects/c-text-signal-analyzer/main.c) · [Project README](./projects/c-text-signal-analyzer/README.md)

---

## 🧬 03 · Cellular Automata Lab

<sub>SIMULATION · 2D ARRAYS · STATE TRANSITIONS</sub>

A finite-grid simulation inspired by Conway's Game of Life. Each generation is calculated from the eight neighbours around every cell.

**Highlights**
- Shows living and empty cells in a terminal grid.
- Advances one or ten generations.
- Includes glider and blinker starter patterns.
- Reports the generation number and living-cell count.

**Generation preview**

```text
Generation N          Generation N+1
. # . . .             . . . . .
. . # . .      →      # . # . .
# # # . .             . # # . .
. . . . .             . . . . .
```

**Concepts:** 2D arrays · nested loops · boundary checks · neighbour counting · state transitions

**Build**
```bash
cd projects/c-cellular-automata
gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o cellular-automata
./cellular-automata
```

[Source code](./projects/c-cellular-automata/main.c) · [Project README](./projects/c-cellular-automata/README.md)

---

## 🚗 Team Project · Smart Campus Parking System

<sub>TEAM PROJECT · C PROGRAMMING · FILE HANDLING</sub>

A team-built campus parking project covering vehicle entry and exit, slot tracking, fee calculation and a simulated payment workflow.

- Vehicle and parking-slot management.
- Duration-based fee calculation.
- File-based parking history.
- Simulated FASTag/cash payment flow.

[Open team repository](https://github.com/sanskarsingh583-tech/Batch43_TeamRocket_SmartCampusParking)

> This repository is private, so access may be required to view the implementation.

---

## 💯 Learning Journey · 100 Days of Code

A day-organised collection of C programming practice. The repository currently contains folders through Day 96.

[Explore the 100 Days of Code repository](https://github.com/sanskarsingh583-tech/100-Days-of-Code)

---

## Build and learning notes

These project starters were prepared with AI assistance. They have not yet been independently compiled and verified. Treat the build commands as instructions to run locally; test the programs, understand the implementation, and add your own improvements before describing them as completed personal work.

Useful next improvements:
- Add automated test cases and sample input/output.
- Split larger programs into header and source files.
- Add real terminal screenshots or short demo GIFs after running each program.
- Document bugs found and fixes made during testing.

<div align="center">

**Explore · Run · Understand · Improve**

<a href="https://github.com/sanskarsingh583-tech"><img src="https://img.shields.io/badge/RETURN_TO_PROFILE-7C3AED?style=for-the-badge&logo=github" alt="Return to GitHub profile" /></a>

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:EC4899,45:7E22CE,100:090014&height=100&section=footer" width="100%" alt="" />

</div>
