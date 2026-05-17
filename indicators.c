#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "bloc.h"
#include "dynamic_priority.h"
#include "scheduling.h"
#include "indicators.h"

/* Fonction de comparaison pour qsort */
int compare_results(const void *a, const void *b)
{
    AllocationResult *res_a = (AllocationResult *)a;
    AllocationResult *res_b = (AllocationResult *)b;
    
    if (res_a->demande_satisfaite < res_b->demande_satisfaite) return -1;
    if (res_a->demande_satisfaite > res_b->demande_satisfaite) return 1;
    return 0;
}

/* Calculer l'Indice de Gini */
double calculer_indice_gini(AllocationResult* results, int N)
{
    if (N <= 1) {
        return 0.0;
    }
    
    // Trier les résultats par demande satisfaite
    qsort(results, N, sizeof(AllocationResult), compare_results);
    
    // Calculer la somme des demandes satisfaites
    double sum_demande_satisfaite = 0.0;
    for (int i = 0; i < N; i++) {
        sum_demande_satisfaite += results[i].demande_satisfaite;
    }
    
    // Si la somme est zéro, Gini est indéfini
    if (sum_demande_satisfaite == 0.0) {
        return 0.0;
    }
    
    // Appliquer la formule de Gini pour des données discrètes
    // G = [ (1/N) * sum_i( (2i - N - 1) * x_i) ] / sum_i(x_i)
    double sum_numerator = 0.0;
    for (int i = 0; i < N; i++) {
        sum_numerator += (2.0 * (i + 1) - N - 1) * results[i].demande_satisfaite;
    }
    
    double G = sum_numerator / (N * sum_demande_satisfaite);
    
    return G;
}

/* Analyser les performances du modèle dynamique prioritaire */
void analyser_performance_dynamique(Node* all_localites_head, ServedLocalities served_results)
{
    // Déterminer le nombre total de localités
    int N = 0;
    Node* current = all_localites_head;
    while (current != NULL) {
        N++;
        current = current->next;
    }
    
    if (N == 0) {
        printf("Aucune localite a analyser.\n");
        return;
    }
    
    // Préparer le tableau pour le calcul de Gini
    AllocationResult* gini_data = (AllocationResult*)malloc(N * sizeof(AllocationResult));
    if (gini_data == NULL) {
        perror("Erreur d'allocation pour gini_data");
        return;
    }
    
    // Remplir le tableau avec la demande satisfaite pour chaque localité
    current = all_localites_head;
    int i = 0;
    while (current != NULL) {
        double demande_satisfaite = 0.0;
        
        // Vérifier si cette localité a été servie
        for (int j = 0; j < served_results.count; j++) {
            if (strcmp(current->localite.nom, served_results.locs[j].nom) == 0 &&
                fabs(current->localite.demande - served_results.locs[j].demande) < 0.01) {
                demande_satisfaite = current->localite.demande;
                break;
            }
        }
        
        gini_data[i].demande_satisfaite = demande_satisfaite;
        gini_data[i].demande_initiale = current->localite.demande;
        i++;
        current = current->next;
    }
    
    // CALCUL DES INDICATEURS
    
    // a) Taux de Déficit d'Énergie
    double deficit_taux = served_results.energy_deficit;
    
    // b) Indisponibilité (Taux de Localités Délestées)
    int locs_delestees = N - served_results.count;
    double taux_indisponibilite = (double)locs_delestees / N;
    
    // c) Indice de Gini
    double gini_index = calculer_indice_gini(gini_data, N);
    
    // d) Taux de couverture
    double taux_couverture = (double)served_results.count / N;
    
    // e) Demande totale
    double demande_totale = served_results.energy_allocated + deficit_taux;
    
    // AFFICHAGE DES RÉSULTATS
    printf("\n");
    printf("══════════════════════════════════════════════════════════════\n");
    printf("     INDICATEURS DE PERFORMANCE - Modèle Prioritaire\n");
    printf("══════════════════════════════════════════════════════════════\n");
    printf("\n");
    printf("   Couverture\n");
    printf("  ──────────────────────────────────────────────────────────\n");
    printf("     Nombre total de localités      : %d\n", N);
    printf("     Localités Alimentées         : %d (%.1f%%)\n", 
           served_results.count, taux_couverture * 100.0);
    printf("     Localités Délestées          : %d (%.1f%%)\n", 
           locs_delestees, taux_indisponibilite * 100.0);
    printf("\n");
    printf("   Énergie\n");
    printf("  ──────────────────────────────────────────────────────────\n");
    printf("     Demande totale                 : %.2f MW\n", demande_totale);
    printf("     Énergie allouée                : %.2f MW\n", served_results.energy_allocated);
    printf("\n");
    printf("  Indicateurs Clés\n");
    printf("  ──────────────────────────────────────────────────────────\n");
    printf("     1. Taux de Déficit              : %.2f MW\n", deficit_taux);
    printf("        (Énergie demandée non fournie)\n");
    printf("\n");
    printf("     2. Taux d'Indisponibilité       : %.2f%%\n", taux_indisponibilite * 100.0);
    printf("        (Proportion de localités délestées)\n");
    printf("\n");
    printf("     3. Indice de Gini                : %.4f\n", gini_index);
    printf("        (0 = parfaite égalité, 1 = parfaite inégalité)\n");
    
    if (gini_index < 0.3) {
        printf("        →  Distribution relativement équitable\n");
    } else if (gini_index < 0.5) {
        printf("        →  Distribution moyennement inégale\n");
    } else {
        printf("        →  Distribution très inégale\n");
    }
    
    printf("\n══════════════════════════════════════════════════════════════\n");
    
    free(gini_data);
}

