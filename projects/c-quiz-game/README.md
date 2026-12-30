# C Fundamentals Quiz Game

A terminal-based multiple-choice quiz that checks introductory C knowledge and reports a final score.

## Features
- Four sample questions with four answer choices each.
- Accepts uppercase and lowercase answer letters.
- Gives immediate feedback after each answer.
- Calculates and displays the final score.

## Build and run
```bash
gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o c-quiz
./c-quiz
```

## Concepts practised
- `struct` for grouping question data
- Arrays of structures
- `for` loops and `if/else` conditions
- Character input and basic normalisation
- Counting and score calculation

## Suggested test checklist
1. Answer all questions correctly and check the maximum score.
2. Answer all questions incorrectly and check that the score is zero.
3. Enter lowercase letters and confirm they are accepted.
4. Try an invalid letter and observe the feedback.

## Next improvements
- Add a larger question bank loaded from a file.
- Shuffle questions for each session.
- Add difficulty levels and a replay menu.
- Track a high score between sessions.
- Validate input so invalid choices can be retried.

## Project status
This is an AI-assisted learning starter in the profile repository. Compile it, test it, understand the code, and add your own features before describing it as completed personal work.
