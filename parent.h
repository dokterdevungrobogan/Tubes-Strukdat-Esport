#ifndef PARENT_H_INCLUDED
#define PARENT_H_INCLUDED
#include "child.h"

// Data parent tim E-Sport
struct InfoTim {
    string namaTim;
    string asalKampus;
    string pelatih;
};

typedef struct ElmParent* adrParent;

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
adrParent alokasiParent(InfoTim data);
void dealokasiParent(adrParent P);
void insertFirstParent(ListParent &LP, adrParent P);
void deleteFirstParent(ListParent &LP, adrParent &P);
void deleteAfterParent(ListParent &LP, adrParent prec, adrParent &P);
adrParent findParent(ListParent LP, string namaTim);

#endif // PARENT_H_INCLUDED
