# Agenda

Gestionnaire de devoirs et d'exams en ligne de commande, écrit en C.

## Résumé

Tous les devoirs à rendre ne sont pas forcément notés sur MyGES. J'ai donc
écrit un petit programme en C pour noter au même endroit, et rapidement depuis
le terminal, tous les devoirs et les exams à venir.

On ajoute un devoir ou un exam avec sa matière, sa date et une description. On
affiche ensuite la liste, triée par date, et on coche ce qui est fait. Tout est
enregistré dans un fichier texte : on retrouve sa liste à chaque lancement.

Ce qui est réalisé :

- ajout, affichage, suppression, et marquage fait / à faire ;
- liste triée par date, avec le nombre de jours restants avant chaque élément ;
- filtre par matière (`list maths`) ;
- vérification des entrées : dates impossibles (30 février, mois 13…), type
  inconnu, numéro inexistant ;
- **bonus :** couleurs (rouge pour les retards, orange pour ce qui arrive dans
  3 jours ou moins, vert pour ce qui est fait, exams en violet) ;
- **bonus :** commande `week`, qui montre seulement ce qu'il y a à faire dans
  les 7 prochains jours, retards compris.

## Compilation

```sh
make
```

## Utilisation

```sh
./agenda add devoir maths 2026-12-03 "Exercice 3 p.42"
./agenda add exam anglais 2026-12-10 "Contrôle unité 4"
./agenda list            # tout, trié par date
./agenda list maths      # une seule matière
./agenda week            # à faire dans les 7 prochains jours
./agenda done 1          # marquer comme fait
./agenda undo 1          # remettre à faire
./agenda remove 1        # supprimer
./agenda help
```

Les données sont enregistrées dans `agenda.txt`, une ligne par élément :

```
id;type;matiere;AAAA-MM-JJ;fait;description
```

## Organisation du code

| Fichier         | Rôle                                        |
|-----------------|---------------------------------------------|
| `src/agenda.h`  | structures et prototypes                    |
| `src/main.c`    | lecture des commandes (`argc` / `argv`)     |
| `src/storage.c` | lecture / écriture du fichier, tableau dynamique |
| `src/date.c`    | vérification des dates, jours restants      |
| `src/display.c` | tri (`qsort`), affichage en couleurs        |
