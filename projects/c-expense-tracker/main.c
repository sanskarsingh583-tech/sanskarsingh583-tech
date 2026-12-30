/*
 * C Expense Tracker
 * A learning project: persistent expense records, category filtering and totals.
 * Data is stored in a simple pipe-delimited text file in the working directory.
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DATA_FILE "expenses.txt"
#define DATE_LEN 11
#define CATEGORY_LEN 32
#define DESCRIPTION_LEN 80
#define LINE_LEN 160

typedef struct {
    char date[DATE_LEN];
    char category[CATEGORY_LEN];
    char description[DESCRIPTION_LEN];
    double amount;
} Expense;

static void discard_line(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
}

static void trim_newline(char *text) {
    text[strcspn(text, "\n")] = '\0';
}

static int read_text(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    if (!fgets(buffer, (int)size, stdin)) return 0;
    if (!strchr(buffer, '\n') && !feof(stdin)) discard_line();
    trim_newline(buffer);
    return buffer[0] != '\0';
}

static int read_amount(double *amount) {
    char line[64];
    char *end;
    if (!read_text("Amount: ", line, sizeof line)) return 0;
    *amount = strtod(line, &end);
    while (isspace((unsigned char)*end)) end++;
    return end != line && *end == '\0' && *amount > 0.0;
}

static int valid_date(const char *date) {
    int year, month, day;
    char extra;
    if (sscanf(date, "%4d-%2d-%2d%c", &year, &month, &day, &extra) != 3)
        return 0;
    return year >= 2000 && month >= 1 && month <= 12 &&
           day >= 1 && day <= 31 && strlen(date) == 10;
}

static void clean_field(char *text) {
    for (; *text; text++) {
        if (*text == '|' || *text == '\n' || *text == '\r') *text = ' ';
    }
}

static int save_expense(const Expense *expense) {
    FILE *file = fopen(DATA_FILE, "a");
    if (!file) {
        perror("Unable to open data file");
        return 0;
    }
    fprintf(file, "%s|%s|%s|%.2f\n", expense->date, expense->category,
            expense->description, expense->amount);
    if (fclose(file) != 0) {
        perror("Unable to finish writing data");
        return 0;
    }
    return 1;
}

static int parse_expense(const char *line, Expense *expense) {
    char copy[LINE_LEN];
    char *date, *category, *description, *amount_text, *end;
    if (strlen(line) >= sizeof copy) return 0;
    strcpy(copy, line);
    date = strtok(copy, "|");
    category = strtok(NULL, "|");
    description = strtok(NULL, "|");
    amount_text = strtok(NULL, "|\r\n");
    if (!date || !category || !description || !amount_text) return 0;
    if (strlen(date) >= sizeof expense->date ||
        strlen(category) >= sizeof expense->category ||
        strlen(description) >= sizeof expense->description) return 0;
    strcpy(expense->date, date);
    strcpy(expense->category, category);
    strcpy(expense->description, description);
    expense->amount = strtod(amount_text, &end);
    return end != amount_text && *end == '\0' && expense->amount > 0.0;
}

static void add_expense(void) {
    Expense expense;
    if (!read_text("Date (YYYY-MM-DD): ", expense.date, sizeof expense.date) ||
        !valid_date(expense.date)) {
        puts("Please enter a date in YYYY-MM-DD format.");
        return;
    }
    if (!read_text("Category: ", expense.category, sizeof expense.category) ||
        !read_text("Description: ", expense.description, sizeof expense.description)) {
        puts("Category and description cannot be empty.");
        return;
    }
    if (!read_amount(&expense.amount)) {
        puts("Enter a valid amount greater than zero.");
        return;
    }
    clean_field(expense.date);
    clean_field(expense.category);
    clean_field(expense.description);
    if (save_expense(&expense)) puts("Expense saved.");
}

static void show_expenses(const char *filter) {
    FILE *file = fopen(DATA_FILE, "r");
    char line[LINE_LEN];
    Expense expense;
    double total = 0.0;
    int count = 0;

    if (!file) {
        puts("No saved expenses yet.");
        return;
    }
    printf("\n%-12s %-16s %-28s %10s\n",
           "Date", "Category", "Description", "Amount");
    puts("--------------------------------------------------------------------------");
    while (fgets(line, sizeof line, file)) {
        if (!parse_expense(line, &expense)) continue;
        if (filter && *filter && strcmp(expense.category, filter) != 0) continue;
        printf("%-12s %-16s %-28s %10.2f\n", expense.date,
               expense.category, expense.description, expense.amount);
        total += expense.amount;
        count++;
    }
    puts("--------------------------------------------------------------------------");
    printf("Records: %d | Total: %.2f\n", count, total);
    fclose(file);
}

static void category_report(void) {
    char category[CATEGORY_LEN];
    if (!read_text("Category to search: ", category, sizeof category)) {
        puts("Category cannot be empty.");
        return;
    }
    show_expenses(category);
}

static void show_menu(void) {
    puts("\n========== C EXPENSE TRACKER ==========");
    puts("1. Add an expense");
    puts("2. View all expenses and total");
    puts("3. Filter by category");
    puts("0. Exit");
    printf("Select an option: ");
}

int main(void) {
    char choice_line[16];
    int choice;
    for (;;) {
        char *end;
        show_menu();
        if (!fgets(choice_line, sizeof choice_line, stdin)) break;
        choice = (int)strtol(choice_line, &end, 10);
        while (isspace((unsigned char)*end)) end++;
        if (end == choice_line || *end != '\0') {
            puts("Please enter a menu number.");
            continue;
        }
        switch (choice) {
            case 1: add_expense(); break;
            case 2: show_expenses(NULL); break;
            case 3: category_report(); break;
            case 0: puts("Thanks for using the tracker."); return 0;
            default: puts("Choose 0, 1, 2, or 3.");
        }
    }
    return 0;
}
