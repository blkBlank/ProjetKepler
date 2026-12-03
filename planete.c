#include "planete.h"
#include <math.h>
#include <string.h>

/* Initialise une planète avec son premier point au périhélie
   L'inclinaison en degrés permet de répartir la vitesse orbitale v0
   sur l'axe Y (cosinus) et l'axe Z (sinus).
*/
Planete initialisationPlanete(const char *nom, double masse, double perihelie, double inclinaison_degres) {
    Planete p;
    strncpy(p.nom, nom, 63);
    p.nom[63] = '\0';
    p.masse     = masse;
    p.perihelie = perihelie;
    initialisationTrajectoire(&p.traj);
    // Premier point : position au périhélie, vitesse perpendiculaire
    Point p0;
    p0.p.x = perihelie;
    p0.p.y = 0.0;
    p0.p.z = 0.0; // Position initiale sur le plan Z = 0
    // Calcul de la vitesse orbitale de base
    double v0 = sqrt(G * MASSE_SOLEIL / perihelie);
    // Conversion de l'angle d'inclinaison en radians
    double inc_rad = inclinaison_degres * M_PI / 180.0;
    p0.v.x = 0.0;
    p0.v.y = v0 * cos(inc_rad); // Vitesse projetée sur Y
    p0.v.z = v0 * sin(inc_rad); // Vitesse projetée sur Z
    p0.t = 0;
    ajouterTrajectoire(&p.traj, p0);
    return p;
}

/* Initialise la Lune en combinant la vitesse linéaire de la Terre (vy_terre)
   et sa propre vitesse orbitale autour de la Terre, inclinée en 3D.
*/
Planete initialisationLune(const char *nom, double masse, double perihelie, double vy_terre, double inclinaison_degres) {
    Planete p;
    strncpy(p.nom, nom, 63);
    p.nom[63] = '\0';
    p.masse = masse;
    p.perihelie = perihelie;
    initialisationTrajectoire(&p.traj);
    Point p0;
    p0.p.x = perihelie;
    p0.p.y = 0.0;
    p0.p.z = 0.0;
    // Vitesse orbitale propre de la Lune autour de la Terre
    double v_lune_autour_terre = sqrt(G * 5.972e24 / 3.626e8);
    double inc_rad = inclinaison_degres * M_PI / 180.0;
    p0.v.x = 0.0;
    // La Lune hérite de la vitesse de la Terre sur Y, et on ajoute sa vitesse propre inclinée
    p0.v.y = vy_terre + (v_lune_autour_terre * cos(inc_rad));
    p0.v.z = v_lune_autour_terre * sin(inc_rad);
    p0.t = 0;
    ajouterTrajectoire(&p.traj, p0);
    return p;
}




// Libère la mémoire de la trajectoire
void libererPlanete(Planete *p) {
    libererTrajectoire(&p->traj);
}