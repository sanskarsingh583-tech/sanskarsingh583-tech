#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100
#define TITLE_SIZE 80

typedef struct {
    int id;
    char title[TITLE_SIZE];
    int available;
} Book;

static void show_books(const Book books[], int count) {
    puts("\nID    Status       Title");
    puts("-----------------------------------------------");
    for (int i = 0; i < count; i++) {
        printf("%-5d %-12s %s\n", books[i].id,
               books[i].available ? "Available" : "Borrowed",
               books[i].title);
    }
}

int main(void) {
    Book books[MAX_BOOKS] = {
        {101, "The C Programming Language", 1},
        {102, "Computer Science Basics", 1},
        {103, "Learning Algorithms", 1}
    };
    int count = 3;
    int choice, id;

    do {
        puts("\n=== Mini Library Manager ===");
        puts("1. List books");
        puts("2. Borrow a book");
        puts("3. Return a book");
        puts("0. Exit");
        printf("Choose: ");
        if (scanf("%d", &choice) != 1) {
            puts("Please enter a number.");
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            continue;
        }

        if (choice == 1) {
            show_books(books, count);
        } else if (choice == 2 || choice == 3) {
            printf("Enter book ID: ");
            if (scanf("%d", &id) != 1) {
                puts("Invalid ID.");
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF) {}
                continue;
            }
            int found = 0;
            for (int i = 0; i < count; i++) {
                if (books[i].id == id) {
                    found = 1;
                    if (choice == 2 && books[i].available) {
                        books[i].available = 0;
                        puts("Book borrowed.");
                    } else if (choice == 3 && !books[i].available) {
                        books[i].available = 1;
                        puts("Book returned.");
                    } else {
                        puts("That action is not available for this book.");
                    }
                    break;
                }
            }
            if (!found) puts("Book ID not found.");
        } else if (choice != 0) {
            puts("Unknown option.");
        }
    } while (choice != 0);

    puts("Library session ended.");
    return 0;
}
