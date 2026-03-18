#ifndef COMMANDES_EXTERNES_H
#define COMMANDES_EXTERNES_H

#include <pthread.h>

#define MAX_JOBS 10

typedef struct {
    int actif;
    char commande[256];
} Job;

extern Job liste_jobs[MAX_JOBS];
extern pthread_mutex_t mutex_jobs;

void executer_commande_externe(char *cmd_line);
void* thread_arriere_plan(void* arg);
void executer_pipe(char *cmd_gauche, char *cmd_droite);
void afficher_jobs();

#endif