/* Analyser les performances du modèle Round Robin */
void analyser_performance_rr(BlocState* states, int num_blocs, double temps_simulation)
{
    if (num_blocs == 0 || states == NULL) {
        fprintf(stderr, "Erreur: Parametres invalides pour analyser_performance_rr\n");
        return;
    }
    
    // 1. Calcul du Taux de Déficit Total
    double deficit_total = 0.0;
    for (int i = 0; i < num_blocs; i++) {
        deficit_total += states[i].demande_non_satisfaite;
    }
    
    // 2. Calcul de l'Indisponibilité Moyenne
    double indisponibilite_moyenne = 0.0;
    AllocationResult* gini_data = (AllocationResult*)malloc(num_blocs * sizeof(AllocationResult));
    if (gini_data == NULL) {
        perror("Erreur d'allocation pour gini_data (RR)");
        return;
    }
    
    for (int i = 0; i < num_blocs; i++) {
        // Indisponibilité : Temps d'interruption
        double indisponibilite_bloc = states[i].temps_delestage_cumule;
        indisponibilite_moyenne += indisponibilite_bloc;
        
        // Gini : basé sur le temps d'activation (équité)
        gini_data[i].demande_satisfaite = states[i].temps_activation_cumule;
    }
    
    indisponibilite_moyenne /= num_blocs;
    
    // 3. Indice de Gini (mesure l'équité du temps d'activation)
    double gini_index = calculer_indice_gini(gini_data, num_blocs);
    
    // 4. Calcul du taux d'indisponibilité en pourcentage
    double taux_indisponibilite_pct = (indisponibilite_moyenne / temps_simulation) * 100.0;
    
    // AFFICHAGE DES RÉSULTATS
    printf("\n");
    printf("══════════════════════════════════════════════════════════════\n");
    printf("      INDICATEURS DE PERFORMANCE - Modèle Round Robin\n");
    printf("══════════════════════════════════════════════════════════════\n");
    printf("\n");
    printf("    Paramètres de simulation\n");
    printf("  ──────────────────────────────────────────────────────────\n");
    printf("     Temps de simulation            : %.1f heures\n", temps_simulation);
    printf("     Nombre de blocs                : %d\n", num_blocs);
    printf("\n");
    printf("   Indicateurs Clés\n");
    printf("  ──────────────────────────────────────────────────────────\n");
    printf("     1. Taux de Déficit              : %.2f MW-heures\n", deficit_total);
    printf("        (Somme de l'énergie non fournie)\n");
    printf("\n");
    printf("     2. Indisponibilité Moyenne      : %.2f heures/bloc\n", indisponibilite_moyenne);
    printf("        (%.1f%% du temps total)\n", taux_indisponibilite_pct);
    printf("\n");
    printf("     3. Indice de Gini                : %.4f\n", gini_index);
    printf("        (Mesure d'équité du temps d'activation)\n");
    
    if (gini_index < 0.05) {
        printf("        →  Parfaite équité (conforme au RR)\n");
    } else if (gini_index < 0.15) {
        printf("        →  Très bonne équité\n");
    } else {
        printf("        →   Inégalité détectée (vérifier l'implémentation)\n");
    }
    
    printf("\n");
    printf("   Détails par bloc\n");
    printf("  ──────────────────────────────────────────────────────────\n");
    
    for (int i = 0; i < num_blocs; i++) {
        printf("\n     Bloc %d:\n", states[i].bloc_id);
        printf("        ├─ Temps actif     : %.2fh (%.1f%%)\n", 
               states[i].temps_activation_cumule,
               (states[i].temps_activation_cumule / temps_simulation) * 100.0);
        printf("        ├─ Temps délésté   : %.2fh (%.1f%%)\n", 
               states[i].temps_delestage_cumule,
               (states[i].temps_delestage_cumule / temps_simulation) * 100.0);
        printf("        └─ Déficit         : %.2f MW-h\n", 
               states[i].demande_non_satisfaite);
    }
    
    printf("\n══════════════════════════════════════════════════════════════\n");
    
    free(gini_data);
}
