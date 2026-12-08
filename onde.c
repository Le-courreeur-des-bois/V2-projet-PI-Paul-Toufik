#include <stdbool.h>
#include <stddef.h>

#define TAILLE 8

typedef enum {
    PERSONNE = 0,
    JOUEUR_1,
    JOUEUR_2
} Proprietaire;

typedef enum {
    TERRAIN_NORMAL = 0,
    TERRAIN_BRULE,
    TERRAIN_ROCHER_EXPLOSIF,
    TERRAIN_ROCHER_INDESTRUCTIBLE
} TypeTerrain;

typedef enum {
    MECHE_NORMALE = 0,
    MECHE_HUIT_CASES,
    MECHE_ANCRE,
    MECHE_ECLAIR
} TypeMeche;

typedef struct {
    TypeTerrain terrain;
    Proprietaire proprietaire;
    TypeMeche type_meche;
    int timer;
    bool a_explose_ce_tour;
} Case;

typedef struct {
    Case grille[TAILLE][TAILLE];
    int tour_actuel;
} Partie;

bool dans_grille(int lig, int col) {
    return lig >= 0 && lig < TAILLE && col >= 0 && col < TAILLE;
}

void preparer_explosions(Partie *p) {
    if (p != NULL) {
        for (int lig = 0; lig < TAILLE; lig++) {
            for (int col = 0; col < TAILLE; col++) {
                p->grille[lig][col].a_explose_ce_tour = false;
            }
        }
    }
}

void propager_onde(Partie *p, int lig, int col, TypeMeche source) {
    if (p != NULL && dans_grille(lig, col)) {
        Proprietaire attaquant = p->grille[lig][col].proprietaire;

        const int d_lig_8[8] = {-1,  1,  0,  0, -1, -1,  1,  1};
        const int d_col_8[8] = { 0,  0, -1,  1, -1,  1, -1,  1};

        int nb_voisins = (source == MECHE_HUIT_CASES) ? 8 : 4;

        for (int i = 0; i < nb_voisins; i++) {
            int v_lig = lig + d_lig_8[i];
            int v_col = col + d_col_8[i];

            if (dans_grille(v_lig, v_col)) {
                Case *cible = &p->grille[v_lig][v_col];

                if (cible->terrain != TERRAIN_ROCHER_INDESTRUCTIBLE) {
                    if (cible->terrain == TERRAIN_ROCHER_EXPLOSIF) {
                        cible->terrain = TERRAIN_BRULE;
                        cible->proprietaire = attaquant;
                        cible->type_meche = MECHE_NORMALE;
                        cible->timer = 0;
                        cible->a_explose_ce_tour = false;
                    } else if (cible->proprietaire != PERSONNE) {
                        if (cible->proprietaire != attaquant && cible->type_meche != MECHE_ANCRE) {
                            cible->proprietaire = attaquant;
                        }
                    } else {
                        cible->terrain = TERRAIN_BRULE;
                        cible->proprietaire = attaquant;
                        cible->timer = 0;
                    }
                }
            }
        }
    }
}
