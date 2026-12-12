#include "esport.h"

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
