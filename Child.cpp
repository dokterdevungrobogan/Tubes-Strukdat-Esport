#include "esport.h"

void createListChild(ListChild &LC) {
    LC.first = NULL;
}

adrChild alokasiChild(InfoPemain data) {
    adrChild C = new ElmChild;
    C->info = data;
    C->next = NULL;
    return C;
}

void dealokasiChild(adrChild C) {
    delete C;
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

// Lepaskan tanpa delete agar alamat pemain tetap sama saat transfer.
adrChild lepasChild(ListChild &LC, string id) {
    adrChild prev = NULL, c = LC.first;
    while (c && c->info.idPemain != id) {
        prev = c;
        c = c->next;
    }
    if (!c) return NULL;
    if (prev) prev->next = c->next;
    else LC.first = c->next;
    c->next = NULL;
    return c;
}

bool daftarPemain(ListParent &LP, BST &T, string namaTim, InfoPemain data) {
    adrParent asal = NULL, tim = findParent(LP, namaTim);
    if (!tim || data.poin < 0 || data.idPemain.empty() ||
        findChildGlobal(LP, data.idPemain, asal)) return false;
    adrChild c = alokasiChild(data);
    insertLastChild(tim->players, c);
    insertBST(T.root, c);
    return true;
}

void hapusPemain(ListParent &LP, string id, BST &T) {
    adrParent p = NULL;
    adrChild c = findChildGlobal(LP, id, p);
    if (!c) {
        cout << "Pemain tidak ditemukan.\n";
        return;
    }
    deleteBST(T.root, c->info.poin, id);
    dealokasiChild(lepasChild(p->players, id));
    cout << "Pemain dihapus.\n";
}

void hapusRelasiPemain(ListParent &LP, BST &T, string tim, string id) {
    if (isBerelasi(LP, tim, id)) hapusPemain(LP, id, T);
    else cout << "Relasi tidak ditemukan.\n";
}
