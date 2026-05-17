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