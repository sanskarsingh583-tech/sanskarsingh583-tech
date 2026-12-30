# Text Signal Analyzer

A command-line text inspection tool that reads a file one character at a time and produces a compact structural report.

## What makes it useful

Rather than storing a whole document in memory, the analyzer streams through the input and extracts signals such as line lengths, blank lines, word counts and frequently repeated terms.

## Features

- Counts bytes, lines, words and blank lines.
- Finds the longest line.
- Builds a small frequency table of common terms.
- Normalises retained words to lowercase.
- Processes the file as a stream, so the entire document is not loaded into memory.

## Build and run

\`\`\`bash
gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o text-signal
./text-signal sample.txt
\`\`\`

Pass the path to any plain-text file as the command-line argument.

## Concepts demonstrated

- Command-line arguments (\`argc\` and \`argv\`)
- Character-by-character file I/O
- Character classification with \`ctype.h\`
- String processing and fixed-size buffers
- Structures, arrays and sorting with \`qsort\`
- Streaming algorithms and counters

## Try it

Create a text file with repeated words, a blank line, and one unusually long line. Run the analyzer and compare the report with the file.

## Design notes and limitations

- The report counts bytes, not Unicode characters.
- Words are sequences of ASCII letters and digits; punctuation separates words.
- A retained token is limited to 63 characters.
- The frequency table stores at most 32 distinct terms; it is a compact learning tool, not a full corpus analyzer.

## Project status

Prepared with AI assistance as a learning starter. Compile and test it on your own sample files, inspect the parsing logic, and add your own improvements before presenting it as completed personal work.
