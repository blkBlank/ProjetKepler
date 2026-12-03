#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "planete.h"
#include "physique.h"
#include "energie.h"
#include "json.h"

// Pas de temps en secondes (1 jour = 86400 s, ici on prend 1h pour que la lune ne se décroche pas de la terre)
#define PDT          3600
// Nombre de pas (24 h * 365 j * 10 ans)
#define NB_PAS      87600
// Fréquence de vérification de l'énergie (tous les 365 jours environ)
#define FREQ_ENERGIE 8760
// Nombre de planètes
#define NB_PLANETES 10

int main(void) {
    Testvecteur();
    Planete planetes[NB_PLANETES];
    // Création du soleil Soleil : masse constante, placé à l'origine, vitesse nulle
    planetes[0] = initialisationPlanete("soleil", MASSE_SOLEIL, 1.0, 0.0);
    planetes[0].traj.points[0].p.x = 0.0;
    planetes[0].traj.points[0].p.y = 0.0;
    planetes[0].traj.points[0].p.z = 0.0;
    planetes[0].traj.points[0].v.x = 0.0;
    planetes[0].traj.points[0].v.y = 0.0;
    planetes[0].traj.points[0].v.z = 0.0;
    // Création des planètes
    planetes[1] = initialisationPlanete("terre",    5.972e24, 1.471e11, 0.0);
    planetes[2] = initialisationPlanete("mercure",  3.285e23, 4.600e10, 0.0);
    planetes[3] = initialisationPlanete("saturne",  5.685e26, 1.353e12, 0.0);
    planetes[4] = initialisationPlanete("mars",     6.418e23, 2.067e11, 0.0);
    planetes[5] = initialisationPlanete("neptune",  1.024e26, 4.460e12, 0.0);
    planetes[6] = initialisationPlanete("uranus",   8.681e25, 2.735e12, 0.0);
    planetes[7] = initialisationPlanete("venus",    4.869e24, 1.075e11, 0.0);
    planetes[8] = initialisationPlanete("jupiter",  1.898e27, 7.406e11, 0.0);
    // On récupère la vitesse Y de la Terre pour la donner à la Lune
    double v_terre_y = planetes[1].traj.points[0].v.y;
    // Création de la Lune (Inclinée à 5.14 degrés par rapport à l'orbite de la Terre)
    planetes[9] = initialisationLune("lune", 7.342e22, 1.471e11 + 3.626e8, v_terre_y, 5.14);
    // EULER
    printf("Simulation Euler en cours (%d pas, pdt = %.0f s)...\n", NB_PAS, PDT);
    double e0 = energieTotale(planetes, NB_PLANETES);
    printf("Énergie initiale : %.6e J\n", e0);
    for (int pas = 0; pas < NB_PAS; pas++) {
        pasEuler(planetes, NB_PLANETES, PDT);
        // Vérification de la conservation de l'énergie
        if ((pas + 1) % FREQ_ENERGIE == 0) {
            double e = energieTotale(planetes, NB_PLANETES);
            printf("Pas %5d | t = %5.1f jours | E = %.6e J | ΔE/E0 = %.4f%%\n",
                   pas + 1,
                   (pas + 1) * PDT / 86400.0,
                   e,
                   100.0 * (e - e0) / e0);
        }
    }
    printf("Simulation terminée. %d points calculés.\n", planetes[1].traj.taille);
    // Exportation du fichier Json
    FILE *f = fopen("trajectoireEuler.json", "w");
    exporter_json(planetes, NB_PLANETES, f);
    fclose(f);
    printf("Export JSON : trajectoireEuler.json\n\n");
    // Réinitialisation des trajectoires pour éviter que les fichier suivant aient ces points
    for (int i = 0; i < NB_PLANETES; i++) {
        planetes[i].traj.taille = 1;
    }




    // EULER ASYMETRIQUE
    printf("Simulation Euler Asymétrique en cours (%d pas, pdt = %.0f s)...\n", NB_PAS, PDT);
    double e2 = energieTotale(planetes, NB_PLANETES);
    printf("Énergie initiale : %.6e J\n", e2);
    for (int pas = 0; pas < NB_PAS; pas++) {
        pasEulerAsymetrique(planetes, NB_PLANETES, PDT);
        // Vérification de la conservation de l'énergie
        if ((pas + 1) % FREQ_ENERGIE == 0) {
            double e3 = energieTotale(planetes, NB_PLANETES);
            printf("Pas %5d | t = %5.1f jours | E = %.6e J | ΔE/E0 = %.4f%%\n",
                   pas + 1,
                   (pas + 1) * PDT / 86400.0,
                   e3,
                   100.0 * (e3 - e2) / e2);
        }
    }
    printf("Simulation terminée. %d points calculés.\n", planetes[1].traj.taille);
    // Exportation du fichier Json
    FILE *f2 = fopen("trajectoireEulerAsymetrique.json", "w");
    exporter_json(planetes, NB_PLANETES, f2);
    fclose(f2);
    printf("Export JSON : trajectoireEulerAsymétrique.json\n\n");
    // Réinitialisation des trajectoires pour éviter que les fichier suivant aient ces points
    for (int i = 0; i < NB_PLANETES; i++) {
        planetes[i].traj.taille = 1;
    }





    // RUNGE KUTTA
    printf("Simulation Runge-Kutta 2 en cours (%d pas, pdt = %.0f s)...\n", NB_PAS, PDT);
    double e4 = energieTotale(planetes, NB_PLANETES);
    printf("Énergie initiale : %.6e J\n", e4);
    for (int pas = 0; pas < NB_PAS; pas++) {
        pasRungeKutta2(planetes, NB_PLANETES, PDT);
        // Vérification de la conservation de l'énergie
        if ((pas + 1) % FREQ_ENERGIE == 0) {
            double e5 = energieTotale(planetes, NB_PLANETES);
            printf("Pas %5d | t = %5.1f jours | E = %.6e J | ΔE/E0 = %.4f%%\n",
                   pas + 1,
                   (pas + 1) * PDT / 86400.0,
                   e5,
                   100.0 * (e5 - e4) / e4);
        }
    }
    printf("Simulation terminée. %d points calculés.\n", planetes[1].traj.taille);
    // Exportation du fichier Json
    FILE *f3 = fopen("trajectoireRungeKutta.json", "w");
    exporter_json(planetes, NB_PLANETES, f3);
    fclose(f3);
    printf("Export JSON : trajectoireRungeKutta.json\n\n");
    // Libération de la mémoire
    for (int i = 0; i < NB_PLANETES; i++) {
        libererPlanete(&planetes[i]);
    }
    return EXIT_SUCCESS;
}