#ifndef BLOC_H
#define BLOC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern const double total_prod;
extern int compteur_id;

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
