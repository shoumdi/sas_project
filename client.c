#include<string.h>
#include<stdio.h>
#include "client.h"

void createProfile(Client *c,int id){
    c->idClient = id;
    printf("\n\n");
    printf("saisir votre nom : ");
    scanf("%s",c->nom);
    printf("saisir votre prenom : ");
    scanf("%s",c->prenom);
    printf("\n\n");
    generateEmail(c->nom,c->prenom,c->email);
    c->solde = 0.0;
}

void generateEmail(char *nom,char *prenom, char *email){
    strcpy(email,"");
    strcat(email,nom);
    strcat(email,".");
    strcat(email,prenom);
    strcat(email,"@client.com");
}

void modifierProfil(Client *c,int hasClient){
    if(!hasClient){ printf("\n\nthere s no client yet\n\n"); return;}
    printf("enter a new name : ");
    scanf("%s",c->nom);
    printf("enter a new lastname : ");
    scanf("%s",c->prenom);
    char email[100];
    generateEmail(c->nom,c->prenom,email);
    strcpy(c->email,email);
}

void afficherProfil(Client c){
    printf("\n\n");
    printf("profile id : %d\n",c.idClient);
    printf("name : %s\n",c.nom);
    printf("lastname : %s\n",c.prenom);
    printf("email : %s\n",c.email);
    printf("email : %f\n",c.solde);
    printf("\n\n");

}

int verifySolde(float mySolde,float amount){
    if(mySolde<amount) return -1;
    return 1;
}
void showMySold(float solde){
    printf("your balance is %f\n",solde);
}
void addMoney(Client *c,int hasClient){
    if(!hasClient) {printf("\n\n there s no client yet \n\n"); return;}
    float m;
    printf("enter money : ");
    scanf("%f",&m);
    c->solde += m;
}
