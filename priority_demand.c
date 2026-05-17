#include <stdio.h>
#include <stdlib.h>
#include "bloc.h"
#include "priority_demand.h"

Node* NouveauNoeud(Localite loc)
{
    Node* nouveau = (Node*)malloc(sizeof(Node));
    if (nouveau == NULL) {
        perror("Erreur d'allocation de memoire pour NouveauNoeud");
        exit(EXIT_FAILURE);
    }
    nouveau->localite = loc;
    nouveau->next = NULL;
    return nouveau;
}

Node* FusionnerListes(Node* a, Node* b)
{
    Node* resultat = NULL;
    
    if (a == NULL) return b;
    if (b == NULL) return a;
    
    if (a->localite.demande >= b->localite.demande) {
        resultat = a;
        resultat->next = FusionnerListes(a->next, b);
    } else {
        resultat = b;
        resultat->next = FusionnerListes(a, b->next);
    }
    
    return resultat;
}

void DiviserListe(Node* source, Node** debut, Node** fin)
{
    Node* rapide;
    Node* lent;
    
    lent = source;
    rapide = source->next;
    
    while (rapide != NULL) {
        rapide = rapide->next;
        if (rapide != NULL) {
            lent = lent->next;
            rapide = rapide->next;
        }
    }
    
    *debut = source;
    *fin = lent->next;
    lent->next = NULL;
}

void Tri_Fusion(Node** tete_ref)
{
    Node* tete = *tete_ref;
    Node* a;
    Node* b;
    
    if ((tete == NULL) || (tete->next == NULL)) {
        return;
    }
    
    DiviserListe(tete, &a, &b);
    
    Tri_Fusion(&a);
    Tri_Fusion(&b);
    
    *tete_ref = FusionnerListes(a, b);
}

Node* FusionnerListesParZone(Node* a, Node* b)
{
    Node* resultat = NULL;
    
    if (a == NULL) return b;
    if (b == NULL) return a;
    
    int a_priority = (a->localite.z == rurale);
    int b_priority = (b->localite.z == rurale);
    
    if (a_priority > b_priority) {
        resultat = a;
        resultat->next = FusionnerListesParZone(a->next, b);
    } else if (a_priority < b_priority) {
        resultat = b;
        resultat->next = FusionnerListesParZone(a, b->next);
    } else {
        if (a->localite.demande >= b->localite.demande) {
            resultat = a;
            resultat->next = FusionnerListesParZone(a->next, b);
        } else {
            resultat = b;
            resultat->next = FusionnerListesParZone(a, b->next);
        }
    }
    
    return resultat;
}

void Tri_Fusion_ParZone(Node** tete_ref)
{
    Node* tete = *tete_ref;
    Node* a;
    Node* b;
    
    if ((tete == NULL) || (tete->next == NULL)) {
        return;
    }
    
    DiviserListe(tete, &a, &b);
    
    Tri_Fusion_ParZone(&a);
    Tri_Fusion_ParZone(&b);
    
    *tete_ref = FusionnerListesParZone(a, b);
}
