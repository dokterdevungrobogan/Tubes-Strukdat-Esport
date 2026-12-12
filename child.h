#ifndef CHILD_H_INCLUDED
#define CHILD_H_INCLUDED
#include <iostream>
#include <string>

using namespace std;

// Data child pemain E-Sport
struct InfoPemain {
    string idPemain;
    string nickname;
    string role;
    int poin;
};

typedef struct ElmChild* adrChild;

// Elemen child Pemain
struct ElmChild {
    InfoPemain info;
    adrChild next;
};

// List child di dalam Parent
struct ListChild {
    adrChild first;
};

void createListChild(ListChild &LC);
adrChild alokasiChild(InfoPemain data);
void dealokasiChild(adrChild C);
void insertLastChild(ListChild &LC, adrChild C);
adrChild findChildInTeam(ListChild LC, string idPemain);
adrChild lepasChild(ListChild &LC, string id);

#endif // CHILD_H_INCLUDED
