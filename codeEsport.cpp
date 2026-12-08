#include "esport.h"

// adt
void createListParent(ListParent &LP) {
    LP.first = NULL;
}
void createListChild(ListChild &LC) {
    LC.first = NULL;
}

adrParent alokasiParent(InfoTim data) {
    adrParent P = new ElmParent;
    P->info = data;
    P->next = NULL;
    createListChild(P->players);
    return P;
}

adrChild alokasiChild(InfoPemain data) {
    adrChild C = new ElmChild;
    C->info = data;
    C->next = NULL;
    return C;
}

void dealokasiParent(adrParent P) {
    delete P;
}

void dealokasiChild(adrChild C) {
    delete C;
}
//fungsi umum insert
void insertFirstParent(ListParent &LP, adrParent P) {
    if (LP.first == NULL) {
        LP.first = P;
    } else {
        P->next = LP.first;
        LP.first = P;
    }
}

void insertLastChild(ListChild &LC, adrChild C) {
    if (LC.first == NULL) {
        LC.first = C;
    } else {
        adrChild q = LC.first;
        while (q->next != NULL) {
            q = q->next;
        }
        q->next = C;
    }
}

void hubungkanPemainKeTim(ListParent &LP, string namaTim, adrChild C) {
    adrParent P = findParent(LP, namaTim);
    if (P != NULL) {
        insertLastChild(P->players, C);
    } else {
        cout << "[Error] tim " << namaTim << " tidak ditemukan!\n";
    }
}

// fungsi pengecekan dan pencarian
adrParent findParent(ListParent LP, string namaTim) {
    adrParent p = LP.first;
    bool found = false;
    while (p != NULL && !found) {
        if (p->info.namaTim == namaTim) {
            found = true;
        } else {
            p = p->next;
        }
    }
    return p;
}

adrChild findChildInTeam(ListChild LC, string idPemain) {
    adrChild c = LC.first;
    bool found = false;
    while (c != NULL && !found) {
        if (c->info.idPemain == idPemain) {
            found = true;
        } else {
            c = c->next;
        }
    }
    return c;
}

adrChild findChildGlobal(ListParent LP, string idPemain, adrParent &parentFound) {
    adrParent p = LP.first;
    adrChild c = NULL;
    bool found = false;
    while (p != NULL && !found) {
        c = findChildInTeam(p->players, idPemain);
        if (c != NULL) {
            found = true;
            parentFound = p;
        } else {
            p = p->next;
        }
    }
    if (!found) {
        parentFound = NULL;
    }
    return c;
}

bool isBerelasi(ListParent LP, string namaTim, string idPemain) {
    adrParent P = findParent(LP, namaTim);
    bool relasi = false;
    if (P != NULL) {
        adrChild C = findChildInTeam(P->players, idPemain);
        if (C != NULL) {
            relasi = true;
        }
    }
    return relasi;
}

// fungsi menampilkan data
void printAllParentAndChild(ListParent LP) {
    adrParent p = LP.first;
    if (p == NULL) {
        cout << "(Data tim kosong)\n";
    }
    while (p != NULL) {
        cout << "====================================================\n";
        cout << "Tim      : " << p->info.namaTim << "\n";
        cout << "Kampus   : " << p->info.asalKampus << "\n";
        cout << "Pelatih  : " << p->info.pelatih << "\n";
        cout << "Daftar Pemain:\n";
        adrChild c = p->players.first;
        if (c == NULL) {
            cout << "  (Belum memiliki pemain)\n";
        }
        while (c != NULL) {
            cout << "  - [" << c->info.idPemain << "] "
                 << c->info.nickname << " | Role: "
                 << c->info.role << " | Poin: "
                 << c->info.poin << "\n";
            c = c->next;
        }
        p = p->next;
    }
    cout << "====================================================\n";
}

void printAllChildAndParent(ListParent LP) {
    adrParent p = LP.first;
    bool hasChild = false;
    cout << "----------------------------------------------------------------------\n";
    cout << "ID Pemain | Nickname        | Role       | Poin | Tim         \n";
    cout << "----------------------------------------------------------------------\n";
    while (p != NULL) {
        adrChild c = p->players.first;
        while (c != NULL) {
            hasChild = true;
            cout << c->info.idPemain << "\t  | "
                 << c->info.nickname << "\t| "
                 << c->info.role << "\t| "
                 << c->info.poin << "\t| "
                 << p->info.namaTim << " (" << p->info.asalKampus << ")\n";
            c = c->next;
        }
        p = p->next;
    }
    if (!hasChild) {
        cout << "(Belum ada data pemain)\n";
    }
    cout << "----------------------------------------------------------------------\n";
}

