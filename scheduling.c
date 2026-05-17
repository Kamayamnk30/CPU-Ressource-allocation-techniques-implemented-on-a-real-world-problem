#include <stdio.h>
#include <stdlib.h>
#include "bloc.h"
#include "scheduling.h"

extern Bloc* liste_bloc_head;
extern int temps_cycle;

double get_quantum()
{
    int nb_blocs = 0;
    Bloc* bloc = liste_bloc_head;
    
    while (bloc != NULL) {
        nb_blocs++;
        bloc = bloc->next;
    }
    
    if (nb_blocs == 0) {
        fprintf(stderr, "Erreur: Aucun bloc dans la liste\n");
        return 0.0;
    }
    
    return ((double)temps_cycle / nb_blocs);
}

void activer_disjocteur(Bloc* b)
{
    if (b == NULL) {
        fprintf(stderr, "Erreur: Bloc NULL dans activer_disjocteur\n");
        return;
    }
    
    printf("Etat: ALIMENTE | ");
    printf("Bloc Actif: %d | ", b->bloc_id);
    printf("Charge: %.2f MW | ", b->demande_cumulee);
    printf("Prochain Basculement dans %.2lf heures\n", get_quantum());
}

void desactiver_disjoncteur(Bloc** bloc_courant)
{
    if (bloc_courant == NULL || *bloc_courant == NULL) {
        fprintf(stderr, "Erreur: Pointeur NULL dans desactiver_disjoncteur\n");
        return;
    }
    
    if ((*bloc_courant)->next != NULL) {
        *bloc_courant = (*bloc_courant)->next;
    } else {
        *bloc_courant = liste_bloc_head;
    }
}

BlocState* simuler_delestage_rr(double temps_simulation, int num_blocs)
{
    if (num_blocs <= 0) {
        fprintf(stderr, "Erreur: Nombre de blocs invalide\n");
        return NULL;
    }
    
    BlocState* states = (BlocState*)calloc(num_blocs, sizeof(BlocState));
    if (states == NULL) {
        perror("Erreur d'allocation pour BlocState");
        return NULL;
    }
    
    Bloc* current_bloc = liste_bloc_head;
    if (current_bloc == NULL) {
        printf("Liste de blocs vide. Simulation non effectuee.\n");
        free(states);
        return NULL;
    }
    
    double quantum = get_quantum();
    if (quantum <= 0) {
        fprintf(stderr, "Erreur: Quantum invalide\n");
        free(states);
        return NULL;
    }
    
    double temps_ecoule = 0.0;
    int cycle_id = 0;
    
    printf("\n### SIMULATION DELESTAGE ROUND ROBIN (RR) ###\n");
    printf("Temps de simulation total : %.1f heures\n", temps_simulation);
    printf("Quantum par bloc : %.2f heures\n", quantum);
    printf("Nombre de blocs : %d\n", num_blocs);
    printf("══════════════════════════════════════════════════════════════\n");
    
    Bloc* temp = liste_bloc_head;
    for (int i = 0; i < num_blocs; i++) {
        if (temp == NULL) {
            fprintf(stderr, "Erreur: Liste de blocs plus courte que prevu\n");
            free(states);
            return NULL;
        }
        states[i].bloc_id = temp->bloc_id;
        states[i].temps_activation_cumule = 0.0;
        states[i].temps_delestage_cumule = 0.0;
        states[i].demande_non_satisfaite = 0.0;
        temp = temp->next;
    }
    
    while (temps_ecoule < temps_simulation) {
        if (current_bloc == liste_bloc_head) {
            cycle_id++;
            printf("\n--- Debut du Cycle %d (Temps: %.2fh) ---\n", cycle_id, temps_ecoule);
        }
        
        double temps_activation = (temps_ecoule + quantum <= temps_simulation) 
                                   ? quantum 
                                   : (temps_simulation - temps_ecoule);
        
        activer_disjocteur(current_bloc);
        
        int bloc_index = current_bloc->bloc_id - 1;
        if (bloc_index < 0 || bloc_index >= num_blocs) {
            fprintf(stderr, "Erreur: Index de bloc invalide\n");
            free(states);
            return NULL;
        }
        
        states[bloc_index].temps_activation_cumule += temps_activation;
        
        Bloc* other_bloc = liste_bloc_head;
        while (other_bloc != NULL) {
            if (other_bloc != current_bloc) {
                int other_index = other_bloc->bloc_id - 1;
                if (other_index >= 0 && other_index < num_blocs) {
                    states[other_index].temps_delestage_cumule += temps_activation;
                    states[other_index].demande_non_satisfaite += 
                        other_bloc->demande_cumulee * temps_activation;
                }
            }
            other_bloc = other_bloc->next;
        }
        
        temps_ecoule += temps_activation;
        
        desactiver_disjoncteur(&current_bloc);
        
        if (temps_ecoule >= temps_simulation) {
            printf("\n--- Fin de la Simulation (Temps: %.2fh) ---\n", temps_ecoule);
            break;
        }
    }
    
    return states;
}

void afficher_resume_simulation(BlocState* states, int num_blocs, double temps_simulation)
{
    if (states == NULL || num_blocs <= 0) {
        fprintf(stderr, "Erreur: Parametres invalides pour afficher_resume_simulation\n");
        return;
    }
    
    printf("\n");
    printf("══════════════════════════════════════════════════════════════\n");
    printf("           RÉSUMÉ DE LA SIMULATION RR\n");
    printf("══════════════════════════════════════════════════════════════\n");
    
    for (int i = 0; i < num_blocs; i++) {
        printf("\n  Bloc %d:\n", states[i].bloc_id);
        printf("     |-- Temps actif     : %.2f h (%.1f%%)\n", 
               states[i].temps_activation_cumule,
               (states[i].temps_activation_cumule / temps_simulation) * 100.0);
        printf("     |-- Temps délésté   : %.2f h (%.1f%%)\n", 
               states[i].temps_delestage_cumule,
               (states[i].temps_delestage_cumule / temps_simulation) * 100.0);
        printf("     |-- Déficit cumulé  : %.2f MW-h\n", 
               states[i].demande_non_satisfaite);
    }
    
    printf("\n══════════════════════════════════════════════════════════════\n");
}
