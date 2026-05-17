#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bloc.h"
#include "priority_demand.h"
#include "dynamic_priority.h"
#include "scheduling.h"
#include "indicators.h"

// Variables globales
Bloc* liste_bloc_head = NULL;
int temps_cycle = 24; // Cycle de 24 heures

void creer_blocs_automatiques(Node* liste_localites, Bloc** liste_blocs)
{
    if (liste_localites == NULL) {
        printf("Liste de localites vide\n");
        return;
    }
    
    Node* current = liste_localites;
    Bloc* bloc_courant = NULL;
    double demande_bloc_courante = 0.0;
    
    printf("\n### Creation des Blocs ###\n");
    printf("Production maximale par bloc: %.2f MW\n", total_prod);
    printf("------------------------------------------------------\n");
    
    while (current != NULL) {
        if (bloc_courant == NULL || 
            (demande_bloc_courante + current->localite.demande) > total_prod) {
            
            if (bloc_courant != NULL) {
                printf("  Demande totale du bloc: %.2f MW\n", bloc_courant->demande_cumulee);
                printf("\n");
            }
            
            bloc_courant = init_Bloc(NULL);
            add_Bloc_to_end(liste_blocs, bloc_courant);
            demande_bloc_courante = 0.0;
            
            printf("Bloc %d cree:\n", bloc_courant->bloc_id);
        }
        
        Node* copie = init_Node(current->localite.nom, 
                                current->localite.demande,
                                current->localite.g, 
                                current->localite.z);
        
        add_Localite_to_Bloc(bloc_courant, copie);
        demande_bloc_courante += current->localite.demande;
        
        printf("  + %s (%.2f MW)\n", current->localite.nom, current->localite.demande);
        
        current = current->next;
    }
    
    if (bloc_courant != NULL) {
        printf("  Demande totale du bloc: %.2f MW\n", bloc_courant->demande_cumulee);
    }
    
    printf("------------------------------------------------------\n");
}

