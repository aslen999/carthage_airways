#ifndef AEROPORT_H_INCLUDED
#define AEROPORT_H_INCLUDED
#include <stdio.h>

typedef struct
{
    char id[10];          
    char code_iata[4];      
    char nom[50];
    char ville[30];
    char pays[30];
    char statut[10];        
    int capacite;           
} aeroport;

int ajouter(char *, aeroport );
int modifier(char *, char *, aeroport );
int supprimer(char *, char * );
aeroport chercher(char *, char *);     

#endif

