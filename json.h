#ifndef VRAIPROJETCIR1GROUPE2_JSON_H
#define VRAIPROJETCIR1GROUPE2_JSON_H

#include <stdio.h>
#include "planete.h"

// Exporte les trajectoires des planètes au format JSON
void exporter_json(Planete *planetes, int n, FILE *f);

#endif //VRAIPROJETCIR1GROUPE2_JSON_H