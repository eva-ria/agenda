#include "agenda.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void
usage(void)
{
    printf("Agenda : gestionnaire de devoirs et d'exams\n\n");
    printf("Utilisation :\n");
    printf("  agenda add <devoir|exam> <matiere> <AAAA-MM-JJ> "
           "\"<description>\"\n");
    printf("  agenda list [matiere]   affiche la liste (triée par date)\n");
    printf("  agenda week             ce qu'il reste à faire dans les 7 "
           "jours\n");
    printf("  agenda done <n°>        marque un élément comme fait\n");
    printf("  agenda undo <n°>        le remet à faire\n");
    printf("  agenda remove <n°>      supprime un élément\n");
    printf("  agenda help             affiche cette aide\n");
}

static int
parse_id(const char *str)
{
    char *end;
    long value = strtol(str, &end, 10);

    if (*str == '\0' || *end != '\0' || value <= 0 || value > 1000000)
        return -1;
    return (int)value;
}

static int
cmd_add(task_list *list, int argc, char **argv)
{
    task t;

    if (argc != 6) {
        fprintf(stderr, "Utilisation : agenda add <devoir|exam> "
                        "<matiere> <AAAA-MM-JJ> \"<description>\"\n");
        return 1;
    }
    memset(&t, 0, sizeof(t));

    if (strcmp(argv[2], "devoir") == 0)
        t.type = TYPE_DEVOIR;
    else if (strcmp(argv[2], "exam") == 0)
        t.type = TYPE_EXAM;
    else {
        fprintf(stderr, "Erreur : le type doit être \"devoir\" ou \"exam\"\n");
        return 1;
    }

    if (strlen(argv[3]) == 0 || strlen(argv[3]) >= SUBJECT_MAX
        || strchr(argv[3], ';') != NULL) {
        fprintf(stderr, "Erreur : matière invalide (max %d caractères, pas "
                        "de ';')\n",
                SUBJECT_MAX - 1);
        return 1;
    }

    if (parse_date(argv[4], &t.year, &t.month, &t.day) != 0) {
        fprintf(stderr, "Erreur : date invalide, format attendu "
                        "AAAA-MM-JJ (ex : 2026-12-03)\n");
        return 1;
    }

    if (strlen(argv[5]) >= DESC_MAX || strchr(argv[5], '\n') != NULL) {
        fprintf(stderr, "Erreur : description trop longue (max %d "
                        "caractères)\n",
                DESC_MAX - 1);
        return 1;
    }

    t.id = next_id(list);
    t.done = 0;
    snprintf(t.subject, sizeof(t.subject), "%s", argv[3]);
    snprintf(t.desc, sizeof(t.desc), "%s", argv[5]);

    if (add_task(list, &t) != 0 || save_tasks(list, DATA_FILE) != 0)
        return 1;

    printf("Ajouté : n°%d, %s de %s pour le %02d/%02d/%04d\n", t.id, argv[2],
           t.subject, t.day, t.month, t.year);
    return 0;
}

static int
cmd_set_done(task_list *list, int argc, char **argv, int value)
{
    int id;
    task *t;

    if (argc != 3 || (id = parse_id(argv[2])) < 0) {
        fprintf(stderr, "Utilisation : agenda %s <n°>\n", argv[1]);
        return 1;
    }
    t = find_task(list, id);
    if (t == NULL) {
        fprintf(stderr, "Erreur : aucun élément n°%d\n", id);
        return 1;
    }
    t->done = value;
    if (save_tasks(list, DATA_FILE) != 0)
        return 1;

    printf("N°%d (%s) : %s\n", id, t->desc, value ? "fait !" : "à faire");
    return 0;
}

static int
cmd_remove(task_list *list, int argc, char **argv)
{
    int id;

    if (argc != 3 || (id = parse_id(argv[2])) < 0) {
        fprintf(stderr, "Utilisation : agenda remove <n°>\n");
        return 1;
    }
    if (remove_task(list, id) != 0) {
        fprintf(stderr, "Erreur : aucun élément n°%d\n", id);
        return 1;
    }
    if (save_tasks(list, DATA_FILE) != 0)
        return 1;

    printf("N°%d supprimé\n", id);
    return 0;
}

int
main(int argc, char **argv)
{
    task_list list;
    int ret;

    if (argc < 2 || strcmp(argv[1], "help") == 0) {
        usage();
        return argc < 2;
    }

    if (load_tasks(&list, DATA_FILE) != 0)
        return 1;

    if (strcmp(argv[1], "add") == 0) {
        ret = cmd_add(&list, argc, argv);
    } else if (strcmp(argv[1], "list") == 0) {
        print_tasks(&list, argc >= 3 ? argv[2] : NULL, -1);
        ret = 0;
    } else if (strcmp(argv[1], "week") == 0) {
        print_tasks(&list, NULL, 7);
        ret = 0;
    } else if (strcmp(argv[1], "done") == 0) {
        ret = cmd_set_done(&list, argc, argv, 1);
    } else if (strcmp(argv[1], "undo") == 0) {
        ret = cmd_set_done(&list, argc, argv, 0);
    } else if (strcmp(argv[1], "remove") == 0) {
        ret = cmd_remove(&list, argc, argv);
    } else {
        fprintf(stderr, "Commande inconnue : %s\n\n", argv[1]);
        usage();
        ret = 1;
    }

    free_tasks(&list);
    return ret;
}