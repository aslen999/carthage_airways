#include <stdio.h>
#include <string.h>
#include "aeroport.h"

int main()
{
    aeroport a1= {"A001","TUN","Tunis_Carthage","Tunis","Tunisie","Ouvert",300};
    aeroport a2= {"A002","DJE","Djerba_Zarzis","Djerba","Tunisie","Ferme",150};
    aeroport a3;
    int x;

    x=ajouter("aeroports.txt", a1);
    if(x==1)
        printf("\najout de aeroport 1 avec succes");
    else printf("\nechec ajout");
    x=ajouter("aeroports.txt", a2);
    if(x==1)
        printf("\najout de aeroport 2 avec succes");
    else printf("\nechec ajout");

    a2.capacite=200;
    x=modifier("aeroports.txt","A002",a2);
    if(x==1)
        printf("\nModification de aeroport avec succes");
    else printf("\nechec Modification");

    a3=chercher("aeroports.txt","A002");
    if(strcmp(a3.id,"-1")==0)
        printf("\nintrouvable");
    else printf("\nTrouve : %s %s capacite %d",a3.code_iata,a3.nom,a3.capacite);

    x=supprimer("aeroports.txt","A001");
    if(x==1)
        printf("\nSuppression de aeroport avec succes");
    else printf("\nechec Suppression");

    a3=chercher("aeroports.txt","A001");
    if(strcmp(a3.id,"-1")==0)
        printf("\nAeroport A001 introuvable (bien supprime)");
    printf("\n");
    return 0;
}

