#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WORD_LEN 64
#define MAX_TERMS 32
#define TOP_TERMS 5

typedef struct {
    char word[WORD_LEN];
    unsigned count;
} Term;

static Term terms[MAX_TERMS];
static size_t term_count = 0;

static void record_word(const char *word) {
    size_t i;
    if (!word[0]) return;
    for (i = 0; i < term_count; i++) {
        if (strcmp(terms[i].word, word) == 0) {
            terms[i].count++;
            return;
        }
    }
    if (term_count < MAX_TERMS) {
        strcpy(terms[term_count].word, word);
        terms[term_count].count = 1;
        term_count++;
    }
}

static int compare_terms(const void *a, const void *b) {
    const Term *left = a, *right = b;
    if (left->count < right->count) return 1;
    if (left->count > right->count) return -1;
    return strcmp(left->word, right->word);
}

int main(int argc, char **argv) {
    FILE *file;
    int ch, previous_was_newline = 1, line_has_content = 0;
    size_t bytes = 0, lines = 0, words = 0, line_length = 0, longest = 0;
    size_t blank_lines = 0, token_length = 0;
    char token[WORD_LEN];

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <text-file>\\n", argv[0]);
        return 2;
    }
    file = fopen(argv[1], "rb");
    if (!file) {
        perror("Could not open input file");
        return 1;
    }

    while ((ch = fgetc(file)) != EOF) {
        bytes++;
        if (ch == '\\n') {
            lines++;
            if (!line_has_content) blank_lines++;
            if (line_length > longest) longest = line_length;
            line_length = 0;
            line_has_content = 0;
            previous_was_newline = 1;
        } else {
            line_length++;
            if (!isspace((unsigned char)ch)) line_has_content = 1;
            previous_was_newline = 0;
        }

        if (isalnum((unsigned char)ch)) {
            if (token_length < WORD_LEN - 1)
                token[token_length++] = (char)tolower((unsigned char)ch);
        } else if (token_length > 0) {
            token[token_length] = '\\0';
            record_word(token);
            words++;
            token_length = 0;
        }
    }
    if (token_length > 0) {
        token[token_length] = '\\0';
        record_word(token);
        words++;
    }
    if (!previous_was_newline) {
        lines++;
        if (!line_has_content) blank_lines++;
        if (line_length > longest) longest = line_length;
    }
    fclose(file);

    qsort(terms, term_count, sizeof terms[0], compare_terms);
    puts("\\n========== TEXT SIGNAL REPORT ==========");
    printf("File: %s\\n", argv[1]);
    printf("Bytes: %zu\\nLines: %zu\\nWords: %zu\\nBlank lines: %zu\\n",
           bytes, lines, words, blank_lines);
    printf("Longest line: %zu characters\\n", longest);
    puts("\\nMost frequent retained terms:");
    if (term_count == 0) puts("  (no words found)");
    for (size_t i = 0; i < term_count && i < TOP_TERMS; i++)
        printf("  %-20s %u\\n", terms[i].word, terms[i].count);
    if (term_count == MAX_TERMS)
        puts("\\nNote: frequency table stores at most 32 distinct terms.");
    puts("=========================================");
    return 0;
}
