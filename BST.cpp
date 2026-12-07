#include "esport.h"

void createBST(BST &T) {
    T.root = NULL;
}

adrBST alokasiBST(InfoPemain data) {
    adrBST P = new NodeBST;
    P->info = data;
    P->left = NULL;
    P->right = NULL;
    return P;
}

void dealokasiBST(adrBST P) {
    delete P;
}

void insertBST(adrBST &root, InfoPemain data) {
    if (root == NULL) {
        root = alokasiBST(data);
    } else {
        if (data.poin < root->info.poin) {
            insertBST(root->left, data);
        } else if (data.poin > root->info.poin) {
            insertBST(root->right, data);
        } else {
            // Poin sama: urutkan berdasarkan idPemain
            if (data.idPemain < root->info.idPemain) {
                insertBST(root->left, data);
            } else {
                insertBST(root->right, data);
            }
        }
    }
}

adrBST searchBST(adrBST root, int poin, string idPemain) {
    adrBST curr = root;
    bool found = false;
    while (curr != NULL && !found) {
        if (curr->info.poin == poin && curr->info.idPemain == idPemain) {
            found = true;
        } else if (poin < curr->info.poin || (poin == curr->info.poin && idPemain < curr->info.idPemain)) {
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

void deleteBST(adrBST &root, int poin, string idPemain) {
    if (root != NULL) {
        if (poin < root->info.poin || (poin == root->info.poin && idPemain < root->info.idPemain)) {
            deleteBST(root->left, poin, idPemain);
        } else if (poin > root->info.poin || (poin == root->info.poin && idPemain > root->info.idPemain)) {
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
                root->info = successor->info;
                deleteBST(root->right, successor->info.poin, successor->info.idPemain);
            }
        }
    }
}

void inOrder(adrBST root) {
    if (root != NULL) {
        inOrder(root->left);
        cout << "[" << root->info.idPemain << "] " << root->info.nickname
             << " - " << root->info.poin << " Poin\n";
        inOrder(root->right);
    }
}

void preOrder(adrBST root) {
    if (root != NULL) {
        cout << "[" << root->info.idPemain << "] " << root->info.nickname
             << " - " << root->info.poin << " Poin\n";
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(adrBST root) {
    if (root != NULL) {
        postOrder(root->left);
        postOrder(root->right);
        cout << "[" << root->info.idPemain << "] " << root->info.nickname
             << " - " << root->info.poin << " Poin\n";
    }
}

int getTinggiPohon(adrBST root) {
    if (root == NULL) {
        return 0;
    } else {
        int leftH = getTinggiPohon(root->left);
        int rightH = getTinggiPohon(root->right);
        if (leftH > rightH) {
            return 1 + leftH;
        } else {
            return 1 + rightH;
        }
    }
}

int getJumlahNode(adrBST root) {
    if (root == NULL) {
        return 0;
    } else {
        return 1 + getJumlahNode(root->left) + getJumlahNode(root->right);
    }
}

void tampilkanInfoStatistikBST(BST T) {
    cout << "\n=== STATISTIK BST PERINGKAT PEMAIN ===\n";
    if (T.root == NULL) {
        cout << "Pohon BST masih kosong.\n";
    } else {
        adrBST minNode = findMinBST(T.root);
        adrBST maxNode = findMaxBST(T.root);
        cout << "Jumlah Node          : " << getJumlahNode(T.root) << "\n";
        cout << "Tinggi Pohon (Height): " << getTinggiPohon(T.root) << "\n";
        cout << "Poin Terendah (Min)  : " << minNode->info.poin << " (Pemain: " << minNode->info.nickname << ")\n";
        cout << "Poin Tertinggi (Max) : " << maxNode->info.poin << " (Pemain: " << maxNode->info.nickname << ")\n";
    }
}