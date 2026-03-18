#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include "commandes.h"
#include "commandes_externes.h"

int main() {
    char ligne[1024];
    char copie_ligne[1024];

    while (1) {
        printf("minishell> ");
        fflush(stdout);

        if (fgets(ligne, sizeof(ligne), stdin) == NULL) {
            printf("\n");
            break;
        }

        ligne[strcspn(ligne, "\n")] = 0;
        if (strlen(ligne) == 0) continue;

        strcpy(copie_ligne, ligne);

        if (ligne[0] == '!') {
            char *cmd = copie_ligne + 1;

            // Detection du pipe
            char *pipe_pos = strstr(cmd, "|");
            if (pipe_pos != NULL) {
                *pipe_pos = '\0';
                char *cmd_g = cmd;
                char *cmd_d = pipe_pos + 1;

                while (*cmd_d == ' ') cmd_d++;
                if (*cmd_d == '!') cmd_d++;

                executer_pipe(cmd_g, cmd_d);
                continue;
            }

            int longueur = strlen(cmd);

            if (longueur > 0 && cmd[longueur - 1] == '&') {
                cmd[longueur - 1] = '\0';

                char *cmd_pour_thread = malloc(strlen(cmd) + 1);
                strcpy(cmd_pour_thread, cmd);

                pthread_t tid;
                if (pthread_create(&tid, NULL, thread_arriere_plan, cmd_pour_thread) != 0) {
                    perror("Erreur thread");
                    free(cmd_pour_thread);
                }

                pthread_detach(tid);
                continue;
            }
            else {
                executer_commande_externe(cmd);
                continue;
            }
        }

        char *cmd_interne = strtok(ligne, " ");
        char *arg = strtok(NULL, " ");

        if (executer_commande_interne(cmd_interne, arg) == 0) {
            printf("Commande non reconnue.\n");
        }
    }

    return 0;
}