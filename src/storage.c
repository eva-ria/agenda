#include "agenda.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int
load_tasks(task_list *list, const char *path)
{
    FILE *file;
    char line[512];

    list->items = NULL;
    list->count = 0;
    list->capacity = 0;

    file = fopen(path, "r");
    if (file == NULL) {
        if (errno == ENOENT)
            return 0;
        perror(path);
        return -1;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        task t;
        char type[16];
        int pos = 0;

        line[strcspn(line, "\n")] = '\0';
        memset(&t, 0, sizeof(t));

        if (sscanf(line, "%d;%15[^;];%31[^;];%d-%d-%d;%d;%n", &t.id, type,
                   t.subject, &t.year, &t.month, &t.day, &t.done, &pos)
                != 7
            || pos == 0)
            continue;

        t.type = (strcmp(type, "exam") == 0) ? TYPE_EXAM : TYPE_DEVOIR;
        snprintf(t.desc, sizeof(t.desc), "%s", line + pos);

        if (add_task(list, &t) != 0) {
            fclose(file);
            return -1;
        }
    }

    fclose(file);
    return 0;
}

int
save_tasks(const task_list *list, const char *path)
{
    FILE *file = fopen(path, "w");
    size_t i;

    if (file == NULL) {
        perror(path);
        return -1;
    }

    for (i = 0; i < list->count; i++) {
        const task *t = &list->items[i];

        fprintf(file, "%d;%s;%s;%04d-%02d-%02d;%d;%s\n", t->id,
                t->type == TYPE_EXAM ? "exam" : "devoir", t->subject, t->year,
                t->month, t->day, t->done, t->desc);
    }

    fclose(file);
    return 0;
}

int
add_task(task_list *list, const task *t)
{
    if (list->count == list->capacity) {
        size_t new_capacity = list->capacity == 0 ? 8 : list->capacity * 2;
        task *new_items
            = realloc(list->items, new_capacity * sizeof(*new_items));

        if (new_items == NULL) {
            fprintf(stderr, "Erreur : plus assez de mémoire\n");
            return -1;
        }
        list->items = new_items;
        list->capacity = new_capacity;
    }

    list->items[list->count] = *t;
    list->count++;
    return 0;
}

task *
find_task(task_list *list, int id)
{
    size_t i;

    for (i = 0; i < list->count; i++) {
        if (list->items[i].id == id)
            return &list->items[i];
    }
    return NULL;
}

int
remove_task(task_list *list, int id)
{
    size_t i;

    for (i = 0; i < list->count; i++) {
        if (list->items[i].id == id) {
            memmove(&list->items[i], &list->items[i + 1],
                    (list->count - i - 1) * sizeof(task));
            list->count--;
            return 0;
        }
    }
    return -1;
}

int
next_id(const task_list *list)
{
    int max = 0;
    size_t i;

    for (i = 0; i < list->count; i++) {
        if (list->items[i].id > max)
            max = list->items[i].id;
    }
    return max + 1;
}

void
free_tasks(task_list *list)
{
    free(list->items);
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}