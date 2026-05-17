#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bloc.h"
#include "priority_demand.h"
#include "dynamic_priority.h"

ServedLocalities gerer_allocation_prioritaire_zone(Node** liste_localite_head_ref)
{
    Tri_Fusion_ParZone(liste_localite_head_ref);
    
    ServedLocalities resultat;
    resultat.count = 0;
    resultat.energy_allocated = 0.0;
    resultat.energy_deficit = 0.0;
    
    double production_restante = total_prod;
    double demande_totale_non_servie = 0.0;
    
    Node* current = *liste_localite_head_ref;
    
    printf("\n### Plan d'Electrification - Modele Dynamique (Priorite Rurale) ###\n");
    printf("Production totale disponible: %.2f MW\n", total_prod);
    printf("─────────────────────────────────────────────────────────────────────\n");
    
    while (current != NULL) {
        Localite loc = current->localite;
        
        if (loc.demande <= production_restante) {
            production_restante -= loc.demande;
            resultat.energy_allocated += loc.demande;
            
            if (resultat.count < MAX_SERVED_LOCS) {
                resultat.locs[resultat.count++] = loc;
            }
            
            printf("[OK] ALIMENTEE : %-25s | Demande: %6.2f MW | Zone: %-8s | Groupe: %s\n",
                   loc.nom,
                   loc.demande,
                   (loc.z == rurale ? "Rurale" : "Urbaine"),
                   (loc.g == industrielle ? "Industrielle" :
                    loc.g == commerciale ? "Commerciale" : "Residentielle"));
        } else {
            demande_totale_non_servie += loc.demande;
            
            printf("[--] DELESTEE  : %-25s | Demande: %6.2f MW | Zone: %-8s | Groupe: %s\n",
                   loc.nom,
                   loc.demande,
                   (loc.z == rurale ? "Rurale" : "Urbaine"),
                   (loc.g == industrielle ? "Industrielle" :
                    loc.g == commerciale ? "Commerciale" : "Residentielle"));
        }
        
        current = current->next;
    }
    
    resultat.energy_deficit = demande_totale_non_servie;
    
    printf("─────────────────────────────────────────────────────────────────────\n");
    printf("Total alloué          : %.2f MW\n", resultat.energy_allocated);
    printf("Total Déficit         : %.2f MW\n", resultat.energy_deficit);
    printf("Production restante   : %.2f MW\n", production_restante);
    
    return resultat;
}

ServedLocalities gerer_allocation_prioritaire_demande(Node** liste_localite_head_ref)
{
    Tri_Fusion(liste_localite_head_ref);
    
    ServedLocalities resultat;
    resultat.count = 0;
    resultat.energy_allocated = 0.0;
    resultat.energy_deficit = 0.0;
    
    double production_restante = total_prod;
    double demande_totale_non_servie = 0.0;
    
    Node* current = *liste_localite_head_ref;
    
    printf("\n### Allocation Dynamique - Modele Prioritaire (Forte Demande) ###\n");
    printf("Production totale disponible: %.2f MW\n", total_prod);
    printf("─────────────────────────────────────────────────────────────────────\n");
    
    while (current != NULL) {
        Localite loc = current->localite;
        
        if (loc.demande <= production_restante) {
            production_restante -= loc.demande;
            resultat.energy_allocated += loc.demande;
            
            if (resultat.count < MAX_SERVED_LOCS) {
                resultat.locs[resultat.count++] = loc;
            }
            
            printf("[OK] ALIMENTEE : %-25s | Demande: %6.2f MW | Zone: %-8s | Groupe: %s\n",
                   loc.nom,
                   loc.demande,
                   (loc.z == rurale ? "Rurale" : "Urbaine"),
                   (loc.g == industrielle ? "Industrielle" :
                    loc.g == commerciale ? "Commerciale" : "Residentielle"));
        } else {
            demande_totale_non_servie += loc.demande;
            
            printf("[--] DELESTEE  : %-25s | Demande: %6.2f MW | Zone: %-8s | Groupe: %s\n",
                   loc.nom,
                   loc.demande,
                   (loc.z == rurale ? "Rurale" : "Urbaine"),
                   (loc.g == industrielle ? "Industrielle" :
                    loc.g == commerciale ? "Commerciale" : "Residentielle"));
        }
        
        current = current->next;
    }
    
    resultat.energy_deficit = demande_totale_non_servie;
    
    printf("─────────────────────────────────────────────────────────────────────\n");
    printf("Total alloué          : %.2f MW\n", resultat.energy_allocated);
    printf("Total Déficit         : %.2f MW\n", resultat.energy_deficit);
    printf("Production restante   : %.2f MW\n", production_restante);
    
    return resultat;
}
