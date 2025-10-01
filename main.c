#include <stdio.h>
#include <stdlib.h>
#include "client.h"
#include "produit.h"
#define MAX 10
#define PRODUCTS_SIZE 5

typedef struct{
    Produit produits[MAX];
    Client clients[MAX];
    int cId;
    int activeClientId;
    int history[20][2],nbrSold;

}DataBase;

void menuPrincipal(){
    printf("=== SYSTEME D'ACHAT CLIENT ===\n");
    printf("1-Gestion du profil client\n");
    printf("2-Gestion du solde virtuel\n");
    printf("3-Consultation des produits\n");
    printf("4-Effectuer un achat\n");
    printf("5-Mes statistiques\n");
    printf("0-Quitter l'application\n");
    printf("selectionner un nombre : ");
}

void menuGestionProfile(DataBase *db){
    system("cls");
    int choix;
    do{
        printf("=== Gestion du profil client ===\n");
        printf("1-creer un profil client\n");
        printf("2-modifier nom et prenom\n");
        printf("3-Consulter profil\n");
        printf("0-previous menu\n");
        printf("selectionner un nombre : ");
        scanf("%d",&choix);
        switch(choix){
            case 0 : return;
            case 1 : createProfile(&db->clients[db->cId++],db->cId); break;
            case 2 : modifierProfil(&db->clients[db->activeClientId],db->cId); break;
            case 3 : afficherProfil(db->clients[db->activeClientId]); break;
            default : printf("choix non trouve, ressayer!!\n"); break;
        }
    }while(choix!=0);
}
void menuGestionSolde(DataBase *db){
    system("cls");
    int choix;
    do{
        printf("=== Gestion du solde virtuel ===\n");
        printf("1-consulter votre solde\n");
        printf("2-deposer une solde\n");
        printf("0-previous menu\n");
        printf("selectionner un nombre : ");
        scanf(" %d",&choix);
        switch(choix){
            case 0 : system("cls"); return;
            case 1 : showMySold(db->clients[db->activeClientId].solde); break;
            case 2 : addMoney(&db->clients[db->activeClientId],db->cId); break;
            default : printf("choix non trouve, ressayer!!\n"); break;
        }
    }while(choix!=0);
}
void effectuerAchat(DataBase *db){
    system("cls");
    afficherProduits(db->produits,5);
    int selection;

    while(1){
    printf("\nSelectionner un produit : ");
    scanf(" %d",&selection);
    int pIndex = getProductIndex(db->produits,MAX,selection);
    if(pIndex==-1){
            char req;
        printf("\n\nproduit non existant, do you wish to try again Y/N?\n\n");
        scanf(" %c",&req);
        if(req=='y' || req=='Y') continue;
        else return;
    }else{
        int q;
        Produit produit = db->produits[pIndex];
        afficherProduitDetails(produit);
        printf("select quantity : ");
        scanf("%d",&q);
        while(q>produit.stock){
            printf("quantity unavailable, try again : ");
            scanf("%d",&q);
        }
        if(verifySolde(db->clients[db->activeClientId].solde,produit.prix*q)!=-1){
            db->clients[db->activeClientId].solde -= produit.prix*q;
            db->produits[pIndex].stock -= q;
            db->history[db->nbrSold][0] = produit.idProduit;
            db->history[db->nbrSold++][1] = q;
            printf("\n\npaiment was succeful\n\n");
            return;
        }
        printf("\n\nsold insuffisant\n\n");
    }
    }
}

void searchProduits(DataBase *db){
    system("cls");
    Produit produits[10];
    int listSize=0;
    int choix;
    do{
        printf("1-search by name\n");
        printf("2-search by category\n");
        printf("0-previous menu\n");
        printf("enter your choice : ");
        scanf("%d",&choix);
        switch(choix){
            case 0 : return;
            case 1 : {
                char name[50];
                printf("enter a product name : ");
                scanf(" %s",name);
                getProductsByName(db->produits,produits,&listSize,PRODUCTS_SIZE,name);
                while(listSize==0){
                    char c;
                    printf("empty list, do you wish to try again, Y/N? ");
                    scanf(" %c",&c);
                    if(c!='y' && c!='Y') {system("cls");return;}
                    printf("enter a product name : ");
                    scanf(" %s",name);
                    getProductsByName(db->produits,produits,&listSize,PRODUCTS_SIZE,name);
                }
                afficherProduits(produits,listSize);
                break;
            }
            case 2 : {
                char cat[50];
                printf("enter a Category : ");
                scanf(" %s",cat);
                getProductsByCat(db->produits,produits,&listSize,MAX,cat);
                while(listSize==0){
                        char c;
                    printf("empty list, do you wish to try again, Y/N? ");
                    if(c!='y' && c!='Y') return;
                    printf("enter a category : ");
                    scanf(" %s",cat);
                    getProductsByCat(db->produits,produits,&listSize,PRODUCTS_SIZE,cat);
                }
                afficherProduits(produits,listSize);
                break;
            }
            default : printf("choix non exitant, try again\n"); break;
        }
    }while(choix!=0);
}
void menuGestionProduits(DataBase *db){
    system("cls");
    int choix;
    do{
        printf("=== Catalogue des Produits ===\n");
        printf("1-Afficher catalogue\n");
        printf("2-Recherche produits\n");
        printf("3-tri produits par prix dec\n");
        printf("4-tri produits par prix croissant\n");
        printf("5-tri produits par nom\n");
        printf("0-previous menu\n");
        printf("selectionner un nombre : ");
        scanf("%d",&choix);
        switch(choix){
            case 0 : return;
            case 1 : afficherProduits(db->produits,5); break;
            case 2 : searchProduits(db); break;
            case 3 : sortProductsByPrice(db->produits,PRODUCTS_SIZE,1); break;
            case 4 : sortProductsByPrice(db->produits,PRODUCTS_SIZE,0); break;
            case 5 : sortProductsByName(db->produits,PRODUCTS_SIZE); break;
            default : printf("choix non trouve, ressayer!!\n"); break;
        }
    }while(choix!=0);
}

void statistics(DataBase db){
    char c;
    if(db.nbrSold==0) printf("\n\nno available recorde\n\n");
    else{
        printf("id\t\tquantity\t\tamount\n");
        for(int i=0;i<db.nbrSold;i++){
            int index=getProductIndex(db.produits,MAX,db.history[i][0]);
            Produit p=db.produits[index];
            printf("%d\t\t%d\t\t%f\n",p.idProduit,db.history[i][1],p.prix*db.history[i][1]);
        }
    }
    printf("press on any key to get back ");
    scanf("%c",&c);
    return;
}
int main()
{
    DataBase db;
    db.activeClientId = 0;
    db.nbrSold = 0;
    db.cId = 0;
    int choix;
    char input[50];
    initialiserProduits(db.produits);
    do{
        system("cls");
        menuPrincipal();
        fgets(input, sizeof(input), stdin);
        if (sscanf(input,"%d", &choix) != 1) {
            continue;
        }
        switch(choix){
        case 0 : return 0 ;
        case 1 : menuGestionProfile(&db); system("cls");break;
        case 2 : menuGestionSolde(&db);break;
        case 3 : menuGestionProduits(&db);break;
        case 4 : effectuerAchat(&db);break;
        case 5 : statistics(db);break;
        default : printf("choix unavilable , try again\n");
        }
    }while(choix!=0);
    return 0;
}
