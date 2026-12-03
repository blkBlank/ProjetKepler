#include <math.h>
#include "energie.h"

// Énergie cinétique totale : Ec = 0.5 * somme(en partant de i)(mi * ||vi||²)
double energieCinetique(Planete *planetes, int n) {
    double ec = 0.0;
    for (int i = 0; i < n; i++) {
        Vecteur v = planetes[i].traj.points[planetes[i].traj.taille - 1].v;
        double norme_v = normeVecteur(v);
        ec += 0.5 * planetes[i].masse * norme_v * norme_v;
    }
    return ec;
}

// Énergie potentielle totale : Ep = -0.5 * somme(en partant de i) somme(en partant de j différent de i ) G*mi*mj / ||ri-rj||
double energiePotentielle(Planete *planetes, int n) {
    double ep = 0.0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (j != i) {
                Vecteur ri = planetes[i].traj.points[planetes[i].traj.taille - 1].p;
                Vecteur rj = planetes[j].traj.points[planetes[j].traj.taille - 1].p;
                Vecteur diff = soustractionVecteur(ri, rj);
                double  dist = normeVecteur(diff);
                ep += -G * planetes[i].masse * planetes[j].masse / dist;
            }
        }
    }
    return 0.5 * ep;
}

// Énergie totale
double energieTotale(Planete *planetes, int n) {
    return energieCinetique(planetes, n) + energiePotentielle(planetes, n);
}
