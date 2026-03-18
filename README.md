# MiniShell

Mini interpréteur de commandes développé en C dans le cadre de l'UE MI0C603T (L3 MIASHS, Université Toulouse Jean Jaurès).

## Fonctionnalités

- Exécution de commandes avec arguments
- Redirections (`<`, `>`, `>>`)
- Pipes (`|`) chaînés
- Exécution en arrière-plan (`&`) via pthreads détachés
- Commande `jobs` avec suivi des processus (protection mutex)
- Commandes internes : `cd`, `exit`, `jobs`

## Structure du dépôt

```
├── code/       # Code source C
├── rapport/    # Rapport du projet (LaTeX)
```

## Compilation et exécution

```bash
cd code
make
./minishell
```

## Contexte académique

Projet réalisé en L3 MIASHS parcours Informatique — Semestre 6 (2025-2026).
