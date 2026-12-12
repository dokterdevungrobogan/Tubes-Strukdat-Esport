#include "bst.h"

void deleteBST(adrBST &root, int poin, string idPemain) {
    if (root != NULL) {
        if (poin < root->pemain->info.poin || (poin == root->pemain->info.poin && idPemain < root->pemain->info.idPemain)) {
            deleteBST(root->left, poin, idPemain);
        } else if (poin > root->pemain->info.poin || (poin == root->pemain->info.poin && idPemain > root->pemain->info.idPemain)) {
            deleteBST(root->right, poin, idPemain);
        } else {
            // Node ditemukan
            if (root->left == NULL && root->right == NULL) {
                // Kasus 1: Daun (0 anak)
                dealokasiBST(root);
                root = NULL;
            } else if (root->left == NULL) {
                // Kasus 2: 1 anak (kanan saja)
                adrBST temp = root;
                root = root->right;
                dealokasiBST(temp);
            } else if (root->right == NULL) {
                // Kasus 2: 1 anak (kiri saja)
                adrBST temp = root;
                root = root->left;
                dealokasiBST(temp);
            } else {
                // Kasus 3: 2 anak (cari successor in-order dari subtree kanan)
                adrBST successor = findMinBST(root->right);
                root->pemain = successor->pemain;
                deleteBST(root->right, successor->pemain->info.poin, successor->pemain->info.idPemain);
            }
        }
    }
}
