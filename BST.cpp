#include "BST.h"

adrBST alokasiBST(adrLagu L, int jumlah) {
// I.S. : L menunjuk lagu yang valid
// F.S. : mengembalikan node BST baru yang menunjuk L dengan jumlah penyimpan tertentu
    adrBST P = new nodeBST;
    P->lagu = L;
    P->jumlah = jumlah;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

void insertByJudul(adrBST &root, adrBST P) {
// I.S. : root terdefinisi (boleh kosong), P sudah dialokasi
// F.S. : P masuk ke BST berdasarkan judul (tanpa membedakan huruf besar/kecil), judul sama ke kanan
    if (root == nullptr) {
        root = P;
    } else if (toLower(P->lagu->info.judul) < toLower(root->lagu->info.judul)) {
        insertByJudul(root->left, P);
    } else {
        insertByJudul(root->right, P);
    }
}

void insertByJumlah(adrBST &root, adrBST P) {
// I.S. : root terdefinisi (boleh kosong), P sudah dialokasi
// F.S. : P masuk ke BST berdasarkan jumlah penyimpan, jumlah sama ke kanan
    if (root == nullptr) {
        root = P;
    } else if (P->jumlah < root->jumlah) {
        insertByJumlah(root->left, P);
    } else {
        insertByJumlah(root->right, P);
    }
}

int hitungPenyimpan(ListUser LU, string idLagu) {
// I.S. : LU terdefinisi
// F.S. : mengembalikan banyaknya user yang menyimpan lagu idLagu
    int c = 0;
    for (adrUser U = LU.first; U != nullptr; U = U->next) {
        if (findRelasi(U, idLagu) != nullptr) {
            c++;
        }
    }
    return c;
}

adrBST buatBSTJudul(ListLagu LL) {
// I.S. : LL terdefinisi
// F.S. : mengembalikan root BST berisi semua lagu LL, terurut berdasarkan judul
    adrBST root = nullptr;
    for (adrLagu L = LL.first; L != nullptr; L = L->next) {
        insertByJudul(root, alokasiBST(L, 0));
    }
    return root;
}

adrBST buatBSTJumlah(ListUser LU, ListLagu LL) {
// I.S. : LU dan LL terdefinisi
// F.S. : mengembalikan root BST berisi semua lagu LL, terurut berdasarkan jumlah penyimpan
    adrBST root = nullptr;
    for (adrLagu L = LL.first; L != nullptr; L = L->next) {
        insertByJumlah(root, alokasiBST(L, hitungPenyimpan(LU, L->info.idLagu)));
    }
    return root;
}

void inorderJudul(adrBST root, int &no) {
// I.S. : root terdefinisi (boleh kosong), no >= 1
// F.S. : lagu tercetak dari judul terkecil ke terbesar (A-Z)
    if (root != nullptr) {
        inorderJudul(root->left, no);
        printLagu(root->lagu, no);
        no++;
        inorderJudul(root->right, no);
    }
}

int jumlahTerbanyak(adrBST root) {
// I.S. : root terdefinisi (boleh kosong)
// F.S. : mengembalikan jumlah penyimpan terbesar (node paling kanan), 0 jika kosong
    int maxC = 0;
    adrBST P = root;
    while (P != nullptr) {
        maxC = P->jumlah;
        P = P->right;
    }
    return maxC;
}

void inorderTrending(adrBST root, int maxC) {
// I.S. : root terdefinisi (boleh kosong)
// F.S. : semua lagu yang jumlah penyimpannya = maxC tercetak
    if (root != nullptr) {
        inorderTrending(root->left, maxC);
        if (root->jumlah == maxC) {
            cout << "[" << root->lagu->info.idLagu << "] " << root->lagu->info.judul << " - "
                 << root->lagu->info.artis << " (disimpan " << root->jumlah << " pengguna)" << endl;
        }
        inorderTrending(root->right, maxC);
    }
}

void showLaguTerurut(ListLagu LL) {
// I.S. : LL terdefinisi
// F.S. : katalog tercetak terurut berdasarkan judul (A-Z) lewat inorder BST, urutan LL tidak berubah
    if (LL.first == nullptr) {
        cout << "[i] Katalog lagu masih kosong." << endl;
    } else {
        adrBST root = buatBSTJudul(LL);
        int no = 1;
        cout << "[i] Katalog diurutkan berdasarkan judul (A-Z)." << endl;
        inorderJudul(root, no);
    }
}

void topTrendingSong(ListUser LU, ListLagu LL) {
// I.S. : LU dan LL terdefinisi
// F.S. : lagu yang paling banyak disimpan pengguna tercetak (jika seri, semua tercetak)
    if (LL.first == nullptr) {
        cout << "[i] Katalog lagu masih kosong." << endl;
    } else {
        adrBST root = buatBSTJumlah(LU, LL);
        int maxC = jumlahTerbanyak(root);
        if (maxC == 0) {
            cout << "[i] Belum ada lagu yang masuk ke playlist pengguna manapun." << endl;
        } else {
            inorderTrending(root, maxC);
        }
    }
}
