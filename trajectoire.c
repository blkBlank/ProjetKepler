#include <stdlib.h>
#include <stdio.h>
#include "trajectoire.h"

// Initialise une trajectoire vide
void initialisationTrajectoire(Trajectoire *traj) {
    traj->capacite = 1024;
    traj->taille   = 0;
    traj->points   = (Point *)malloc(traj->capacite * sizeof(Point));
}

// Ajoute un point à la trajectoire ( et le redimensionne si besoin)
void ajouterTrajectoire(Trajectoire *traj, Point p) {
    if (traj->taille >= traj->capacite) {
        traj->capacite *= 2;
        traj->points = (Point *)realloc(traj->points, traj->capacite * sizeof(Point));
    }
    traj->points[traj->taille++] = p;
}

// Libère la mémoire
void libererTrajectoire(Trajectoire *traj) {
    free(traj->points);
    traj->points   = NULL;
    traj->taille   = 0;
    traj->capacite = 0;
}
