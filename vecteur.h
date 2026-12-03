#ifndef VRAIPROJETCIR1GROUPE2_VECTEUR_H
#define VRAIPROJETCIR1GROUPE2_VECTEUR_H

// Structure  vecteur en 3D (position, vitesse, acceleration)
typedef struct Vecteur{
    double x;
    double y;
    double z;
} Vecteur;

// Fonctions vecteur
Vecteur additionVecteur(Vecteur a, Vecteur b);
Vecteur soustractionVecteur(Vecteur a, Vecteur b);
Vecteur vecteurScalaire(Vecteur v, double s);
double  normeVecteur(Vecteur v);

// Tests simple des fonction vecteur
void Testvecteur(void);

#endif //VRAIPROJETCIR1GROUPE2_VECTEUR_H