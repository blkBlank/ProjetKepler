#ifndef VRAIPROJETCIR1GROUPE2_ENERGIE_H
#define VRAIPROJETCIR1GROUPE2_ENERGIE_H

#include "planete.h"

// Énergie cinétique totale du système : Ec = 0.5 * somme(mi * ||vi||²)
double energieCinetique(Planete *planetes, int n);

// Énergie potentielle totale : Ep = -0.5 * somme(indice i) somme(indice {j!=i}) G*mi*mj / ||ri-rj||
double energiePotentielle(Planete *planetes, int n);

// Énergie totale (censer être constante)
double energieTotale(Planete *planetes, int n);

#endif //VRAIPROJETCIR1GROUPE2_ENERGIE_H