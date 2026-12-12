#include "esport.h"

void createListParent(ListParent &LP) {
    LP.first = NULL;
}

adrParent alokasiParent(InfoTim data) {
    adrParent P = new ElmParent;
    P->info = data;
    P->next = NULL;
    createListChild(P->players);
    return P;
}

void dealokasiParent(adrParent P) {
    delete P;
}

void insertFirstParent(ListParent &LP, adrParent P) {
    if (LP.first == NULL) {
        LP.first = P;
    } else {
        P->next = LP.first;
        LP.first = P;
    }
}

void deleteFirstParent(ListParent &LP, adrParent &P) {
    P = LP.first;
    if (LP.first != NULL) {
        LP.first = LP.first->next;
        P->next = NULL;
    }
}

void deleteAfterParent(ListParent &, adrParent prec, adrParent &P) {
    if (prec != NULL && prec->next != NULL) {
        P = prec->next;
        prec->next = P->next;
        P->next = NULL;
    } else {
        P = NULL;
    }
}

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

void hapusTim(ListParent &LP, string namaTim, BST &T) {
    adrParent p = LP.first;
    adrParent prec = NULL;
    bool found = false;
    while (p != NULL && !found) {
        if (p->info.namaTim == namaTim) {
            found = true;
        } else {
            prec = p;
            p = p->next;
        }
    }
    if (found) {
        adrChild c = p->players.first;
        while (c != NULL) {
            adrChild tempC = c;
            c = c->next;
            deleteBST(T.root, tempC->info.poin, tempC->info.idPemain);
            dealokasiChild(tempC);
        }
        p->players.first = NULL;
        if (p == LP.first) {
            deleteFirstParent(LP, p);
        } else {
            deleteAfterParent(LP, prec, p);
        }
        dealokasiParent(p);
        cout << "[Sukses] Tim " << namaTim << " dan seluruh pemainnya berhasil dihapus.\n";
    } else {
        cout << "[Gagal] Tim " << namaTim << " tidak ditemukan.\n";
    }
}
