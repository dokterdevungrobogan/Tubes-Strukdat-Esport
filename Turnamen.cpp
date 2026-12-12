#include "esport.h"
#include <climits>

void tambahPoinPemain(ListParent &LP, BST &T, string idPemain, int tambahanPoin) {
    adrParent parent = NULL;
    adrChild c = findChildGlobal(LP, idPemain, parent);
    if (c != NULL) {
        if (tambahanPoin <= 0 || tambahanPoin > INT_MAX - c->info.poin) {
            cout << "Tambahan poin tidak valid.\n";
            return;
        }
        int poinLama = c->info.poin;
        deleteBST(T.root, poinLama, c->info.idPemain);
        c->info.poin = c->info.poin + tambahanPoin;
        insertBST(T.root, c);
        cout << "[Sukses] Poin pemain " << c->info.nickname
             << " diperbarui dari " << poinLama << " menjadi "
             << c->info.poin << " (BST berhasil diupdate).\n";
    } else {
        cout << "[Gagal] Pemain dengan ID " << idPemain << " tidak ditemukan.\n";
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

long long hitungTotalPoinTim(adrParent P) {
    long long total = 0;
    if (P != NULL) {
        adrChild c = P->players.first;
        while (c != NULL) {
            total = total + c->info.poin;
            c = c->next;
        }
    }
    return total;
}

void diskualifikasiTim(ListParent &LP, BST &T, string namaTim) {
    cout << "\n[PROSES DISKUALIFIKASI TIM: " << namaTim << "]\n";
    hapusTim(LP, namaTim, T);
}

void tampilkanKlasemenTim(ListParent LP) {
    struct Baris { adrParent tim; long long total; };
    int n = 0;
    for (adrParent p = LP.first; p; p = p->next) n++;
    if (!n) {
        cout << "Belum ada tim.\n";
        return;
    }
    Baris *a = new Baris[n];
    int i = 0;
    for (adrParent p = LP.first; p; p = p->next)
        a[i++] = {p, hitungTotalPoinTim(p)};
    // Selection sort hanya mengubah urutan tabel sementara.
    for (i = 0; i < n; i++) {
        int k = i;
        for (int j = i+1; j < n; j++)
            if (a[j].total > a[k].total) k = j;
        Baris tmp = a[i];
        a[i] = a[k];
        a[k] = tmp;
        cout << (a[i].total == a[0].total ? "* " : "  ")
             << a[i].tim->info.namaTim << " | " << a[i].total << " poin\n";
    }
    cout << "* Pemimpin klasemen\n";
    delete[] a;
}

static void kosongkanBST(adrBST &r) {
    if (!r) return;
    kosongkanBST(r->left);
    kosongkanBST(r->right);
    dealokasiBST(r);
    r = NULL;
}

void bersihkan(ListParent &LP, BST &T) {
    kosongkanBST(T.root);
    while (LP.first) {
        adrParent p;
        deleteFirstParent(LP, p);
        while (p->players.first) {
            adrChild c = p->players.first;
            p->players.first = c->next;
            dealokasiChild(c);
        }
        dealokasiParent(p);
    }
}
