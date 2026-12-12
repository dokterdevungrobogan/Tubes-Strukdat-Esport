#include "esport.h"
#include <random>

bool transferPemain(ListParent LP, string id, string tujuan) {
    adrParent asal = NULL, target = findParent(LP, tujuan);
    adrChild c = findChildGlobal(LP, id, asal);
    if (!c || !target || asal == target) return false;
    lepasChild(asal->players, id);
    insertLastChild(target->players, c);
    return true;
}

void tampilkanMVP(ListParent LP) {
    if (!LP.first) cout << "Belum ada tim.\n";
    for (adrParent p = LP.first; p; p = p->next) {
        cout << p->info.namaTim << " | ";
        int maks = -1;
        for (adrChild c = p->players.first; c; c = c->next)
            if (c->info.poin > maks) maks = c->info.poin;
        if (maks < 0) cout << "Belum ada pemain";
        for (adrChild c = p->players.first; c; c = c->next)
            if (c->info.poin == maks)
                cout << "[" << c->info.idPemain << "] " << c->info.nickname
                     << " (" << maks << " poin) ";
        cout << "\n";
    }
}

void jadwalAcak(ListParent LP) {
    int n = 0;
    for (adrParent p = LP.first; p; p = p->next) n++;
    if (n < 2) {
        cout << "Minimal dua tim.\n";
        return;
    }
    adrParent *a = new adrParent[n];
    int i = 0;
    for (adrParent p = LP.first; p; p = p->next) a[i++] = p;
    // Fisher-Yates untuk satu ronde tanpa tim berulang.
    static mt19937 rng(random_device{}());
    for (i = n-1; i > 0; i--) {
        int j = uniform_int_distribution<int>(0, i)(rng);
        adrParent tmp = a[i];
        a[i] = a[j];
        a[j] = tmp;
    }
    for (i = 0; i+1 < n; i += 2)
        cout << a[i]->info.namaTim << " vs " << a[i+1]->info.namaTim << "\n";
    if (n % 2) cout << "BYE (istirahat): " << a[n-1]->info.namaTim << "\n";
    delete[] a;
}
