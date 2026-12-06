#define _POSIX_C_SOURCE 200809L
#include "agenda.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define RESET "\033[0m"
#define BOLD "\033[1m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define ORANGE "\033[33m"
#define MAGENTA "\033[35m"

static const char *
color(const char *code)
{
    return isatty(STDOUT_FILENO) ? code : "";
}

static int
same_subject(const char *a, const char *b)
{
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return *a == *b;
}

static int
compare_tasks(const void *a, const void *b)
{
    const task *ta = a;
    const task *tb = b;
    int date_a = ta->year * 10000 + ta->month * 100 + ta->day;
    int date_b = tb->year * 10000 + tb->month * 100 + tb->day;

    if (ta->done != tb->done)
        return ta->done - tb->done;
    if (date_a != date_b)
        return date_a < date_b ? -1 : 1;
    return ta->id - tb->id;
}

void
print_tasks(task_list *list, const char *subject, int max_days)
{
    size_t i;
    int shown = 0;
    int todo = 0;
    int late = 0;

    qsort(list->items, list->count, sizeof(task), compare_tasks);

    printf("%s%-4s %-7s %-12s %-11s %-16s %s%s\n", color(BOLD), "#",
           "TYPE", "MATIERE", "DATE", "ECHEANCE", "DESCRIPTION", color(RESET));

    for (i = 0; i < list->count; i++) {
        const task *t = &list->items[i];
        int days = days_until(t->year, t->month, t->day);
        char status[32];
        const char *status_color;

        if (subject != NULL && !same_subject(t->subject, subject))
            continue;
        if (max_days >= 0 && (t->done || days > max_days))
            continue;

        if (t->done) {
            snprintf(status, sizeof(status), "fait");
            status_color = GREEN;
        } else if (days < 0) {
            snprintf(status, sizeof(status), "EN RETARD (%d j)", -days);
            status_color = RED;
            late++;
        } else if (days == 0) {
            snprintf(status, sizeof(status), "aujourd'hui");
            status_color = RED;
        } else if (days == 1) {
            snprintf(status, sizeof(status), "demain");
            status_color = ORANGE;
        } else {
            snprintf(status, sizeof(status), "dans %d j", days);
            status_color = days <= 3 ? ORANGE : "";
        }
        if (!t->done)
            todo++;

        printf("%-3d  %s%-7s%s %-12s %02d/%02d/%04d  %s%-16s%s %s\n", t->id,
               t->type == TYPE_EXAM ? color(MAGENTA) : "",
               t->type == TYPE_EXAM ? "exam" : "devoir",
               t->type == TYPE_EXAM ? color(RESET) : "", t->subject, t->day,
               t->month, t->year, color(status_color), status, color(RESET),
               t->desc);
        shown++;
    }

    if (shown == 0) {
        printf("Rien à afficher.\n");
        return;
    }
    printf("\n%d à faire", todo);
    if (late > 0)
        printf(", dont %s%d en retard%s", color(RED), late, color(RESET));
    printf(".\n");
}