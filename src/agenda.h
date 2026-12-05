#ifndef AGENDA_H
#define AGENDA_H

#include <stddef.h>

#define DATA_FILE "agenda.txt"
#define SUBJECT_MAX 32
#define DESC_MAX 128

typedef enum { TYPE_DEVOIR, TYPE_EXAM } task_type;

typedef struct {
    int id;
    task_type type;
    char subject[SUBJECT_MAX];
    int year;
    int month;
    int day;
    int done;
    char desc[DESC_MAX];
} task;

typedef struct {
    task *items;
    size_t count;
    size_t capacity;
} task_list;

int load_tasks(task_list *list, const char *path);
int save_tasks(const task_list *list, const char *path);
int add_task(task_list *list, const task *t);
task *find_task(task_list *list, int id);
int remove_task(task_list *list, int id);
int next_id(const task_list *list);
void free_tasks(task_list *list);

int parse_date(const char *str, int *year, int *month, int *day);
int days_until(int year, int month, int day);

void print_tasks(task_list *list, const char *subject, int max_days);

#endif
