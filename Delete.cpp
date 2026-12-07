#include "esport.h"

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

void hapusPemain(ListParent &LP, string idPemain, BST &T) {
    adrParent parent = NULL;
    adrChild target = findChildGlobal(LP, idPemain, parent);
    if (target != NULL && parent != NULL) {
        deleteBST(T.root, target->info.poin, target->info.idPemain);
        adrChild c = parent->players.first;
        adrChild prec = NULL;
        bool found = false;
        while (c != NULL && !found) {
            if (c == target) {
                found = true;
            } else {
                prec = c;
                c = c->next;
            }
        }
        if (c == parent->players.first) {
            parent->players.first = c->next;
        } else if (prec != NULL) {
            prec->next = c->next;
        }
        dealokasiChild(target);
        cout << "[Sukses] Pemain " << idPemain << " berhasil dihapus dari MLL dan BST.\n";
    } else {
        cout << "[Gagal] Pemain dengan ID " << idPemain << " tidak ditemukan.\n";
    }
}