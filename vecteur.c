#include <math.h>
#include <stdio.h>
#include "vecteur.h"

// Addition de deux vecteurs
Vecteur additionVecteur(Vecteur a, Vecteur b) {
    Vecteur position;
    position.x = a.x + b.x;
    position.y = a.y + b.y;
    position.z = a.z + b.z;
    return position;
}

// Soustraction de deux vecteurs
Vecteur soustractionVecteur(Vecteur a, Vecteur b) {
    Vecteur position;
    position.x = a.x - b.x;
    position.y = a.y - b.y;
    position.z = a.z - b.z;
    return position;
}

// Multiplication d'un vecteur par un scalaire
Vecteur vecteurScalaire(Vecteur v, double s) {
    Vecteur position;
    position.x = v.x * s;
    position.y = v.y * s;
    position.z = v.z * s;
    return position;
}

// Norme euclidienne d'un vecteur
double normeVecteur(Vecteur v) {
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

// Tests des fonctions vecteur
void Testvecteur(void) {
    printf("Test vecteur\n");

    Vecteur a = {1.0, 2.0, 3.0};
    Vecteur b = {4.0, 5.0, 6.0};

    Vecteur s = additionVecteur(a, b);
    printf("addition      : (%.1f, %.1f, %.1f) (attendu: 5, 7, 9)\n", s.x, s.y, s.z);

    Vecteur d = soustractionVecteur(a, b);
    printf("soustraction  : (%.1f, %.1f, %.1f) (attendu: -3, -3, -3)\n", d.x, d.y, d.z);

    Vecteur m = vecteurScalaire(a, 2.0);
    printf("scalaire x2   : (%.1f, %.1f, %.1f) (attendu: 2, 4, 6)\n", m.x, m.y, m.z);

    double n = normeVecteur(a);
    printf("norme (1,2,3) : %.6f (attendu: 3.741657)\n", n);

    printf("Fin test vecteur\n\n");
}
