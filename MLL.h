#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>

using namespace std;

struct infotypeUser {
    string idUser;
    string username;
    string tipeAkun;
};

struct infotypeLagu {
    string idLagu;
    string judul;
    string artis;
    string genre;
    int durasiDetik;
};

typedef struct elmUser *adrUser;
typedef struct elmLagu *adrLagu;
typedef struct elmRelasi *adrRelasi;

struct elmRelasi {
    adrLagu toLagu;
    adrRelasi next;
};

struct elmLagu {
    infotypeLagu info;
    adrLagu next;
    adrLagu prev;
};

struct elmUser {
    infotypeUser info;
    adrUser next;
    adrUser prev;
    adrRelasi firstRelasi;
};

struct ListUser {
    adrUser first;
    adrUser last;
};

struct ListLagu {
    adrLagu first;
    adrLagu last;
};

void createListUser(ListUser &LU);
void createListLagu(ListLagu &LL);
adrUser alokasiUser(infotypeUser x);
adrLagu alokasiLagu(infotypeLagu x);
adrRelasi alokasiRelasi(adrLagu L);
adrUser findUser(ListUser LU, string idUser);
adrLagu findLagu(ListLagu LL, string idLagu);
adrRelasi findRelasi(adrUser U, string idLagu);
void insertLastUser(ListUser &LU, adrUser P);
void insertLastLagu(ListLagu &LL, adrLagu P);
void addLaguToPlaylist(ListUser &LU, ListLagu LL, string idUser, string idLagu);
void removeLaguFromPlaylist(adrUser U, string idLagu);
void deleteUser(ListUser &LU, string idUser);
void deleteLaguGlobal(ListUser &LU, ListLagu &LL, string idLagu);

string toLower(string s);
bool mengandung(string teks, string kunci);
string potong(string s, int lebar);
void printMMSSLebar(int detik, int lebar);
void printGarisTabel();
void printPlaylist(adrUser U);
void printLagu(adrLagu L, int no);
int hitungRelasi(adrUser U);
int hitungArtis(adrUser U, string artis);

void printMMSS(int detik);
void printDurasiTotal(int detik);
void showAllUser(ListUser LU);
void showKatalogLagu(ListLagu LL);
void showPlaylistUser(ListUser LU, string idUser);
void showAllUserPlaylist(ListUser LU);
void showUserBySong(ListUser LU, ListLagu LL, string idLagu);

void cariUser(ListUser LU, string keyword);
void cariLagu(ListLagu LL, string keyword);

void musicTwin(ListUser LU, string idUser1, string idUser2);
void totalDurasiPlaylist(ListUser LU, string idUser);
void penyanyiTerbanyak(ListUser LU, string idUser);

void menuUtama(int &pilihan);

#endif // MLL_H_INCLUDED
