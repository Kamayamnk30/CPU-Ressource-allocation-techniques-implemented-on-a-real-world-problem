#ifndef SCHEDULING_H
#define SCHEDULING_H

#include "bloc.h"

typedef struct BlocState {
    int bloc_id;
    double temps_activation_cumule;
    double temps_delestage_cumule;
    double demande_non_satisfaite;
} BlocState;

double get_quantum(void);
void activer_disjocteur(Bloc* b);
void desactiver_disjoncteur(Bloc** bloc_courant);
BlocState* simuler_delestage_rr(double temps_simulation, int num_blocs);
void afficher_resume_simulation(BlocState* states, int num_blocs, double temps_simulation);

#endif
