#ifndef BLOC_H
#define BLOC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const double total_prod = 102.3;
int compteur_id = 1;

// Énumérations
typedef enum groupe {
    industrielle,
    commerciale,
    residentielle
} groupe;

typedef enum zone {
    rurale,
    urbaine
} zone;

// Structures
typedef struct Localite {
    char nom[50];
    double demande; // en Mega watts
    enum groupe g;
    enum zone z;
} Localite;

typedef struct Node {
    Localite localite;
    struct Node *next;
} Node;

typedef struct Bloc {
    int bloc_id;
    Node* liste_localite_head;
    double demande_cumulee;
    struct Bloc *next;
} Bloc;

// Déclarations de fonctions (définies dans utils.c)
Node* init_Node(char* nom, double demande, enum groupe g, enum zone z);
void repertorier_ville(Node** head, char* nom, double demande, enum groupe g, enum zone z);
void add_Localite_to_Bloc(Bloc *b, Node *loc_node);
Bloc* init_Bloc(Node* liste_localite_head);
void add_Bloc_to_end(Bloc** liste_bloc_head, Bloc* b);
void free_localite_list(Node* head);
void free_bloc_list(Bloc* head);
void afficher_localites(Node* head);
void afficher_blocs(Bloc* head);
int compter_localites(Node* head);
int compter_blocs(Bloc* head);

#endif

// ============================================================
// priority_demand.h - Tri des localités
// ============================================================
#ifndef PRIORITY_DEMAND_H
#define PRIORITY_DEMAND_H

#include "bloc.h"

Node* NouveauNoeud(Localite loc);
Node* FusionnerListes(Node* a, Node* b);
void DiviserListe(Node* source, Node** debut, Node** fin);
void Tri_Fusion(Node** tete_ref);
Node* FusionnerListesParZone(Node* a, Node* b);
void Tri_Fusion_ParZone(Node** tete_ref);

#endif

// ============================================================
// dynamic_priority.h - Allocation prioritaire
// ============================================================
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

// ============================================================
// scheduling.h - Délestage Round Robin
// ============================================================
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

// ============================================================
// indicators.h - Calcul des indicateurs de performance
// ============================================================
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