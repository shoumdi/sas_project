#ifndef PRODUIT_H
#define PRODUIT_H
typedef struct{
    int idProduit;
    char nom[50];
    char categorie[50];
    float prix;
    int stock;
    char description[100];
}Produit;

// functions
void afficherProduits(Produit *p,int size);
int getProductIndex(Produit *p,int size,int pId);
void getProductsByName(Produit *p,Produit *pList,int *pListSize,int size,char *name);
void getProductsByCat(Produit *p,Produit *pList,int *pListSize,int size,char *cat);
void sortProductsByPrice(Produit *p,int size,int decroissant);
void sortProductsByName(Produit *p,int size);
void afficherProduitDetails(Produit p);
Produit initialiserProduit(int id,char *name,char *category,float prix,int stock,char *desc);
void initialiserProduits(Produit *p);

#endif
