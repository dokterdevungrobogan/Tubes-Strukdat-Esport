#include "esport.h"
#include <sstream>

void contoh(ListParent &LP, BST &T) {
    InfoTim t1 = {"RRQ", "Jakarta", "Acil"};
    InfoTim t2 = {"ONIC", "Bandung", "Yeb"};
    InfoTim t3 = {"EVOS", "Surabaya", "Age"};

    insertFirstParent(LP, alokasiParent(t1));
    insertFirstParent(LP, alokasiParent(t2));
    insertFirstParent(LP, alokasiParent(t3));

    InfoPemain p1 = {"P01", "Alberttt", "Jungler", 120};
    InfoPemain p2 = {"P02", "Skylar", "GoldLaner", 150};
    InfoPemain p3 = {"P03", "Kairi", "Jungler", 180};
    InfoPemain p4 = {"P04", "Sanz", "MidLaner", 140};
    InfoPemain p5 = {"P05", "Branz", "GoldLaner", 95};
    InfoPemain p6 = {"P06", "Tazz", "Jungler", 105};

    daftarPemain(LP, T, "RRQ", p1);
    daftarPemain(LP, T, "RRQ", p2);
    daftarPemain(LP, T, "ONIC", p3);
    daftarPemain(LP, T, "ONIC", p4);
    daftarPemain(LP, T, "EVOS", p5);
    daftarPemain(LP, T, "EVOS", p6);

}

struct Selesai {};
string baca(string label) {
    string s;
    while (true) {
        cout << label << ": ";
        if (!getline(cin, s)) throw Selesai();
        size_t awal = s.find_first_not_of(" \t\r");
        if (awal != string::npos)
            return s.substr(awal, s.find_last_not_of(" \t\r") - awal + 1);
        cout << "Kolom wajib diisi.\n";
    }
}

int angka(string label) {
    int x;
    char sisa;
    while (true) {
        istringstream input(baca(label));
        if (input >> x && !(input >> sisa) && x >= 0) return x;
        cout << "Gunakan bilangan bulat nonnegatif.\n";
    }
}

void menuMLL(ListParent &L, BST &T) {
    while (true) {
        cout << "\n--- MANAJEMEN TIM & PEMAIN (MLL) ---\n"
             << "1. Tambah tim\n"
             << "2. Daftar pemain\n"
             << "3. Tampilkan tim & pemain\n"
             << "4. Tampilkan pemain & tim\n"
             << "5. Cari tim\n"
             << "6. Cari pemain\n"
             << "7. Cek relasi\n"
             << "8. Hapus pemain\n"
             << "9. Hapus tim\n"
             << "10. Hapus relasi sekaligus pemain\n"
             << "0. Kembali ke Menu Utama\n";
        int op = angka("Pilihan");
        string tim, id;
        adrParent p = NULL;
        adrChild c = NULL;
        switch (op) {
        case 0: return;
        case 1: {
            InfoTim t;
            t.namaTim = baca("Nama tim");
            if (findParent(L, t.namaTim)) {
                cout << "Nama tim sudah ada.\n";
                break;
            }
            t.asalKampus = baca("Asal kampus");
            t.pelatih = baca("Pelatih");
            insertFirstParent(L, alokasiParent(t));
            cout << "Tim ditambahkan.\n";
            break;
        }
        case 2: {
            tim = baca("Nama tim");
            InfoPemain d;
            d.idPemain = baca("ID");
            d.nickname = baca("Nickname");
            d.role = baca("Role");
            d.poin = angka("Poin awal");
            cout << (daftarPemain(L, T, tim, d) ? "Pemain terdaftar.\n" :
                     "Tim tidak ditemukan atau ID sudah ada.\n");
            break;
        }
        case 3: printAllParentAndChild(L); break;
        case 4: printAllChildAndParent(L); break;
        case 5:
            tim = baca("Nama tim");
            p = findParent(L, tim);
            if (p) cout << tim << " | " << p->info.asalKampus << " | Pelatih "
                        << p->info.pelatih << " | " << countChildOfParent(L, tim)
                        << " pemain | " << hitungTotalPoinTim(p) << " poin\n";
            else cout << "Tim tidak ditemukan.\n";
            break;
        case 6:
            id = baca("ID");
            c = findChildGlobal(L, id, p);
            if (c) cout << c->info.nickname << " | " << c->info.role << " | "
                        << c->info.poin << " poin | " << p->info.namaTim
                        << " | Jumlah tim " << countParentOfChild(L, id) << "\n";
            else cout << "Pemain tidak ditemukan.\n";
            break;
        case 7:
            tim = baca("Tim");
            cout << (isBerelasi(L, tim, baca("ID")) ? "Terhubung\n" : "Tidak terhubung\n");
            break;
        case 8: hapusPemain(L, baca("ID"), T); break;
        case 9: hapusTim(L, baca("Nama tim"), T); break;
        case 10:
            tim = baca("Tim");
            hapusRelasiPemain(L, T, tim, baca("ID yang akan dihapus"));
            break;
        default: cout << "Pilihan tidak tersedia.\n";
        }
    }
}

