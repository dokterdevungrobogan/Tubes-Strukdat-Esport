#include <iostream>
#include "esport.h"

using namespace std;

int main() {
    ListParent LP;
    BST T;
    createListParent(LP);
    createBST(T);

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

    hubungkanPemainKeTim(LP, "RRQ", alokasiChild(p1));
    hubungkanPemainKeTim(LP, "RRQ", alokasiChild(p2));
    hubungkanPemainKeTim(LP, "ONIC", alokasiChild(p3));
    hubungkanPemainKeTim(LP, "ONIC", alokasiChild(p4));
    hubungkanPemainKeTim(LP, "EVOS", alokasiChild(p5));
    hubungkanPemainKeTim(LP, "EVOS", alokasiChild(p6));

    insertBST(T.root, p1);
    insertBST(T.root, p2);
    insertBST(T.root, p3);
    insertBST(T.root, p4);
    insertBST(T.root, p5);
    insertBST(T.root, p6);

    cout << "=== TAMPILKAN PARENT & CHILD ===\n";
    printAllParentAndChild(LP);

    cout << "\n=== TAMPILKAN CHILD & PARENT ===\n";
    printAllChildAndParent(LP);

    cout << "\n=== CARI, CEK RELASI & HITUNG MLL ===\n";
    adrParent cariTim = findParent(LP, "RRQ");
    adrParent parentTemu = NULL;
    adrChild cariPemain = findChildGlobal(LP, "P03", parentTemu);

    cout << boolalpha;
    cout << "Cari Tim RRQ       : " << cariTim->info.namaTim << endl;
    cout << "Cari Pemain P03    : " << cariPemain->info.nickname << endl;
    cout << "Relasi RRQ - P01   : " << isBerelasi(LP, "RRQ", "P01") << endl;
    cout << "Jumlah Pemain ONIC : " << countChildOfParent(LP, "ONIC") << endl;
    cout << "Jumlah Tim P01     : " << countParentOfChild(LP, "P01") << endl;

    cout << "\n=== HAPUS 1 PEMAIN (MLL & BST) ===\n";
    hapusPemain(LP, "P06", T);

    cout << "\n=== PENCARIAN & TRAVERSAL BST ===\n";
    adrBST hasilBST = searchBST(T.root, 180, "P03");
    cout << "Search BST (180, P03): " << hasilBST->info.nickname << endl;

    cout << "\n-- In-Order --\n";
    inOrder(T.root);
    cout << "\n-- Pre-Order --\n";
    preOrder(T.root);
    cout << "\n-- Post-Order --\n";
    postOrder(T.root);

    tampilkanInfoStatistikBST(T);

    cout << "\n=== KHUSUS: TAMBAH POIN PEMAIN & UPDATE BST ===\n";
    tambahPoinPemain(LP, T, "P01", 100);

    cout << "\n=== KHUSUS: LEADERBOARD (REVERSE IN-ORDER) ===\n";
    tampilkanLeaderboard(T);

    cout << "\n=== KHUSUS: KLASEMEN TIM ===\n";
    tampilkanKlasemenTim(LP);

    cout << "\n=== KHUSUS: DISKUALIFIKASI TIM ===\n";
    diskualifikasiTim(LP, T, "EVOS");

    cout << "\n=== KONDISI AKHIR MLL & LEADERBOARD ===\n";
    printAllParentAndChild(LP);
    tampilkanLeaderboard(T);

    return 0;
}