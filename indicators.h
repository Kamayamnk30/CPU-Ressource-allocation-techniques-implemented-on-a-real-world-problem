#ifndef INDICATORS_H
#define INDICATORS_H

#include "bloc.h"
#include "dynamic_priority.h"
#include "scheduling.h"

typedef struct AllocationResult {
    double demande_satisfaite;
    double demande_initiale;
} AllocationResult;

int compare_results(const void *a, const void *b);
double calculer_indice_gini(AllocationResult* results, int N);
void analyser_performance_dynamique(Node* all_localites_head, ServedLocalities served_results);
void analyser_performance_rr(BlocState* states, int num_blocs, double temps_simulation);

#endif