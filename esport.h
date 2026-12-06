#ifndef ESPORT_H_INCLUDED
#define ESPORT_H_INCLUDED
#include <iostream>

using namespace std;

// Data parent tim E-Sport
struct InfoTim {
    string namaTim;
    string asalKampus;
    string pelatih;
};

// Data child pemain E-Sport
struct InfoPemain {
    string idPemain;
    string nickname;
    string role;
    int poin;
};

typedef struct ElmChild* adrChild;
typedef struct ElmParent* adrParent;

// Elemen child Pemain
struct ElmChild {
    InfoPemain info;
    adrChild next;
};
// List child di dalam Parent
struct ListChild {
    adrChild first;
};

// E-Parent Tim
struct ElmParent {
    InfoTim info;
    adrParent next;
    ListChild players;
};

// List parent daftar Tim
struct ListParent {
    adrParent first;
};

void createListParent(ListParent &LP);
void createListChild(ListChild &LC);
adrParent alokasiParent(InfoTim data);
adrChild alokasiChild(InfoPemain data);
void dealokasiParent(adrParent P);
void dealokasiChild(adrChild C);

// fungsi umum menambahkan
void insertFirstParent(ListParent &LP, adrParent P);
void insertLastChild(ListChild &LC, adrChild C);
void hubungkanPemainKeTim(ListParent &LP, string namaTim, adrChild C);

// fungsi umum menghapus
void deleteFirstParent(ListParent &LP, adrParent &P);
void deleteAfterParent(ListParent &LP, adrParent prec, adrParent &P);
void hapusRelasiPemain(ListParent &LP, string namaTim, string idPemain);

//fungsi pencarian dan pengecheckan
adrParent findParent(ListParent LP, string namaTim);
adrChild findChildInTeam(ListChild LC, string idPemain);
adrChild findChildGlobal(ListParent LP, string idPemain, adrParent &parentFound);
bool isBerelasi(ListParent LP, string namaTim, string idPemain);

//fungsi penampilan data
void printAllParentAndChild(ListParent LP);
void printAllChildAndParent(ListParent LP);

//fungsi hitung
int countChildOfParent(ListParent LP, string namaTim);
int countParentOfChild(ListParent LP, string idPemain);
#endif // ESPORT_H_INCLUDED