void menuBST(BST &T) {
    while (true) {
        cout << "\n--- PERINGKAT & ANALISIS (BST) ---\n"
             << "1. Tampilkan leaderboard (reverse in-order)\n"
             << "2. Cari pemain di BST\n"
             << "3. Traversal & statistik BST\n"
             << "0. Kembali ke Menu Utama\n";
        int op = angka("Pilihan");
        string id;
        switch (op) {
        case 0: return;
        case 1: tampilkanLeaderboard(T); break;
        case 2: {
            id = baca("ID");
            adrBST r = searchBST(T.root, angka("Poin"), id);
            cout << (r ? r->pemain->info.nickname : "Tidak ditemukan") << "\n";
            break;
        }
        case 3:
            cout << "In-order\n"; inOrder(T.root);
            cout << "Pre-order\n"; preOrder(T.root);
            cout << "Post-order\n"; postOrder(T.root);
            tampilkanInfoStatistikBST(T);
            break;
        default: cout << "Pilihan tidak tersedia.\n";
        }
    }
}

void menuTurnamen(ListParent &L, BST &T) {
    while (true) {
        cout << "\n--- OPERASI TURNAMEN ---\n"
             << "1. Tambah poin pemain\n"
             << "2. Klasemen tim\n"
             << "3. Diskualifikasi tim\n"
             << "0. Kembali ke Menu Utama\n";
        int op = angka("Pilihan");
        string id;
        switch (op) {
        case 0: return;
        case 1:
            id = baca("ID");
            tambahPoinPemain(L, T, id, angka("Tambahan poin"));
            break;
        case 2: tampilkanKlasemenTim(L); break;
        case 3: diskualifikasiTim(L, T, baca("Nama tim")); break;
        default: cout << "Pilihan tidak tersedia.\n";
        }
    }
}

void menuFiturTambahan(ListParent &L) {
    while (true) {
        cout << "\n--- FITUR TAMBAHAN ---\n"
             << "1. Transfer pemain\n"
             << "2. MVP per tim\n"
             << "3. Jadwal pertandingan acak\n"
             << "0. Kembali ke Menu Utama\n";
        int op = angka("Pilihan");
        string id, tim;
        switch (op) {
        case 0: return;
        case 1:
            id = baca("ID");
            tim = baca("Tim tujuan");
            cout << (transferPemain(L, id, tim) ? "Transfer berhasil.\n" :
                     "Periksa ID dan pastikan tim tujuan ada dan berbeda.\n");
            break;
        case 2: tampilkanMVP(L); break;
        case 3: jadwalAcak(L); break;
        default: cout << "Pilihan tidak tersedia.\n";
        }
    }
}

void menu(ListParent &L, BST &T) {
    if (baca("Pakai data contoh RRQ, ONIC, EVOS? (y/n)") == "y") contoh(L,T);
    while (true) {
        cout << "\n=== TURNAMEN E-SPORT ===\n"
             << "1. Manajemen Tim & Pemain (MLL)\n"
             << "2. Peringkat & Analisis (BST)\n"
             << "3. Operasi Turnamen\n"
             << "4. Fitur Tambahan\n"
             << "0. Keluar\n";
        int op = angka("Pilihan");
        switch (op) {
        case 0: return;
        case 1: menuMLL(L, T); break;
        case 2: menuBST(T); break;
        case 3: menuTurnamen(L, T); break;
        case 4: menuFiturTambahan(L); break;
        default: cout << "Pilihan tidak tersedia.\n";
        }
    }
}

int main() {
    ListParent L;
    BST T;
    createListParent(L);
    createBST(T);
    try { menu(L,T); }
    catch (Selesai &) { cout << "\nInput berakhir.\n"; }
    bersihkan(L,T);
    return 0;
}
