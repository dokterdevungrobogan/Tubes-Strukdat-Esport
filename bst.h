#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED
#include "child.h"

// BST
typedef struct NodeBST* adrBST;
struct NodeBST {
    adrChild pemain; // MLL memiliki dan membebaskan pemain
    adrBST left;
    adrBST right;
};
struct BST {
    adrBST root;
};

// primitif BST & fungsi umum BST
void createBST(BST &T);
adrBST alokasiBST(adrChild data);
void dealokasiBST(adrBST P);

void insertBST(adrBST &root, adrChild data);
adrBST searchBST(adrBST root, int poin, string idPemain);
adrBST findMinBST(adrBST root);
adrBST findMaxBST(adrBST root);

void deleteBST(adrBST &root, int poin, string idPemain);
void inOrder(adrBST root);
void preOrder(adrBST root);
void postOrder(adrBST root);
void reverseInOrder(adrBST root, int &rank);
int getTinggiPohon(adrBST root);
int getJumlahNode(adrBST root);
void tampilkanInfoStatistikBST(BST T);

#endif // BST_H_INCLUDED
