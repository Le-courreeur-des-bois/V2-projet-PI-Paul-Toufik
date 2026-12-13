#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 8

/* Affiche le plateau avec les nombres */
void afficher(int prop[N][N])
{
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            printf("%3d", prop[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

/* Robot niveau 1 : joue au hasard */
void robot1(int prop[N][N], int meche[N][N], int joueur)
{
    int x, y;

    /* on tire une case au hasard tant qu'elle n'est pas vide */
    x = rand() % N;
    y = rand() % N;
    while (prop[x][y] != 0) {
        x = rand() % N;
        y = rand() % N;
    }

    prop[x][y] = joueur;
    meche[x][y] = rand() % 3 + 1;
}

/* Robot niveau 2 : joue a cote d'un pion si possible */
void robot2(int prop[N][N], int meche[N][N], int joueur)
{
    int i, j;
    int voisin;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (prop[i][j] == 0) {
                voisin = 0;

                if (i > 0 && prop[i-1][j] > 0)     /* dessus */
                    voisin = 1;
                if (i < N-1 && prop[i+1][j] > 0)   /* dessous */
                    voisin = 1;
                if (j > 0 && prop[i][j-1] > 0)     /* gauche */
                    voisin = 1;
                if (j < N-1 && prop[i][j+1] > 0)   /* droite */
                    voisin = 1;

                if (voisin == 1) {
                    prop[i][j] = joueur;
                    meche[i][j] = rand() % 3 + 1;
                    return;   /* on a joue, on s'arrete */
                }
            }
        }
    }

    /* aucune case a cote d'un pion : on joue au hasard */
    robot1(prop, meche, joueur);
}

int main(void)
{
    int prop[N][N] = {0};
    int meche[N][N] = {0};
    int tour;

    srand(time(NULL));

    prop[2][3] = -1;   /* un rocher pour tester */

    for (tour = 1; tour <= 3; tour++) {
        robot1(prop, meche, 1);
        robot2(prop, meche, 2);
        printf("Tour %d :\n", tour);
        afficher(prop);
    }

    return 0;
}