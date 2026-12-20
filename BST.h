#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include "MLL.h"

typedef struct nodeBST *adrBST;

struct nodeBST {
    adrLagu lagu; // menunjuk elemen lagu di katalog (data tidak disalin)
    int jumlah; // banyaknya user yang menyimpan lagu ini
    adrBST left;
    adrBST right;
};

adrBST alokasiBST(adrLagu L, int jumlah);
void insertByJudul(adrBST &root, adrBST P);
void insertByJumlah(adrBST &root, adrBST P);
int hitungPenyimpan(ListUser LU, string idLagu);
adrBST buatBSTJudul(ListLagu LL);
adrBST buatBSTJumlah(ListUser LU, ListLagu LL);
void inorderJudul(adrBST root, int &no);
int jumlahTerbanyak(adrBST root);
void inorderTrending(adrBST root, int maxC);

void showLaguTerurut(ListLagu LL); // menu 16
void topTrendingSong(ListUser LU, ListLagu LL); // menu 14

#endif // BST_H_INCLUDED

