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

//fungsi umum hapus
void deleteFirstParent(ListParent &LP, adrParent &P) {
    P = LP.first;
    if (LP.first != NULL) {
        LP.first = LP.first->next;
        P->next = NULL;
    }
}

void deleteAfterParent(ListParent &LP, adrParent prec, adrParent &P) {
    if (prec != NULL && prec->next != NULL) {
        P = prec->next;
        prec->next = P->next;
        P->next = NULL;
    } else {
        P = NULL;
    }
}

void hapusRelasiPemain(ListParent &LP, string namaTim, string idPemain) {
    adrParent p = findParent(LP, namaTim);
    if (p != NULL) {
        adrChild c = p->players.first;
        adrChild prec = NULL;
        bool found = false;
        while (c != NULL && !found) {
            if (c->info.idPemain == idPemain) {
                found = true;
            } else {
                prec = c;
                c = c->next;
            }
        }
        if (found) {
            if (c == p->players.first) {
                p->players.first = c->next;
            } else if (prec != NULL) {
                prec->next = c->next;
            }
            dealokasiChild(c);
            cout << "[Sukses] Relasi pemain " << idPemain << " dengan tim " << namaTim << " dihapus.\n";
        } else {
            cout << "[Gagal] Pemain " << idPemain << " tidak ditemukan di tim " << namaTim << ".\n";
        }
    } else {
        cout << "[Gagal] Tim " << namaTim << " tidak ditemukan.\n";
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
