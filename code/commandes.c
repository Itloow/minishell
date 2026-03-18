#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include "commandes.h"
#include "commandes_externes.h"

int executer_commande_interne(char *cmd, char *arg) {

    if (strcmp(cmd, "exit") == 0) {
        printf("Fermeture du MiniShell...\n");
        exit(0);
    }

    else if (strcmp(cmd, "pwd") == 0) {
        char chemin[1024];
        if (getcwd(chemin, sizeof(chemin)) != NULL) {
            printf("%s\n", chemin);
        } else {
            perror("Erreur pwd");
        }
        return 1;
    }

    else if (strcmp(cmd, "cd") == 0) {
        if (arg == NULL) {
            printf("cd: argument manquant\n");
        } else {
            if (chdir(arg) != 0) {
                perror("Erreur cd");
            }
        }
        return 1;
    }

    else if (strcmp(cmd, "mkdir") == 0) {
        if (arg == NULL) {
            printf("mkdir: argument manquant\n");
        } else {
            if (mkdir(arg, 0777) != 0) {
                perror("Erreur mkdir");
            }
        }
        return 1;
    }

    else if (strcmp(cmd, "jobs") == 0) {
        afficher_jobs();
        return 1;
    }

    return 0;
}