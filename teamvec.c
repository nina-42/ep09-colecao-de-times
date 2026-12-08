#include "teamvec.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

struct teamvec {
    int size;       // Quantos times já foram inseridos.
    int capacity;   // Quantos ponteiros cabem no vetor alocado.
    Team **teams;   // Cada posição do vetor guarda um Team *.
};

TeamVec *tv_create(void) {
    TeamVec *tv = malloc(sizeof(TeamVec));
    if (tv == NULL) {
        fputs("Memoria insuficiente para criar o vetor.\n", stderr);
        exit(EXIT_FAILURE);
    }

    tv->size = 0;
    tv->capacity = 4;
    tv->teams = malloc(tv->capacity * sizeof(Team *));
    if (tv->teams == NULL) {
        free(tv);
        fputs("Memoria insuficiente para criar o vetor.\n", stderr);
        exit(EXIT_FAILURE);
    }
    return tv;
}

void tv_insert(TeamVec *tv, Team *t) {
    if (tv->size == tv->capacity) {
        if (tv->capacity > INT_MAX / 2) {
            fputs("Capacidade maxima do vetor atingida.\n", stderr);
            exit(EXIT_FAILURE);
        }

        int new_capacity = 2 * tv->capacity;
        // Só substituímos o vetor original depois de confirmar a realocação.
        Team **new_teams = realloc(tv->teams, new_capacity * sizeof(Team *));
        if (new_teams == NULL) {
            fputs("Memoria insuficiente para ampliar o vetor.\n", stderr);
            exit(EXIT_FAILURE);
        }
        tv->teams = new_teams;
        tv->capacity = new_capacity;
    }

    tv->teams[tv->size] = t;
    tv->size++;
}

int tv_size(TeamVec *tv) {
    return tv->size;
}

Team *tv_get(TeamVec *tv, int i) {
    return tv->teams[i];
}

void tv_free(TeamVec *tv) {
    for (int i = 0; i < tv->size; i++) {
        team_free(tv->teams[i]);
    }
    free(tv->teams);
    free(tv);
}
