#include "bst.h"

void createBST(BST &T) {
    T.root = NULL;
}

adrBST alokasiBST(adrChild data) {
    adrBST P = new NodeBST;
    P->pemain = data;
    P->left = NULL;
    P->right = NULL;
    return P;
}

void dealokasiBST(adrBST P) {
    delete P;
}

void insertBST(adrBST &root, adrChild data) {
    if (!data) return;
    if (root == NULL) {
        root = alokasiBST(data);
    } else {
        if (data->info.poin < root->pemain->info.poin) {
            insertBST(root->left, data);
        } else if (data->info.poin > root->pemain->info.poin) {
            insertBST(root->right, data);
        } else {
            // Poin sama: urutkan berdasarkan idPemain
            if (data->info.idPemain < root->pemain->info.idPemain) {
                insertBST(root->left, data);
            } else if (data->info.idPemain > root->pemain->info.idPemain) {
                insertBST(root->right, data);
            }
        }
    }
}

adrBST searchBST(adrBST root, int poin, string idPemain) {
    adrBST curr = root;
    bool found = false;
    while (curr != NULL && !found) {
        if (curr->pemain->info.poin == poin && curr->pemain->info.idPemain == idPemain) {
            found = true;
        } else if (poin < curr->pemain->info.poin || (poin == curr->pemain->info.poin && idPemain < curr->pemain->info.idPemain)) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }
    return curr;
}

adrBST findMinBST(adrBST root) {
    adrBST curr = root;
    if (curr != NULL) {
        while (curr->left != NULL) {
            curr = curr->left;
        }
    }
    return curr;
}

adrBST findMaxBST(adrBST root) {
    adrBST curr = root;
    if (curr != NULL) {
        while (curr->right != NULL) {
            curr = curr->right;
        }
    }
    return curr;
}
