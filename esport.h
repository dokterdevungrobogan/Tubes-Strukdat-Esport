#ifndef ESPORT_H_INCLUDED
#define ESPORT_H_INCLUDED
#include "parent.h"
#include "bst.h"

// pencarian global & relasi MLL
adrChild findChildGlobal(ListParent LP, string idPemain, adrParent &parentFound);
bool isBerelasi(ListParent LP, string namaTim, string idPemain);
bool daftarPemain(ListParent &LP, BST &T, string namaTim, InfoPemain data);
void hapusRelasiPemain(ListParent &LP, BST &T, string namaTim, string idPemain);
void hapusTim(ListParent &LP, string namaTim, BST &T);
void hapusPemain(ListParent &LP, string idPemain, BST &T);

// fungsi penampilan data
void printAllParentAndChild(ListParent LP);
void printAllChildAndParent(ListParent LP);

// fungsi hitung
int countChildOfParent(ListParent LP, string namaTim);
int countParentOfChild(ListParent LP, string idPemain);

// fungsi khusus Turnamen (topic 4)
void tambahPoinPemain(ListParent &LP, BST &T, string idPemain, int tambahanPoin);
void tampilkanLeaderboard(BST T);
long long hitungTotalPoinTim(adrParent P);
void tampilkanKlasemenTim(ListParent LP);
void diskualifikasiTim(ListParent &LP, BST &T, string namaTim);
void bersihkan(ListParent &LP, BST &T);

// fungsi saran
bool transferPemain(ListParent LP, string id, string tujuan);
void tampilkanMVP(ListParent LP);
void jadwalAcak(ListParent LP);

#endif // ESPORT_H_INCLUDED
