#ifndef VRAIPROJETCIR1GROUPE2_POINT_H
#define VRAIPROJETCIR1GROUPE2_POINT_H

#include "vecteur.h"

// Un point de trajectoire
typedef struct Point{
    Vecteur p; // position
    Vecteur v; // vitesse
    int     t; // temps
} Point;

#endif //VRAIPROJETCIR1GROUPE2_POINT_H