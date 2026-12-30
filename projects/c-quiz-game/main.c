#include <stdio.h>
#include <string.h>

typedef struct {
    const char *question;
    const char *options[4];
    char answer;
} Question;

int main(void) {
    const Question quiz[] = {
        {"Which header declares printf?", {"stdio.h", "stdlib.h", "string.h", "math.h"}, 'A'},
        {"Which symbol ends most C statements?", {":", ";", ".", ","}, 'B'},
        {"Which type stores a whole number?", {"float", "char", "int", "double"}, 'C'},
        {"Which loop checks its condition before each iteration?", {"do-while", "while", "switch", "goto"}, 'B'}
    };
    const int count = (int)(sizeof quiz / sizeof quiz[0]);
    int score = 0;
    char choice;

    puts("=== C Fundamentals Quiz ===");
    for (int i = 0; i < count; i++) {
        printf("\n%d. %s\n", i + 1, quiz[i].question);
        for (int j = 0; j < 4; j++) {
            printf("%c) %s\n", 'A' + j, quiz[i].options[j]);
        }
        printf("Your answer (A-D): ");
        if (scanf(" %c", &choice) != 1) {
            puts("Input error.");
            return 1;
        }
        if (choice >= 'a' && choice <= 'z') choice = (char)(choice - 'a' + 'A');
        if (choice == quiz[i].answer) {
            puts("Correct!");
            score++;
        } else {
            printf("Not quite. Correct answer: %c\n", quiz[i].answer);
        }
    }
    printf("\nFinal score: %d/%d\n", score, count);
    return 0;
}
