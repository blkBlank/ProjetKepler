#ifndef VRAIPROJETCIR1GROUPE2_PHYSIQUE_H
#define VRAIPROJETCIR1GROUPE2_PHYSIQUE_H

#include "planete.h"

// Calcule l'accélération subie par les planetes en foncyion des autres
Vecteur calculerAcceleration(Planete *planetes, int n, int idx);
// Méthode d'Euler simple
void pasEuler(Planete *planetes, int n, double pdt);
// Méthode d'Euler asymétrique
void pasEulerAsymetrique(Planete *planetes, int n, double pdt);
// Méthode de Runge-Kutta d'ordre 2
void pasRungeKutta2(Planete *planetes, int n, double pdt);

#endif
