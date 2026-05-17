#ifndef DYNAMIC_PRIORITY_H
#define DYNAMIC_PRIORITY_H

#include "bloc.h"

#define MAX_SERVED_LOCS 100

typedef struct ServedLocalities {
    Localite locs[MAX_SERVED_LOCS];
    int count;
    double energy_allocated;
    double energy_deficit;
} ServedLocalities;

ServedLocalities gerer_allocation_prioritaire_zone(Node** liste_localite_head_ref);
ServedLocalities gerer_allocation_prioritaire_demande(Node** liste_localite_head_ref);

#endif
