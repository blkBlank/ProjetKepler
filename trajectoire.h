#ifndef VRAIPROJETCIR1GROUPE2_TRAJECTOIRE_H
#define VRAIPROJETCIR1GROUPE2_TRAJECTOIRE_H

#include "point.h"

// Tableau dynamique de points  pour avoir une trajectoire
typedef struct Trajectoire {
    Point *points;
    int    taille;
    int    capacite;
} Trajectoire;

void initialisationTrajectoire(Trajectoire *traj);
void ajouterTrajectoire(Trajectoire *traj, Point p);
void libererTrajectoire(Trajectoire *traj);

#endif

 //VRAIPROJETCIR1GROUPE2_TRAJECTOIRE_H