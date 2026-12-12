#include "../esport.h"
#include <cassert>
int main() {
    ListParent L = {NULL};
    BST T = {NULL};
    jadwalAcak(L);
    for (string nama : {"A","B","C"})
        insertFirstParent(L, alokasiParent({nama,"Kampus","Pelatih"}));
    assert(daftarPemain(L,T,"A",{"1","Satu","Mid",50}));
    assert(daftarPemain(L,T,"A",{"2","Dua","Mid",30}));
    assert(daftarPemain(L,T,"B",{"3","Tiga","Mid",70}));
    assert(daftarPemain(L,T,"B",{"4","Empat","Mid",70}));
    assert(!daftarPemain(L,T,"C",{"1","Satu","Mid",80}));
    tampilkanMVP(L);
    adrParent p = NULL;
    adrChild c = findChildGlobal(L,"1",p);
    assert(searchBST(T.root,50,"1")->pemain == c);
    tambahPoinPemain(L,T,"1",40);
    assert(!searchBST(T.root,50,"1") && findMaxBST(T.root)->pemain == c);
    assert(!transferPemain(L,"1","A") && !transferPemain(L,"1","X"));
    assert(transferPemain(L,"1","C"));
    assert(findChildGlobal(L,"1",p)==c && p->info.namaTim=="C");
    assert(getJumlahNode(T.root)==4 && hitungTotalPoinTim(p)==90);
    diskualifikasiTim(L,T,"B");
    assert(!findParent(L,"B") && getJumlahNode(T.root)==2);
    assert(!searchBST(T.root,70,"3") && !searchBST(T.root,70,"4"));
    jadwalAcak(L);
    hapusRelasiPemain(L,T,"A","2");
    hapusPemain(L,"1",T);
    assert(!T.root);
    bersihkan(L,T);
    assert(!L.first);
}
