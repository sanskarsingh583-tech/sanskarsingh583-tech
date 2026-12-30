# Mini Library Manager in C

A menu-driven console program that lists a small catalogue and lets a user borrow or return books by ID.

## Features
- Displays book IDs, titles, and availability.
- Borrows a book only when it is available.
- Returns a book only when it is currently borrowed.
- Reports unknown IDs and unavailable actions.

## Build and run
```bash
gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o library-manager
./library-manager
```

## Concepts practised
- Structures and arrays
- Functions and menu-driven control flow
- Linear search by identifier
- State changes and conditional validation
- Loops and formatted output

## Suggested test checklist
1. List the sample books.
2. Borrow an available book and list the books again.
3. Try to borrow that same book a second time.
4. Return the borrowed book.
5. Try an ID that is not in the catalogue.

## Current limitations
- The sample catalogue is fixed in the source code.
- Book status is kept in memory and resets when the program exits.
- The program does not yet store borrower details or due dates.

## Next improvements
- Add and remove books through the menu.
- Save the catalogue and availability to a file.
- Search by title as well as ID.
- Add borrower names and due-date tracking.

## Project status
This is an AI-assisted learning starter in the profile repository. Compile it, test it, understand the code, and add your own features before describing it as completed personal work.
