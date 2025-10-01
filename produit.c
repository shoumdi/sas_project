#include "produit.h"
#include "string.h"

void afficherProduits(Produit *p,int size){
        printf("\n\n");
    printf("\nid\tname\t\t\t\tcategory\tprix\t quantity\n");
    for(int i = 0; i<size;i++){
        Produit produit = p[i];
        printf("%d\t%s\t\t%s\t\t%f\t\t%d\n",produit.idProduit,produit.nom,produit.categorie,produit.prix,produit.stock);
    }
    printf("\n\n");
}
int getProductIndex(Produit *p,int size,int pId){
    for(int i=0;i<size;i++){
        if(p[i].idProduit==pId) return i;
    }
    return -1;
}

void getProductsByName(Produit *produits,Produit *pList,int *pListSize,int size,char *name){
    int fisrtChars = strlen(name);
    for(int i=0;i<size;i++){
        if(!strncmp(produits[i].nom,name,fisrtChars)){
            pList[*pListSize]=produits[i];
            (*pListSize)++;
        }
    }
}
void getProductsByCat(Produit *produits,Produit *pList,int *pListSize,int size,char *cat){
    int fisrtChars = strlen(cat);
    for(int i=0;i<size;i++){
        if(!strncmp(cat,produits[i].categorie,fisrtChars)) {
                pList[*pListSize]=produits[i];
                (*pListSize)++;
        }
    }
    }
void sortProductsByPrice(Produit *p,int size,int decroissant){
    for(int i=0;i<size;i++){
        for(int j=i+1;j<size;j++){
            if(decroissant && p[i].prix<p[j].prix){
                Produit aux = p[i];
                p[i]=p[j];
                p[j]=aux;
            }else if (p[i].prix>p[j].prix){
                Produit aux = p[i];
                p[i]=p[j];
                p[j]=aux;
            }
        }
    }
}
void sortProductsByName(Produit *p,int size){
for(int i=0;i<size;i++){
        for(int j=i+1;j<size;j++){
            if(strcmp(p[i].nom,p[j].nom)>0){
                Produit aux = p[i];
                p[i]=p[j];
                p[j]=aux;
            }
        }
    }
}
void afficherProduitDetails(Produit p){
    printf("product id %d\n",p.idProduit);
    printf("product name %s\n",p.nom);
    printf("product price %.2f\n",p.prix);
    printf("product quantity %d\n",p.stock);
    printf("product description %s\n",p.description);
}
Produit initialiserProduit(int id,char *name,char *category,float prix,int stock,char *desc){
    Produit p;
    p.idProduit = id;
    p.stock = stock;
    p.prix = prix;
    strcpy(p.nom,name);
    strcpy(p.categorie,category);
    strcpy(p.description,desc);
    return p;
}
void initialiserProduits(Produit *produits){
    produits[0] = initialiserProduit(0,"Ordinateur Portable","laptops",7999.00,5,"hp elitebook G582 kdkskdkskd");
    produits[1] = initialiserProduit(1,"Samsung A12","smartphones",1700.00,10,"android phone 6\126gb jdjjdjdjj ");
    produits[2] = initialiserProduit(2,"Casque Audio","electronics",120.00,30,"Casque Audio Casque Audio jdjjdjdjj ");
    produits[3] = initialiserProduit(3,"gampad","electronics",100.00,30,"gampadgampadgampadgampad jdjjdjdjj ");
    produits[4] = initialiserProduit(4,"keyboard","electronics",100.00,30,"keyboard retro eclairer jdjjdjdjj ");
}
