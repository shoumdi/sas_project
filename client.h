#ifndef CLIENT_H
#define CLIENT_H

typedef struct{
    int idClient;
    char nom[50];
    char prenom[50];
    float solde;
    char email[100];
}Client;

void createProfile(Client *c,int id);
void generateEmail(char *nom,char *prenom,char *email);
void modifierProfil(Client *c,int hasClient);
void afficherProfil(Client c);
int verifySolde(float mySolde,float amount);
void showMySold(float solde);
void addMoney(Client *c,int hasClient);
#endif
