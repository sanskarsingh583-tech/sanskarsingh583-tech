#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN 48
#define TOPIC_LEN 80
#define LOG_FILE "served_tickets.log"

typedef struct Ticket {
    unsigned id;
    int priority; /* 1 = priority support, 2 = standard, 3 = flexible */
    char requester[NAME_LEN];
    char topic[TOPIC_LEN];
    struct Ticket *next;
} Ticket;

static unsigned next_id = 1;
static unsigned served_count = 0;

static int read_line(const char *prompt, char *out, size_t size) {
    printf("%s", prompt);
    if (!fgets(out, (int)size, stdin)) return 0;
    out[strcspn(out, "\r\n")] = '\0';
    return out[0] != '\0';
}

static int read_number(const char *prompt, int min, int max, int *value) {
    char line[32], *end;
    long n;
    if (!read_line(prompt, line, sizeof line)) return 0;
    n = strtol(line, &end, 10);
    if (end == line || *end != '\0' || n < min || n > max) return 0;
    *value = (int)n;
    return 1;
}

/* Insert after existing tickets of equal priority to preserve FIFO order. */
static int enqueue(Ticket **head) {
    Ticket *item = calloc(1, sizeof *item);
    Ticket **cursor;
    int priority;
    if (!item) {
        perror("Could not allocate ticket");
        return 0;
    }
    if (!read_line("Requester name: ", item->requester, sizeof item->requester) ||
        !read_line("What do you need help with? ", item->topic, sizeof item->topic) ||
        !read_number("Priority (1=priority support, 2=standard, 3=flexible): ", 1, 3, &priority)) {
        puts("Ticket not added: check the text and priority.");
        free(item);
        return 0;
    }
    item->priority = priority;
    item->id = next_id++;
    cursor = head;
    while (*cursor && (*cursor)->priority <= item->priority)
        cursor = &(*cursor)->next;
    item->next = *cursor;
    *cursor = item;
    printf("Ticket #%u added to the queue.\\n", item->id);
    return 1;
}

static void show_queue(const Ticket *head) {
    unsigned position = 1;
    if (!head) {
        puts("The queue is empty.");
        return;
    }
    puts("\\nPOSITION  ID     PRIORITY  REQUESTER                 TOPIC");
    puts("--------------------------------------------------------------------------");
    while (head) {
        const char *label = head->priority == 1 ? "Priority" :
                            head->priority == 2 ? "Standard" : "Flexible";
        printf("%-9u %-6u %-9s %-25s %s\\n", position++, head->id,
               label, head->requester, head->topic);
        head = head->next;
    }
}

static void serve_next(Ticket **head) {
    Ticket *item;
    FILE *log;
    if (!*head) {
        puts("No ticket is waiting.");
        return;
    }
    item = *head;
    *head = item->next;
    log = fopen(LOG_FILE, "a");
    if (log) {
        fprintf(log, "%u|%s|%s|%d\\n", item->id, item->requester,
                item->topic, item->priority);
        fclose(log);
    } else {
        perror("Could not write service log");
    }
    printf("Now serving ticket #%u for %s (%s).\\n",
           item->id, item->requester, item->topic);
    served_count++;
    free(item);
}

static void show_metrics(const Ticket *head) {
    unsigned waiting = 0, priority = 0, standard = 0, flexible = 0;
    while (head) {
        waiting++;
        if (head->priority == 1) priority++;
        else if (head->priority == 2) standard++;
        else flexible++;
        head = head->next;
    }
    puts("\\n--- Queue snapshot ---");
    printf("Waiting: %u | Served this session: %u\\n", waiting, served_count);
    printf("Priority: %u | Standard: %u | Flexible: %u\\n",
           priority, standard, flexible);
}

static void free_queue(Ticket *head) {
    while (head) {
        Ticket *next = head->next;
        free(head);
        head = next;
    }
}

int main(void) {
    Ticket *queue = NULL;
    char line[16], *end;
    long choice;
    puts("=== CAMPUS HELP-DESK QUEUE SIMULATOR ===");
    for (;;) {
        puts("\\n1. Create support ticket");
        puts("2. View waiting queue");
        puts("3. Serve next ticket");
        puts("4. Queue metrics");
        puts("0. Exit");
        if (!read_line("Choose: ", line, sizeof line)) break;
        choice = strtol(line, &end, 10);
        if (end == line || *end != '\\0') {
            puts("Enter a menu number.");
            continue;
        }
        switch (choice) {
            case 1: enqueue(&queue); break;
            case 2: show_queue(queue); break;
            case 3: serve_next(&queue); break;
            case 4: show_metrics(queue); break;
            case 0: free_queue(queue); puts("Queue session closed."); return 0;
            default: puts("Choose an option from 0 to 4.");
        }
    }
    free_queue(queue);
    return 0;
}
