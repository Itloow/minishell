#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <pthread.h>
#include <fcntl.h>
#include "commandes_externes.h"

Job liste_jobs[MAX_JOBS] = {0};
pthread_mutex_t mutex_jobs = PTHREAD_MUTEX_INITIALIZER;

void executer_commande_externe(char *cmd_line) {
    char *args[64];
    int i = 0;
    char *fichier_in = NULL;
    char *fichier_out = NULL;

    char *token = strtok(cmd_line, " ");
    while (token != NULL && i < 63) {
        if (strcmp(token, "<") == 0) {
            fichier_in = strtok(NULL, " ");
        } else if (strcmp(token, ">") == 0) {
            fichier_out = strtok(NULL, " ");
        } else {
            args[i] = token;
            i++;
        }
        token = strtok(NULL, " ");
    }
    args[i] = NULL;

    if (args[0] == NULL) return;

    pid_t pid = fork();
    if (pid == -1) {
        perror("Erreur fork");
    } else if (pid == 0) {
        if (fichier_in != NULL) {
            int fd_in = open(fichier_in, O_RDONLY);
            if (fd_in < 0) {
                perror("open infile");
                exit(1);
            }
            dup2(fd_in, 0);
            close(fd_in);
        }

        if (fichier_out != NULL) {
            int fd = open(fichier_out, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd < 0) {
                perror("open");
                exit(1);
            }
            dup2(fd, 1);
            close(fd);
        }

        if (execvp(args[0], args) == -1) {
            perror("Erreur exec");
            exit(1);
        }
    } else {
        waitpid(pid, NULL, 0);
    }
}

void executer_pipe(char *cmd_gauche, char *cmd_droite) {
    char *args1[64], *args2[64];
    int i = 0;

    char *token = strtok(cmd_gauche, " ");
    while (token != NULL && i < 63) {
        args1[i++] = token;
        token = strtok(NULL, " ");
    }
    args1[i] = NULL;

    i = 0;
    token = strtok(cmd_droite, " ");
    while (token != NULL && i < 63) {
        args2[i++] = token;
        token = strtok(NULL, " ");
    }
    args2[i] = NULL;

    int fd[2];
    if (pipe(fd) == -1) {
        perror("Erreur pipe");
        return;
    }

    pid_t pid1 = fork();
    if (pid1 == -1) {
        perror("Erreur fork");
        return;
    }
    if (pid1 == 0) {
        close(fd[0]);
        dup2(fd[1], 1);
        close(fd[1]);
        execvp(args1[0], args1);
        perror("Erreur exec");
        exit(1);
    }

    pid_t pid2 = fork();
    if (pid2 == -1) {
        perror("Erreur fork");
        return;
    }
    if (pid2 == 0) {
        close(fd[1]);
        dup2(fd[0], 0);
        close(fd[0]);
        execvp(args2[0], args2);
        perror("Erreur exec");
        exit(1);
    }

    close(fd[0]);
    close(fd[1]);
    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);
}

void afficher_jobs() {
    pthread_mutex_lock(&mutex_jobs);
    int aucun = 1;
    for (int i = 0; i < MAX_JOBS; i++) {
        if (liste_jobs[i].actif) {
            printf("[%d] En cours : %s\n", i + 1, liste_jobs[i].commande);
            aucun = 0;
        }
    }
    if (aucun) printf("Aucun job en arriere-plan.\n");
    pthread_mutex_unlock(&mutex_jobs);
}

void* thread_arriere_plan(void* arg) {
    char *cmd_line = (char*)arg;

    // Enregistrer le job
    int mon_index = -1;
    pthread_mutex_lock(&mutex_jobs);
    for (int i = 0; i < MAX_JOBS; i++) {
        if (!liste_jobs[i].actif) {
            liste_jobs[i].actif = 1;
            strncpy(liste_jobs[i].commande, cmd_line, 255);
            mon_index = i;
            break;
        }
    }
    pthread_mutex_unlock(&mutex_jobs);

    printf("\n[Job %d lance : %s]\n", mon_index + 1, cmd_line);
    executer_commande_externe(cmd_line);
    printf("\n[Job %d termine : %s]\n", mon_index + 1, cmd_line);

    // Retirer le job
    if (mon_index >= 0) {
        pthread_mutex_lock(&mutex_jobs);
        liste_jobs[mon_index].actif = 0;
        pthread_mutex_unlock(&mutex_jobs);
    }

    free(cmd_line);
    pthread_exit(NULL);
}