// Fonction pour effacer l'écran (multi-plateforme)
void clear_screen()
{
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pause_screen()
{
    printf("\n");
    printf("─────────────────────────────────────────────────────────────\n");
    printf("Appuyez sur ENTRÉE pour continuer...");
    getchar();
    getchar();
}

void afficher_menu()
{
    printf("\n");
    printf("┌─────────────────────────────────────────────────────────────┐\n");
    printf("│                                                             │\n");
    printf("│      SYSTÈME DE GESTION D'ALLOCATION ÉNERGÉTIQUE           │\n");
    printf("│         Barrage de Lagdo - Réseau Interconnecté Nord       │\n");
    printf("│                                                             │\n");
    printf("└─────────────────────────────────────────────────────────────┘\n");
    printf("\n");
    printf("  MODÈLES D'ALLOCATION\n");
    printf("  ─────────────────────────────────────────────────\n");
    printf("   1 > Modèle Prioritaire - FORTE DEMANDE\n");
    printf("   2 > Modèle Prioritaire - ZONES RURALES\n");
    printf("   3 > Modèle Équitable - ROUND ROBIN\n");
    printf("\n");
    printf("  CONSULTATION\n");
    printf("  ─────────────────────────────────────────────────\n");
    printf("   4 > Afficher les localités\n");
    printf("   5 > Afficher les blocs\n");
    printf("\n");
    printf("   0 > Quitter\n");
    printf("\n");
    printf("─────────────────────────────────────────────────────────────\n");
    printf("Votre choix: ");
}

int main()
{
    Node* liste_localites = NULL;
    
    clear_screen();
    
    printf("\n");
    printf("┌─────────────────────────────────────────────────────────────┐\n");
    printf("│                                                             │\n");
    printf("│            INITIALISATION DU SYSTÈME                        │\n");
    printf("│                                                             │\n");
    printf("└─────────────────────────────────────────────────────────────┘\n");
    printf("\n");
    printf("  Production totale disponible: %.2f MW\n", total_prod);
    printf("\n");
    printf("  Chargement des localités...\n");
    printf("\n");
    
    repertorier_ville(&liste_localites, "Garoua", 38.5, industrielle, urbaine);
    repertorier_ville(&liste_localites, "Maroua", 25.2, commerciale, urbaine);
    repertorier_ville(&liste_localites, "Ngaoundere", 22.8, industrielle, urbaine);
    repertorier_ville(&liste_localites, "Guider", 6.3, residentielle, rurale);
    repertorier_ville(&liste_localites, "Poli", 4.7, residentielle, rurale);
    repertorier_ville(&liste_localites, "Yagoua", 8.9, commerciale, urbaine);
    repertorier_ville(&liste_localites, "Mokolo", 5.2, residentielle, rurale);
    repertorier_ville(&liste_localites, "Kaele", 6.8, commerciale, rurale);
    repertorier_ville(&liste_localites, "Lagdo", 3.5, residentielle, rurale);
    repertorier_ville(&liste_localites, "Pitoa", 4.1, residentielle, rurale);
    repertorier_ville(&liste_localites, "Touboro", 3.9, residentielle, rurale);
    repertorier_ville(&liste_localites, "Figuil", 5.6, industrielle, rurale);
    repertorier_ville(&liste_localites, "Mayo-Oulo", 3.2, residentielle, rurale);
    repertorier_ville(&liste_localites, "Kousseri", 18.5, industrielle, urbaine);
    repertorier_ville(&liste_localites, "Tignere", 5.2, commerciale, rurale);
    repertorier_ville(&liste_localites, "Moujvoudaye", 2.1,residentielle, rurale);
    repertorier_ville(&liste_localites, "Waza", 3.5, residentielle, rurale);
    
    printf("  [OK] %d localités répertoriées avec succès\n", compter_localites(liste_localites));
    
    pause_screen();
    
    int choix;
    int continuer = 1;
    
    while (continuer) {
        clear_screen();
        afficher_menu();
        
        if (scanf("%d", &choix) != 1) {
            while (getchar() != '\n');
            printf("\n  [ERREUR] Entrée invalide. Veuillez entrer un nombre.\n");
            pause_screen();
            continue;
        }
        
        clear_screen();
        
        switch (choix) {
            case 1: {
                printf("\n");
                printf("┌─────────────────────────────────────────────────────────────┐\n");
                printf("│        MODÈLE PRIORITAIRE - FORTE DEMANDE                  │\n");
                printf("└─────────────────────────────────────────────────────────────┘\n");
                
                Node* copie_liste = NULL;
                Node* current = liste_localites;
                while (current != NULL) {
                    repertorier_ville(&copie_liste, 
                                    current->localite.nom,
                                    current->localite.demande,
                                    current->localite.g,
                                    current->localite.z);
                    current = current->next;
                }
                
                ServedLocalities resultat = gerer_allocation_prioritaire_demande(&copie_liste);
                analyser_performance_dynamique(liste_localites, resultat);
                
                free_localite_list(copie_liste);
                pause_screen();
                break;
            }
            
            case 2: {
                printf("\n");
                printf("┌─────────────────────────────────────────────────────────────┐\n");
                printf("│        MODÈLE PRIORITAIRE - ZONES RURALES                  │\n");
                printf("└─────────────────────────────────────────────────────────────┘\n");
                
                Node* copie_liste = NULL;
                Node* current = liste_localites;
                while (current != NULL) {
                    repertorier_ville(&copie_liste, 
                                    current->localite.nom,
                                    current->localite.demande,
                                    current->localite.g,
                                    current->localite.z);
                    current = current->next;
                }
                
                ServedLocalities resultat = gerer_allocation_prioritaire_zone(&copie_liste);
                analyser_performance_dynamique(liste_localites, resultat);
                
                free_localite_list(copie_liste);
                pause_screen();
                break;
            }
            
            case 3: {
                printf("\n");
                printf("┌─────────────────────────────────────────────────────────────┐\n");
                printf("│        MODÈLE ÉQUITABLE - ROUND ROBIN                      │\n");
                printf("└─────────────────────────────────────────────────────────────┘\n");
                
                if (liste_bloc_head != NULL) {
                    free_bloc_list(liste_bloc_head);
                    liste_bloc_head = NULL;
                    compteur_id = 1;
                }
                
                creer_blocs_automatiques(liste_localites, &liste_bloc_head);
                
                int nb_blocs = compter_blocs(liste_bloc_head);
                printf("\n  [OK] %d blocs créés avec succès\n", nb_blocs);
                
                double duree_simulation;
                printf("\n─────────────────────────────────────────────────────────────\n");
                printf("  Durée de la simulation (en heures): ");
                if (scanf("%lf", &duree_simulation) != 1 || duree_simulation <= 0) {
                    printf("\n  [ATTENTION] Durée invalide. Utilisation de 168h (1 semaine).\n");
                    duree_simulation = 168.0;
                    while (getchar() != '\n');
                }
                printf("─────────────────────────────────────────────────────────────\n");
                
                BlocState* states = simuler_delestage_rr(duree_simulation, nb_blocs);
                
                if (states != NULL) {
                    afficher_resume_simulation(states, nb_blocs, duree_simulation);
                    analyser_performance_rr(states, nb_blocs, duree_simulation);
                    free(states);
                }
                
                pause_screen();
                break;
            }
            
            case 4: {
                afficher_localites(liste_localites);
                pause_screen();
                break;
            }
            
            case 5: {
                if (liste_bloc_head == NULL) {
                    printf("\n");
                    printf("┌─────────────────────────────────────────────────────────────┐\n");
                    printf("│                                                             │\n");
                    printf("│  [ATTENTION] Aucun bloc créé                               │\n");
                    printf("│                                                             │\n");
                    printf("│  Veuillez d'abord exécuter le modèle Round Robin (option 3)│\n");
                    printf("│                                                             │\n");
                    printf("└─────────────────────────────────────────────────────────────┘\n");
                } else {
                    afficher_blocs(liste_bloc_head);
                }
                pause_screen();
                break;
            }
            
            case 0: {
                continuer = 0;
                printf("\n");
                printf("┌─────────────────────────────────────────────────────────────┐\n");
                printf("│                                                             │\n");
                printf("│              FIN DE L'EXECUTION                             │\n");
                printf("│                                                             │\n");
                printf("│                                                             │\n");
                printf("└─────────────────────────────────────────────────────────────┘\n");
                printf("\n");
                break;
            }
            
            default: {
                printf("\n");
                printf("┌─────────────────────────────────────────────────────────────┐\n");
                printf("│                                                             │\n");
                printf("│  [ERREUR] Choix invalide                                    │\n");
                printf("│                                                             │\n");
                printf("│  Veuillez choisir une option entre 0 et 5                  │\n");
                printf("│                                                             │\n");
                printf("└─────────────────────────────────────────────────────────────┘\n");
                pause_screen();
                break;
            }
        }
    }
    
    free_localite_list(liste_localites);
    if (liste_bloc_head != NULL) {
        free_bloc_list(liste_bloc_head);
    }
    
    return 0;
}
