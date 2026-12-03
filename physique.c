#include <math.h>
#include "physique.h"

/*Calcule l'accélération subie par les planetes en foncyion des autres
  Formule (7) du sujet :
    a = - sum_I [ G * mI / ||IA||^3 * IA ] où IA = r_A - r_I (vecteur de I vers A)
*/

Vecteur calculerAcceleration(Planete *planetes, int n, int idx) {
    Vecteur a = {0.0, 0.0, 0.0};
    Vecteur r_idx = planetes[idx].traj.points[planetes[idx].traj.taille - 1].p;
    for (int i = 0; i < n; i++) {
        if (i != idx) {
            Vecteur r_i = planetes[i].traj.points[planetes[i].traj.taille - 1].p;
            Vecteur ia = soustractionVecteur(r_idx, r_i);
            double  norme = normeVecteur(ia);
            //évite la division par zéro
            if (norme >= 1e3){
                double  norme3 = norme * norme * norme;
                double  coeff = -G * planetes[i].masse / norme3;
                a.x += coeff * ia.x;
                a.y += coeff * ia.y;
                a.z += coeff * ia.z;
            }
        }
    }
    return a;
}





/* Méthode d'Euler simple
   Ordre :
    Calcul des accélérations depuis les positions au temps tn
    Calcul des nouvelles positions  : r(n+1) = r(n) + v(n) * pdt
    Calcul des nouvelles vitesses   : v(n+1) = v(n) + a(n) * pdt
*/
void pasEuler(Planete *planetes, int n, double pdt) {
    // Tableau temporaire des accélérations
    Vecteur acc[n];
    for (int i = 0; i < n; i++) {
        acc[i] = calculerAcceleration(planetes, n, i);
    }
    for (int i = 0; i < n; i++) {
        Point dernier = planetes[i].traj.points[planetes[i].traj.taille - 1];
        Point suivant;
        // Nouvelle position
        suivant.p = additionVecteur(dernier.p, vecteurScalaire(dernier.v, pdt));
        // Nouvelle vitesse
        suivant.v = additionVecteur(dernier.v, vecteurScalaire(acc[i], pdt));
        suivant.t = dernier.t + 1;
        ajouterTrajectoire(&planetes[i].traj, suivant);
    }
}







/*  Méthode d'Euler asymétrique
    Ordre INVERSÉ par rapport à Euler simple → trajectoire stable :
        Calcul des nouvelles positions  : r(n+1) = r(n) + v(n) * pdt
        Calcul des accélérations depuis : r(n+1)
        Calcul des nouvelles vitesses   : v(n+1) = v(n) + a(n+1) * pdt
*/
void pasEulerAsymetrique(Planete *planetes, int n, double pdt) {
    Vecteur vitesses_precedentes[n];
    for (int i = 0; i < n; i++)
        vitesses_precedentes[i] = planetes[i].traj.points[planetes[i].traj.taille - 1].v;
    for (int i = 0; i < n; i++) {
        Point dernier = planetes[i].traj.points[planetes[i].traj.taille - 1];
        Point temp;
        temp.p = additionVecteur(dernier.p, vecteurScalaire(dernier.v, pdt));
        temp.v = dernier.v;
        temp.t = dernier.t + 1;
        ajouterTrajectoire(&planetes[i].traj, temp);
    }
    for (int i = 0; i < n; i++) {
        Vecteur acc = calculerAcceleration(planetes, n, i);
        planetes[i].traj.points[planetes[i].traj.taille - 1].v =
            additionVecteur(vitesses_precedentes[i], vecteurScalaire(acc, pdt));
    }
}







/* Méthode de Runge-Kutta d'ordre 2
  Formules (19)-(24) du sujet.
*/
void pasRungeKutta2(Planete *planetes, int n, double pdt) {
    Vecteur k1r[n], k1v[n];
    Vecteur k2r[n], k2v[n];
    for (int i = 0; i < n; i++) {
        Point dernier = planetes[i].traj.points[planetes[i].traj.taille - 1];
        Vecteur acc   = calculerAcceleration(planetes, n, i);
        k1r[i] = vecteurScalaire(dernier.v, pdt);
        k1v[i] = vecteurScalaire(acc, pdt);
    }
    // Déclaration du tableau en dehors de la boucle ce qui permets que les pointeurs restent valides
    Point   points_milieu[n];
    Planete temp[n];
    for (int i = 0; i < n; i++) {
        temp[i] = planetes[i];
        Point dernier = planetes[i].traj.points[planetes[i].traj.taille - 1];
        points_milieu[i].p = additionVecteur(dernier.p, vecteurScalaire(k1r[i], 0.5));
        points_milieu[i].v = additionVecteur(dernier.v, vecteurScalaire(k1v[i], 0.5));
        points_milieu[i].t = dernier.t;
        temp[i].traj.points   = &points_milieu[i];
        temp[i].traj.taille   = 1;
        temp[i].traj.capacite = 1;
    }
    for (int i = 0; i < n; i++) {
        Vecteur acc_milieu = calculerAcceleration(temp, n, i);
        k2r[i] = vecteurScalaire(points_milieu[i].v, pdt);
        k2v[i] = vecteurScalaire(acc_milieu, pdt);
    }
    for (int i = 0; i < n; i++) {
        Point dernier = planetes[i].traj.points[planetes[i].traj.taille - 1];
        Point suivant;
        suivant.p = additionVecteur(dernier.p, k2r[i]);
        suivant.v = additionVecteur(dernier.v, k2v[i]);
        suivant.t = dernier.t + 1;
        ajouterTrajectoire(&planetes[i].traj, suivant);
    }
}