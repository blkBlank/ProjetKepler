#include <stdio.h>
#include "json.h"

/* Exporte les trajectoires au format JSON
   Format d'un point : [[rx, ry, rz], [vx, vy, vz], t]
   Les flottants sont en notation scientifique avec 7 chiffres significatifs.
*/
void exporter_json(Planete *planetes, int n, FILE *f) {
    fprintf(f, "{\n");
    for (int i = 0; i < n; i++) {
        Trajectoire *traj = &planetes[i].traj;
        fprintf(f, "\"%s\" : [\n", planetes[i].nom);
        for (int j = 0; j < traj->taille; j++) {
            Point *p = &traj->points[j];
            fprintf(f, "[[%.7e, %.7e, %.7e],[%.7e, %.7e, %.7e], %d]",
                    p->p.x, p->p.y, p->p.z,
                    p->v.x, p->v.y, p->v.z,
                    p->t);
            if (j < traj->taille - 1){
                fprintf(f, ",\n");
            }else{
                fprintf(f, "\n");
             }
        }
        fprintf(f, "]");
        if (i < n - 1){
            fprintf(f, "\n,\n");
        }else{
            fprintf(f, "\n");
         }
    }
    fprintf(f, "}\n");
}
