#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "expenses.csv"
#define DESCRIPTION_SIZE 80

typedef struct {
    char description[DESCRIPTION_SIZE];
    double amount;
} Expense;

static void clear_input(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

static void add_expense(void) {
    Expense expense;
    printf("Description: ");
    if (!fgets(expense.description, sizeof expense.description, stdin)) return;
    expense.description[strcspn(expense.description, "\n")] = '\0';

    printf("Amount: ");
    if (scanf("%lf", &expense.amount) != 1 || expense.amount <= 0) {
        puts("Please enter a valid positive amount.");
        clear_input();
        return;
    }
    clear_input();

    FILE *file = fopen(FILE_NAME, "a");
    if (!file) {
        perror("Could not open expenses file");
        return;
    }
    fprintf(file, "\"%s\",%.2f\n", expense.description, expense.amount);
    fclose(file);
    puts("Expense saved.");
}

static void list_expenses(void) {
    FILE *file = fopen(FILE_NAME, "r");
    char line[160];
    double total = 0.0;
    if (!file) {
        puts("No expenses recorded yet.");
        return;
    }

    puts("\n--- Expense history ---");
    while (fgets(line, sizeof line, file)) {
        char description[DESCRIPTION_SIZE];
        double amount;
        if (sscanf(line, "\"%79[^\"]\",%lf", description, &amount) == 2) {
            printf("%-30s %10.2f\n", description, amount);
            total += amount;
        }
    }
    printf("-------------------------------\nTotal: %.2f\n", total);
    fclose(file);
}

int main(void) {
    int choice;
    do {
        puts("\n=== C Expense Tracker ===");
        puts("1. Add expense");
        puts("2. View expenses and total");
        puts("0. Exit");
        printf("Choose: ");
        if (scanf("%d", &choice) != 1) {
            puts("Enter a number.");
            clear_input();
            continue;
        }
        clear_input();
        switch (choice) {
            case 1: add_expense(); break;
            case 2: list_expenses(); break;
            case 0: puts("Goodbye!"); break;
            default: puts("Choose 0, 1, or 2.");
        }
    } while (choice != 0);
    return 0;
}
