#include <iostream>
#include "esport.h"

using namespace std;

int main() {
    ListParent LP;
    createListParent(LP);

    // check fungsi masukan data
    InfoTim t1 = {"RRQ", "Jakarta", "Acil"};
    InfoTim t2 = {"ONIC", "Bandung", "Yeb"};
    insertFirstParent(LP, alokasiParent(t1));
    insertFirstParent(LP, alokasiParent(t2));

    // check fungsi merelasikan data parent dan child
    InfoPemain p1 = {"P01", "Alberttt", "Jungler", 120};
    InfoPemain p2 = {"P02", "Kairi", "Jungler", 180};
    hubungkanPemainKeTim(LP, "RRQ", alokasiChild(p1));
    hubungkanPemainKeTim(LP, "ONIC", alokasiChild(p2));

    // check tampilan
    cout << "Tampilkan Parent dan Child\n";
    printAllParentAndChild(LP);

    cout << "Tampilkan Child dan Parent\n";
    printAllChildAndParent(LP);

    // check pencarian dan relasi
    adrParent cariTim = findParent(LP, "RRQ");
    adrParent parentTemu = NULL;
    adrChild cariPemain = findChildGlobal(LP, "P01", parentTemu);

    cout << "\nCek Tim RRQ: " << (cariTim != NULL ? "Ada" : "Tidak Ada") << endl;
    cout << "Cek Pemain P01: " << (cariPemain != NULL ? "Ada" : "Tidak Ada") << endl;
    cout << "Relasi RRQ dan P01: " << (isBerelasi(LP, "RRQ", "P01") ? "Valid" : "Tidak Valid") << endl;

    // check hitung
    cout << "Jumlah pemain di RRQ: " << countChildOfParent(LP, "RRQ") << endl;
    cout << "Jumlah tim pemain P01: " << countParentOfChild(LP, "P01") << endl;

    // check hapus relasi dan parent
    hapusRelasiPemain(LP, "RRQ", "P01");

    adrParent pDihapus = NULL;
    deleteFirstParent(LP, pDihapus);
    dealokasiParent(pDihapus);

    cout << "\n list setelah dihapus \n";
    printAllParentAndChild(LP);

    return 0;
}
