# C Expense Tracker

A menu-driven C application for recording everyday expenses, saving them between runs, viewing the full history, and filtering records by category.

## Features

- Add an expense with a date, category, description, and positive amount.
- Save records to `expenses.txt` so they remain available after the program closes.
- View all valid saved records and a running total.
- Filter the history by an exact category name.
- Validate menu choices, dates, and numeric amounts.
- Keep the implementation organised with small, focused functions.

## Requirements

- A C compiler such as GCC or Clang.
- A terminal or command prompt.

## Build and run

From this directory:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion main.c -o expense-tracker
./expense-tracker
```

On Windows with MinGW:

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic main.c -o expense-tracker.exe
.\expense-tracker.exe
```

The program creates `expenses.txt` in the current working directory. Keep that file if you want to retain your records.

## Data format

Each line stores one record in this order:

```text
YYYY-MM-DD|category|description|amount
```

The pipe character is replaced with a space in user-entered fields to protect the simple file format.

## Try these checks

1. Add an expense with a valid date and positive amount.
2. Add another expense in the same category.
3. View all expenses and confirm the total.
4. Filter by that category and confirm only matching records appear.
5. Exit and run the program again; confirm saved records remain.
6. Try an invalid date, a zero amount, and a non-numeric menu choice.

## Concepts practised

- Structures and character arrays
- Functions and modular program design
- Input parsing and validation
- File handling with `fopen`, `fprintf`, and `fgets`
- String tokenisation and numeric conversion
- Loops, conditionals, and running totals

## Current limitations

- Category matching is case-sensitive and exact.
- Date validation checks the format and broad day/month ranges, not month-specific calendar validity.
- The file format is intentionally simple; it is a learning exercise, not a production finance system.
- Editing and deleting existing records are not implemented yet.

## Next improvements

- Add edit and delete operations.
- Add monthly summaries and date-range filtering.
- Improve calendar-date validation.
- Add automated tests and a safer escaped CSV format.

## Project status

This repository version was prepared with AI assistance as a learning starter. Before presenting it as your completed work, compile it, run the checks above, understand the implementation, and make your own changes. You can then accurately describe the parts you have personally tested and improved.