//menghitung
int countChildOfParent(ListParent LP, string namaTim) {
    adrParent p = findParent(LP, namaTim);
    int count = 0;
    if (p != NULL) {
        adrChild c = p->players.first;
        while (c != NULL) {
            count++;
            c = c->next;
        }
    }
    return count;
}

int countParentOfChild(ListParent LP, string idPemain) {
    adrParent p = NULL;
    adrChild c = findChildGlobal(LP, idPemain, p);
    if (c != NULL && p != NULL) {
        return 1;
    }
    return 0;
}

void tambahPoinPemain(ListParent &LP, BST &T, string idPemain, int tambahanPoin) {
    adrParent parent = NULL;
    adrChild c = findChildGlobal(LP, idPemain, parent);
    if (c != NULL) {
        int poinLama = c->info.poin;
        deleteBST(T.root, poinLama, c->info.idPemain);
        c->info.poin = c->info.poin + tambahanPoin;
        insertBST(T.root, c->info);
        cout << "[Sukses] Poin pemain " << c->info.nickname
             << " diperbarui dari " << poinLama << " menjadi "
             << c->info.poin << " (BST berhasil diupdate).\n";
    } else {
        cout << "[Gagal] Pemain dengan ID " << idPemain << " tidak ditemukan.\n";
    }
}

void reverseInOrder(adrBST root, int &rank) {
    if (root != NULL) {
        reverseInOrder(root->right, rank);
        cout << "  " << rank << ". "
             << "[" << root->info.idPemain << "] "
             << root->info.nickname << " | Role: "
             << root->info.role << " | Poin: "
             << root->info.poin << "\n";
        rank++;
        reverseInOrder(root->left, rank);
    }
}

void tampilkanLeaderboard(BST T) {
    cout << "\n=======================================================\n";
    cout << "             PAPAN PERINGKAT PEMAIN (LEADERBOARD)       \n";
    cout << "=======================================================\n";
    if (T.root == NULL) {
        cout << "Belum ada pemain di papan peringkat.\n";
    } else {
        int rank = 1;
        reverseInOrder(T.root, rank);
    }
    cout << "=======================================================\n";
}

int hitungTotalPoinTim(adrParent P) {
    int total = 0;
    if (P != NULL) {
        adrChild c = P->players.first;
        while (c != NULL) {
            total = total + c->info.poin;
            c = c->next;
        }
    }
    return total;
}

void tampilkanKlasemenTim(ListParent LP) {
    cout << "\n=======================================================\n";
    cout << "              KLASEMEN TIM E-SPORT (TOTAL POIN)        \n";
    cout << "=======================================================\n";
    if (LP.first == NULL) {
        cout << "Belum ada data tim.\n";
    } else {
        // Cari tim dengan poin tertinggi
        adrParent p = LP.first;
        adrParent topTeam = NULL;
        int maxPoints = -1;
        while (p != NULL) {
            int totPoin = hitungTotalPoinTim(p);
            cout << "Tim: " << p->info.namaTim
                 << " (" << p->info.asalKampus << ") | Pelatih: "
                 << p->info.pelatih << " | Total Poin: "
                 << totPoin << " pts\n";
            if (totPoin > maxPoints) {
                maxPoints = totPoin;
                topTeam = p;
            }
            p = p->next;
        }
        if (topTeam != NULL) {
            cout << "-------------------------------------------------------\n";
            cout << ">> PEMIMPIN KLASEMEN SAAT INI: " << topTeam->info.namaTim
                 << " dengan total " << maxPoints << " poin! <<\n";
        }
    }
    cout << "=======================================================\n";
}

void diskualifikasiTim(ListParent &LP, BST &T, string namaTim) {
    cout << "\n[PROSES DISKUALIFIKASI TIM: " << namaTim << "]\n";
    hapusTim(LP, namaTim, T);
}