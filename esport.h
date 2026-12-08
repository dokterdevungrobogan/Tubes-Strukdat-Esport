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

// BST
typedef struct NodeBST* adrBST;
struct NodeBST {
    InfoPemain info;
    adrBST left;
    adrBST right;
};
struct BST {
    adrBST root;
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
void hapusTim(ListParent &LP, string namaTim, BST &T);
void hapusPemain(ListParent &LP, string idPemain, BST &T);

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

//fungsi khusus topic 4
void tambahPoinPemain(ListParent &LP, BST &T, string idPemain, int tambahanPoin);
void reverseInOrder(adrBST root, int &rank);
void tampilkanLeaderboard(BST T);
int hitungTotalPoinTim(adrParent P);
void tampilkanKlasemenTim(ListParent LP);
void diskualifikasiTim(ListParent &LP, BST &T, string namaTim);

//primitif BST & fungsi umum BST
void createBST(BST &T);
adrBST alokasiBST(InfoPemain data);
void dealokasiBST(adrBST P);

void insertBST(adrBST &root, InfoPemain data);
adrBST searchBST(adrBST root, int poin, string idPemain);
adrBST findMinBST(adrBST root);
adrBST findMaxBST(adrBST root);

void deleteBST(adrBST &root, int poin, string idPemain);
void inOrder(adrBST root);
void preOrder(adrBST root);
void postOrder(adrBST root);
int getTinggiPohon(adrBST root);
int getJumlahNode(adrBST root);
void tampilkanInfoStatistikBST(BST T);

#endif // ESPORT_H_INCLUDED