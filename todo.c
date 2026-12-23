
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 100
#define MAX_LEN 128
#define DB_FILE "tasks.txt"

typedef struct {
    char text[MAX_LEN];
    int done;
} Task;

static int load_tasks(Task tasks[]) {
    FILE *f = fopen(DB_FILE, "r");
    if (!f) return 0;

    int n = 0, done;
    char line[MAX_LEN + 8];

    while (n < MAX_TASKS && fgets(line, sizeof line, f)) {
        char *sep = strchr(line, '|');
        if (!sep || sscanf(line, "%d|", &done) != 1)
            continue;

        strncpy(tasks[n].text, sep + 1, MAX_LEN - 1);
        tasks[n].text[MAX_LEN - 1] = '\0';
        tasks[n].text[strcspn(tasks[n].text, "\n")] = '\0';
        tasks[n].done = done;
        n++;
    }

    fclose(f);
    return n;
}

static void save_tasks(const Task tasks[], int count) {
    FILE *f = fopen(DB_FILE, "w");
    if (!f) {
        perror("Cannot save");
        return;
    }

    for (int i = 0; i < count; i++)
        fprintf(f, "%d|%s\n", tasks[i].done, tasks[i].text);

    fclose(f);
}

static void list_tasks(const Task tasks[], int count) {
    if (count == 0) {
        puts("No tasks yet.");
        return;
    }

    for (int i = 0; i < count; i++)
        printf("%2d. [%c] %s\n", i + 1,
               tasks[i].done ? 'x' : ' ', tasks[i].text);
}

static int read_int(const char *prompt) {
    char buf[32];
    printf("%s", prompt);

    if (!fgets(buf, sizeof buf, stdin))
        return -1;

    return atoi(buf);
}

int main(void) {
    Task tasks[MAX_TASKS];
    int count = load_tasks(tasks);

    for (;;) {
        puts("\n=== TO-DO MANAGER ===");
        puts("1) List  2) Add  3) Complete  4) Delete  5) Quit");

        int choice = read_int("> ");

        if (choice == 1) {
            list_tasks(tasks, count);

        } else if (choice == 2) {
            if (count >= MAX_TASKS) {
                puts("List is full.");
                continue;
            }

            printf("Task: ");

            if (!fgets(tasks[count].text, MAX_LEN, stdin))
                continue;

            tasks[count].text[
                strcspn(tasks[count].text, "\n")
            ] = '\0';

            if (tasks[count].text[0] == '\0') {
                puts("Empty task ignored.");
                continue;
            }

            tasks[count++].done = 0;
            save_tasks(tasks, count);
            puts("Added.");

        } else if (choice == 3 || choice == 4) {
            list_tasks(tasks, count);

            int n = read_int("Task number: ");

            if (n < 1 || n > count) {
                puts("Invalid number.");
                continue;
            }

            if (choice == 3) {
                tasks[n - 1].done = 1;
            } else {
                memmove(&tasks[n - 1], &tasks[n],
                        (count - n) * sizeof(Task));
                count--;
            }

            save_tasks(tasks, count);
            puts("Done.");

        } else if (choice == 5) {
            puts("Bye!");
            return 0;

        } else {
            puts("Invalid option.");
        }
    }
}
