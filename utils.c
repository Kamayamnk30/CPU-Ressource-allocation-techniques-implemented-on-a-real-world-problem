#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bloc.h"

const double total_prod = 102.3;
int compteur_id = 1;


Node* init_Node(char* nom, double demande, enum groupe g, enum zone z)
{
    Node* new_node = (Node*)malloc(sizeof(Node));
    if (new_node == NULL) {
        perror("Erreur d'allocation de memoire pour Node");
        exit(EXIT_FAILURE);
    }
    
    strncpy(new_node->localite.nom, nom, 49);
    new_node->localite.nom[49] = '\0';
    new_node->localite.demande = demande;
    new_node->localite.g = g;
    new_node->localite.z = z;
    new_node->next = NULL;
    
    return new_node;
}

void repertorier_ville(Node** head, char* nom, double demande, enum groupe g, enum zone z)
{
    Node* new_node = init_Node(nom, demande, g, z);
    
    if (*head == NULL) {
        *head = new_node;
        return;
    }
    
    Node* current = *head;
    while (current->next != NULL) {
        current = current->next;
    }
    current->next = new_node;
}

void add_Localite_to_Bloc(Bloc* b, Node* loc_node)
{
    if (b == NULL || loc_node == NULL) {
        fprintf(stderr, "Erreur: Bloc ou Node NULL dans add_Localite_to_Bloc\n");
        return;
    }
    
    loc_node->next = NULL;
    
    if (b->liste_localite_head == NULL) {
        b->liste_localite_head = loc_node;
        b->demande_cumulee += loc_node->localite.demande;
        return;
    }
    
    Node* last = b->liste_localite_head;
    while (last->next != NULL) {
        last = last->next;
    }
    
    last->next = loc_node;
    b->demande_cumulee += loc_node->localite.demande;
}

Bloc* init_Bloc(Node* loc_head_initial)
{
    Bloc* new_bloc = (Bloc*)malloc(sizeof(Bloc));
    if (new_bloc == NULL) {
        perror("Erreur d'allocation de memoire pour Bloc");
        exit(EXIT_FAILURE);
    }
    
    new_bloc->bloc_id = compteur_id++;
    new_bloc->liste_localite_head = loc_head_initial;
    
    new_bloc->demande_cumulee = 0.0;
    Node* current = loc_head_initial;
    while (current != NULL) {
        new_bloc->demande_cumulee += current->localite.demande;
        current = current->next;
    }
    
    new_bloc->next = NULL;
    return new_bloc;
}

void add_Bloc_to_end(Bloc** liste_bloc_head, Bloc* b)
{
    if (b == NULL) {
        fprintf(stderr, "Erreur: Bloc NULL dans add_Bloc_to_end\n");
        return;
    }
    
    if (*liste_bloc_head == NULL) {
        *liste_bloc_head = b;
        b->next = NULL;
        return;
    }
    
    Bloc* current = *liste_bloc_head;
    while (current->next != NULL) {
        current = current->next;
    }
    
    current->next = b;
    b->next = NULL;
}

void free_localite_list(Node* head)
{
    Node* current = head;
    Node* next;
    
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
}

void free_bloc_list(Bloc* head)
{
    Bloc* current = head;
    Bloc* next;
    
    while (current != NULL) {
        next = current->next;
        free_localite_list(current->liste_localite_head);
        free(current);
        current = next;
    }
}

void afficher_localites(Node* head)
{
    printf("\n");
    printf("┌─────────────────────────────────────────────────────────────┐\n");
    printf("│              LISTE DES LOCALITÉS                            │\n");
    printf("└─────────────────────────────────────────────────────────────┘\n");
    printf("\n");
    
    Node* current = head;
    int count = 1;
    
    double demande_totale = 0.0;
    int nb_rurales = 0, nb_urbaines = 0;
    
    while (current != NULL) {
        printf("  %2d. %-20s", count++, current->localite.nom);
        printf(" | %6.2f MW | ", current->localite.demande);
        
        if (current->localite.g == industrielle)
            printf("Industrielle  | ");
        else if (current->localite.g == commerciale)
            printf("Commerciale   | ");
        else
            printf("Résidentielle | ");
        
        if (current->localite.z == rurale) {
            printf("Rurale\n");
            nb_rurales++;
        } else {
            printf("Urbaine\n");
            nb_urbaines++;
        }
        
        demande_totale += current->localite.demande;
        current = current->next;
    }
    
    printf("\n");
    printf("─────────────────────────────────────────────────────────────\n");
    printf("  Total: %d localités | Demande totale: %.2f MW\n", count-1, demande_totale);
    printf("  Zones rurales: %d | Zones urbaines: %d\n", nb_rurales, nb_urbaines);
    printf("─────────────────────────────────────────────────────────────\n");
}

void afficher_blocs(Bloc* head)
{
    printf("\n");
    printf("┌─────────────────────────────────────────────────────────────┐\n");
    printf("│                  LISTE DES BLOCS                            │\n");
    printf("└─────────────────────────────────────────────────────────────┘\n");
    
    Bloc* current = head;
    int bloc_count = 1;
    
    while (current != NULL) {
        printf("\n");
        printf("  ════════════════════════════════════════════════════════════\n");
        printf("    Bloc %d | Demande cumulée: %.2f MW                    \n", 
               current->bloc_id, current->demande_cumulee);
        printf("  ════════════════════════════════════════════════════════════\n");
        
        Node* loc = current->liste_localite_head;
        int loc_count = 1;
        
        while (loc != NULL) {
            printf("     %d. %-20s | %.2f MW | %s\n", 
                   loc_count++,
                   loc->localite.nom, 
                   loc->localite.demande,
                   (loc->localite.z == rurale ? "Rurale" : "Urbaine"));
            loc = loc->next;
        }
        
        current = current->next;
        bloc_count++;
    }
    
    printf("\n");
    printf("─────────────────────────────────────────────────────────────\n");
    printf("  Total: %d blocs créés\n", bloc_count - 1);
    printf("─────────────────────────────────────────────────────────────\n");
}

int compter_localites(Node* head)
{
    int count = 0;
    Node* current = head;
    
    while (current != NULL) {
        count++;
        current = current->next;
    }
    
    return count;
}

int compter_blocs(Bloc* head)
{
    int count = 0;
    Bloc* current = head;
    
    while (current != NULL) {
        count++;
        current = current->next;
    }
    
    return count;
}
