#include "bst.h"

void inOrder(adrBST root) {
    if (root != NULL) {
        inOrder(root->left);
        cout << "[" << root->pemain->info.idPemain << "] " << root->pemain->info.nickname
             << " - " << root->pemain->info.poin << " Poin\n";
        inOrder(root->right);
    }
}

void preOrder(adrBST root) {
    if (root != NULL) {
        cout << "[" << root->pemain->info.idPemain << "] " << root->pemain->info.nickname
             << " - " << root->pemain->info.poin << " Poin\n";
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(adrBST root) {
    if (root != NULL) {
        postOrder(root->left);
        postOrder(root->right);
        cout << "[" << root->pemain->info.idPemain << "] " << root->pemain->info.nickname
             << " - " << root->pemain->info.poin << " Poin\n";
    }
}

void reverseInOrder(adrBST root, int &rank) {
    if (root != NULL) {
        reverseInOrder(root->right, rank);
        cout << "  " << rank << ". "
             << "[" << root->pemain->info.idPemain << "] "
             << root->pemain->info.nickname << " | Role: "
             << root->pemain->info.role << " | Poin: "
             << root->pemain->info.poin << "\n";
        rank++;
        reverseInOrder(root->left, rank);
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
        cout << "Poin Terendah (Min)  : " << minNode->pemain->info.poin << " (Pemain: " << minNode->pemain->info.nickname << ")\n";
        cout << "Poin Tertinggi (Max) : " << maxNode->pemain->info.poin << " (Pemain: " << maxNode->pemain->info.nickname << ")\n";
    }
}
