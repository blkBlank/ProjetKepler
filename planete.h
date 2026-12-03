#ifndef VRAIPROJETCIR1GROUPE2_PLANETE_H
#define VRAIPROJETCIR1GROUPE2_PLANETE_H

#include "trajectoire.h"

// Constante gravitationnelle
#define G 6.674e-11

// Masse du Soleil (kg)
#define MASSE_SOLEIL 1.989e30

// Structure d'une planète/astre
typedef struct Planete{
    char        nom[64];
    double      masse;      // kg
    double      perihelie;  // distance minimale au Soleil (m)
    Trajectoire traj;
} Planete;

// Initialise une planète avec son premier point au périhélie et son inclinaison (en degrés)
Planete initialisationPlanete(const char *nom, double masse, double perihelie, double inclinaison_degres);

// Initialise la lune avec la vitesse d'entraînement de la Terre et son inclinaison propre (en degrés)
Planete initialisationLune(const char *nom, double masse, double perihelie, double vy_terre, double inclinaison_degres);

// Libère la mémoire de la trajectoire
void libererPlanete(Planete *p);

#endif //VRAIPROJETCIR1GROUPE2_PLANETE_H