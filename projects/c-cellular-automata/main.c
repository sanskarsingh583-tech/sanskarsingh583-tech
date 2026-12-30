#include <stdio.h>
#include <stdlib.h>

#define ROWS 18
#define COLS 36

static void clear_grid(int grid[ROWS][COLS]) {
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            grid[r][c] = 0;
}

static void seed_glider(int grid[ROWS][COLS]) {
    clear_grid(grid);
    grid[1][2] = 1;
    grid[2][3] = 1;
    grid[3][1] = 1;
    grid[3][2] = 1;
    grid[3][3] = 1;
}

static int neighbours(const int grid[ROWS][COLS], int row, int col) {
    int total = 0;
    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            int r = row + dr, c = col + dc;
            if ((dr != 0 || dc != 0) &&
                r >= 0 && r < ROWS && c >= 0 && c < COLS)
                total += grid[r][c];
        }
    }
    return total;
}

static void evolve(int grid[ROWS][COLS]) {
    int next[ROWS][COLS];
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int n = neighbours(grid, r, c);
            next[r][c] = grid[r][c] ? (n == 2 || n == 3) : (n == 3);
        }
    }
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            grid[r][c] = next[r][c];
}

static void display(const int grid[ROWS][COLS], unsigned generation) {
    unsigned alive = 0;
    printf("\\nGeneration %u\\n", generation);
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            putchar(grid[r][c] ? '#' : '.');
            alive += (unsigned)grid[r][c];
        }
        putchar('\\n');
    }
    printf("Living cells: %u / %d\\n", alive, ROWS * COLS);
}

static void seed_blinker(int grid[ROWS][COLS]) {
    clear_grid(grid);
    grid[8][17] = 1;
    grid[8][18] = 1;
    grid[8][19] = 1;
}

int main(void) {
    int grid[ROWS][COLS];
    unsigned generation = 0;
    char line[32], *end;
    long choice;
    seed_glider(grid);
    puts("=== CELLULAR AUTOMATA LAB ===");
    puts("Conway-style life simulation on a finite grid.");
    for (;;) {
        display(grid, generation);
        puts("\\n1. Advance one generation");
        puts("2. Run ten generations");
        puts("3. Reset to glider pattern");
        puts("4. Load blinker pattern");
        puts("0. Exit");
        printf("Choose: ");
        if (!fgets(line, sizeof line, stdin)) break;
        choice = strtol(line, &end, 10);
        if (end == line || (*end != '\\n' && *end != '\\0')) {
            puts("Enter a menu number.");
            continue;
        }
        if (choice == 1) {
            evolve(grid);
            generation++;
        } else if (choice == 2) {
            for (int i = 0; i < 10; i++) evolve(grid);
            generation += 10;
        } else if (choice == 3) {
            seed_glider(grid);
            generation = 0;
        } else if (choice == 4) {
            seed_blinker(grid);
            generation = 0;
        } else if (choice == 0) {
            puts("Simulation ended.");
            return 0;
        } else {
            puts("Choose 0, 1, 2, 3, or 4.");
        }
    }
    return 0;
}
