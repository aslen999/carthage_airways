#include "aeroport.h"
#include <string.h>

/* tailles maximales : une de moins que dans aeroport.h, pour le '\0' */
#define FORMAT_LECTURE "%9s %3s %49s %29s %29s %9s %d"

/* Remplace le fichier par nouv.txt seulement si tout s'est bien passe.
   Sinon le fichier original reste intact. */
static int remplacer(char * filename, int ok)
{
    if(ok && rename("nouv.txt", filename)==0)
        return 1;
    remove("nouv.txt");
    return 0;
}

int ajouter(char * filename, aeroport a )
{
    FILE * f=fopen(filename, "a");
    if(f!=NULL)
    {
        fprintf(f,"%s %s %s %s %s %s %d\n",a.id,a.code_iata,a.nom,a.ville,a.pays,a.statut,a.capacite);
        fclose(f);
        return 1;
    }
    else return 0;
}

int modifier( char * filename, char * id, aeroport nouv )
{
    int tr=0,n,ok;
    aeroport a;
    FILE * f=fopen(filename, "r");
    FILE * f2=fopen("nouv.txt", "w");
    if(f!=NULL && f2!=NULL)
    {
        while((n=fscanf(f,FORMAT_LECTURE,a.id,a.code_iata,a.nom,a.ville,a.pays,a.statut,&a.capacite))==7)
        {
            if(strcmp(a.id,id)==0)
            {
                fprintf(f2,"%s %s %s %s %s %s %d\n",nouv.id,nouv.code_iata,nouv.nom,nouv.ville,nouv.pays,nouv.statut,nouv.capacite);
                tr=1;
            }
            else
                fprintf(f2,"%s %s %s %s %s %s %d\n",a.id,a.code_iata,a.nom,a.ville,a.pays,a.statut,a.capacite);
        }
        /* n==EOF : tout le fichier a ete lu, aucune ligne mal formee */
        ok=(tr==1 && n==EOF && !ferror(f) && !ferror(f2));
        fclose(f);
        if(fclose(f2)!=0) ok=0;
        tr=remplacer(filename, ok);
    }
    else
    {
        if(f!=NULL) fclose(f);
        if(f2!=NULL)
        {
            fclose(f2);
            remove("nouv.txt");
        }
    }
    return tr;
}

int supprimer(char * filename, char * id)
{
    int tr=0,n,ok;
    aeroport a;
    FILE * f=fopen(filename, "r");
    FILE * f2=fopen("nouv.txt", "w");
    if(f!=NULL && f2!=NULL)
    {
        while((n=fscanf(f,FORMAT_LECTURE,a.id,a.code_iata,a.nom,a.ville,a.pays,a.statut,&a.capacite))==7)
        {
            if(strcmp(a.id,id)==0)
                tr=1;
            else
                fprintf(f2,"%s %s %s %s %s %s %d\n",a.id,a.code_iata,a.nom,a.ville,a.pays,a.statut,a.capacite);
        }
        /* n==EOF : tout le fichier a ete lu, aucune ligne mal formee */
        ok=(tr==1 && n==EOF && !ferror(f) && !ferror(f2));
        fclose(f);
        if(fclose(f2)!=0) ok=0;
        tr=remplacer(filename, ok);
    }
    else
    {
        if(f!=NULL) fclose(f);
        if(f2!=NULL)
        {
            fclose(f2);
            remove("nouv.txt");
        }
    }
    return tr;
}

aeroport chercher(char * filename, char * id)
{
    aeroport a;
    int tr=0;
    FILE * f=fopen(filename, "r");
    memset(&a,0,sizeof(a));
    if(f!=NULL)
    {
        while(tr==0 && fscanf(f,FORMAT_LECTURE,a.id,a.code_iata,a.nom,a.ville,a.pays,a.statut,&a.capacite)==7)
        {
            if(strcmp(a.id,id)==0)
                tr=1;
        }
        fclose(f);
    }
    if(tr==0)
        strcpy(a.id,"-1");
    return a;
}

