#include "MLL.h"
#include <iomanip>

string toLower(string s) {
// I.S. : terdefinisi string s
// F.S. : mengembalikan s dalam huruf kecil
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] + 32;
        }
    }
    return s;
}

bool mengandung(string teks, string kunci) {
// I.S. : teks dan kunci terdefinisi
// F.S. : true jika kunci ada di dalam teks (tanpa membedakan huruf besar/kecil)
    teks = toLower(teks);
    kunci = toLower(kunci);
    int n = teks.length();
    int m = kunci.length();
    for (int i = 0; i + m <= n; i++) {
        int j = 0;
        while (j < m && teks[i + j] == kunci[j]) {
            j++;
        }
        if (j == m) {
            return true;
        }
    }
    return false;
}

void printMMSS(int detik) {
// I.S. : detik >= 0
// F.S. : durasi tercetak dalam format menit:detik
    int m = detik / 60;
    int s = detik % 60;
    cout << m << ":";
    if (s < 10) {
        cout << "0";
    }
    cout << s;
}

void printDurasiTotal(int detik) {
// I.S. : detik >= 0
// F.S. : durasi tercetak dalam format jam, menit, detik
    int h = detik / 3600;
    int m = (detik % 3600) / 60;
    int s = detik % 60;
    if (h > 0) {
        cout << h << " jam ";
    }
    cout << m << " menit " << s << " detik";
}

string potong(string s, int lebar) {
// I.S. : s terdefinisi, lebar > 2
// F.S. : mengembalikan s, dipotong dan diberi ".." jika melebihi lebar
    if ((int)s.length() > lebar) {
        return s.substr(0, lebar - 2) + "..";
    }
    return s;
}


void printMMSSLebar(int detik, int lebar) {
// I.S. : detik >= 0, lebar > 0
// F.S. : durasi tercetak dan diisi spasi sampai selebar kolom
    int m = detik / 60;
    int panjang = 4; // ":" + 2 digit detik + minimal 1 digit menit
    while (m >= 10) {
        panjang++;
        m = m / 10;
    }
    printMMSS(detik);
    for (int i = panjang; i < lebar; i++) {
        cout << " ";
    }
}

void printGarisTabel() {
    cout << "+-----+-------+------------------------+--------------------+------------+---------+" << endl;
}

void printPlaylist(adrUser U) {
// I.S. : U menunjuk user yang valid
// F.S. : isi playlist U tercetak, atau pesan kosong
    if (U->firstRelasi == nullptr) {
        cout << "   (playlist kosong)" << endl;
    } else {
        printGarisTabel();
        cout << "| " << left << setw(3) << "No"
            << " | " << setw(5) << "ID"
            << " | " << setw(22) << "Judul"
            << " | " << setw(18) << "Artis"
            << " | " << setw(10) << "Genre"
            << " | " << setw(7) << "Durasi" << " |" << endl;
        printGarisTabel();
        int no = 1;
        for (adrRelasi R = U->firstRelasi; R != nullptr; R = R->next) {
            cout << "| " << left << setw(3) << no++
                << " | " << setw(5) << potong(R->toLagu->info.idLagu, 5)
                << " | " << setw(22) << potong(R->toLagu->info.judul, 22)
                << " | " << setw(18) << potong(R->toLagu->info.artis, 18)
                << " | " << setw(10) << potong(R->toLagu->info.genre, 10)
                << " | ";
            printMMSSLebar(R->toLagu->info.durasiDetik, 7);
            cout << " |" << endl;
        }
        printGarisTabel();
    }
}

void printLagu(adrLagu L, int no) {
    cout << no << ". [" << L->info.idLagu << "] " << L->info.judul
         << " - " << L->info.artis << " | " << L->info.genre << " | ";
    printMMSS(L->info.durasiDetik);
    cout << endl;
}

int hitungRelasi(adrUser U) {
// I.S. : U menunjuk user yang valid
// F.S. : mengembalikan jumlah lagu di playlist U
    int n = 0;
    for (adrRelasi R = U->firstRelasi; R != nullptr; R = R->next) n++;
    return n;
}

int hitungArtis(adrUser U, string artis) {
// I.S. : U menunjuk user yang valid
// F.S. : mengembalikan jumlah lagu artis tersebut di playlist U
    int c = 0;
    string a = toLower(artis);
    for (adrRelasi R = U->firstRelasi; R != nullptr; R = R->next) {
        if (toLower(R->toLagu->info.artis) == a) c++;
    }
    return c;
}

void createListUser(ListUser &LU) {
// I.S. : LU sembarang
// F.S. : LU menjadi list kosong
    LU.first = nullptr;
    LU.last = nullptr;
}

void createListLagu(ListLagu &LL) {
// I.S. : LL sembarang
// F.S. : LL menjadi list kosong
    LL.first = nullptr;
    LL.last = nullptr;
}

adrUser alokasiUser(infotypeUser x) {
// I.S. : x terdefinisi
// F.S. : mengembalikan elemen user baru berisi x
    adrUser P = new elmUser;
    P->info = x;
    P->next = nullptr;
    P->prev = nullptr;
    P->firstRelasi = nullptr;
    return P;
}

adrLagu alokasiLagu(infotypeLagu x) {
// I.S. : x terdefinisi
// F.S. : mengembalikan elemen lagu baru berisi x
    adrLagu P = new elmLagu;
    P->info = x;
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

adrRelasi alokasiRelasi(adrLagu L) {
// I.S. : L menunjuk lagu yang valid
// F.S. : mengembalikan elemen relasi baru yang menunjuk L
    adrRelasi R = new elmRelasi;
    R->toLagu = L;
    R->next = nullptr;
    return R;
}

adrUser findUser(ListUser LU, string idUser) {
// I.S. : LU terdefinisi, mungkin kosong
// F.S. : mengembalikan alamat user ber-ID idUser, atau nullptr jika tidak ditemukan
    adrUser P = LU.first;
    while (P != nullptr) {
        if (P->info.idUser == idUser) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

adrLagu findLagu(ListLagu LL, string idLagu) {
// I.S. : LL terdefinisi, mungkin kosong
// F.S. : mengembalikan alamat lagu ber-ID idLagu, atau nullptr jika tidak ditemukan
    adrLagu P = LL.first;
    while (P != nullptr) {
        if (P->info.idLagu == idLagu) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

adrRelasi findRelasi(adrUser U, string idLagu) {
// I.S. : U menunjuk user atau nullptr
// F.S. : mengembalikan alamat relasi ke lagu idLagu, atau nullptr
    if (U == nullptr) {
        return nullptr;
    }
    adrRelasi R = U->firstRelasi;
    while (R != nullptr) {
        if (R->toLagu->info.idLagu == idLagu) {
            return R;
        }
        R = R->next;
    }
    return nullptr;
}

void insertLastUser(ListUser &LU, adrUser P) {
// I.S. : LU terdefinisi, P sudah dialokasi
// F.S. : P menjadi elemen terakhir LU
    if (LU.first == nullptr) {
        LU.first = P;
        LU.last = P;
    } else {
        P->prev = LU.last;
        LU.last->next = P;
        LU.last = P;
    }
}

void insertLastLagu(ListLagu &LL, adrLagu P) {
// I.S. : LL terdefinisi, P sudah dialokasi
// F.S. : P menjadi elemen terakhir LL
    if (LL.first == nullptr) {
        LL.first = P;
        LL.last = P;
    } else {
        P->prev = LL.last;
        LL.last->next = P;
        LL.last = P;
    }
}

void addLaguToPlaylist(ListUser &LU, ListLagu LL, string idUser, string idLagu) {
// I.S. : LU dan LL terdefinisi
// F.S. : lagu masuk playlist user jika keduanya ada dan belum tersimpan
    adrUser U = findUser(LU, idUser);
    adrLagu L = findLagu(LL, idLagu);

    if (U == nullptr || L == nullptr) {
        cout << "[!] User atau Lagu tidak ditemukan!" << endl;
    } else {
        adrRelasi cek = findRelasi(U, idLagu);
        if (cek != nullptr) {
            cout << "[!] Lagu '" << L->info.judul << "' sudah ada di playlist "
                 << U->info.username << ", tidak bisa ditambahkan lagi!" << endl;
        } else {
            adrRelasi R = alokasiRelasi(L);
            if (U->firstRelasi == nullptr) {
                U->firstRelasi = R;
            } else {
                adrRelasi Q = U->firstRelasi;
                while (Q->next != nullptr) {
                    Q = Q->next;
                }
                Q->next = R;
            }
            cout << "[+] Berhasil menambahkan '" << L->info.judul << "' ke playlist "
                 << U->info.username << "!" << endl;
        }
    }
}

void removeLaguFromPlaylist(adrUser U, string idLagu) {
// I.S. : U menunjuk user atau nullptr
// F.S. : relasi ke idLagu dihapus dari playlist U jika ada
    if (U != nullptr && U->firstRelasi != nullptr) {
        adrRelasi R = U->firstRelasi;
        adrRelasi prevR = nullptr;
        while (R != nullptr && R->toLagu->info.idLagu != idLagu) {
            prevR = R;
            R = R->next;
        }
        if (R != nullptr) {
            if (prevR == nullptr) {
                U->firstRelasi = R->next;
            } else {
                prevR->next = R->next;
            }
            R->next = nullptr;
        }
    }
}

void deleteUser(ListUser &LU, string idUser) {
// I.S. : LU terdefinisi
// F.S. : user ber-ID idUser beserta relasinya terhapus jika ada
    adrUser U = findUser(LU, idUser);
    if (U == nullptr) {
        cout << "[!] User tidak ditemukan!" << endl;
    } else {
        string nama = U->info.username;
        while (U->firstRelasi != nullptr) {
            adrRelasi R = U->firstRelasi;
            U->firstRelasi = R->next;
            R->next = nullptr;
            delete R;
        }
        if (U == LU.first && U == LU.last) {
            LU.first = nullptr;
            LU.last = nullptr;
        } else if (U == LU.first) {
            LU.first = U->next;
            LU.first->prev = nullptr;
            U->next = nullptr;
        } else if (U == LU.last) {
            LU.last = U->prev;
            LU.last->next = nullptr;
            U->prev = nullptr;
        } else {
            U->prev->next = U->next;
            U->next->prev = U->prev;
            U->next = nullptr;
            U->prev = nullptr;
        }
        cout << "[-] Akun '" << nama << "' beserta seluruh relasi playlist-nya berhasil dihapus." << endl;
    }
}

void deleteLaguGlobal(ListUser &LU, ListLagu &LL, string idLagu) {
// I.S. : LU dan LL terdefinisi
// F.S. : lagu terhapus dari katalog dan semua playlist jika ada
    adrLagu L = findLagu(LL, idLagu);
    if (L == nullptr) {
        cout << "[!] Lagu tidak ditemukan di katalog!" << endl;
    } else {
        string judul = L->info.judul;
        adrUser U = LU.first;
        while (U != nullptr) {
            removeLaguFromPlaylist(U, idLagu);
            U = U->next;
        }
        if (L == LL.first && L == LL.last) {
            LL.first = nullptr;
            LL.last = nullptr;
        } else if (L == LL.first) {
            LL.first = L->next;
            LL.first->prev = nullptr;
            L->next = nullptr;
        } else if (L == LL.last) {
            LL.last = L->prev;
            LL.last->next = nullptr;
            L->prev = nullptr;
        } else {
            L->prev->next = L->next;
            L->next->prev = L->prev;
            L->next = nullptr;
            L->prev = nullptr;
        }
        cout << "[-] Lagu '" << judul << "' dihapus dari server & otomatis hilang dari semua playlist user!" << endl;
    }
}

void showAllUser(ListUser LU) {
// I.S. : LU terdefinisi
// F.S. : menampilkan id, username, dan tipe akun semua pengguna
    if (LU.first == nullptr) {
        cout << "[i] Belum ada pengguna." << endl;
    } else {
        int no = 1;
        for (adrUser P = LU.first; P != nullptr; P = P->next) {
            cout << no++ << ". [" << P->info.idUser << "] " << P->info.username
                << " (" << P->info.tipeAkun << ")" << endl;
        }
    }
}

void showKatalogLagu(ListLagu LL) {
// I.S. : LL terdefinisi
// F.S. : menampilkan semua lagu
    if (LL.first == nullptr) {
        cout << "[i] Katalog lagu masih kosong." << endl;
    } else {
        int no = 1;
        for (adrLagu P = LL.first; P != nullptr; P = P->next) {
            printLagu(P, no++);
        }
    }
}

void showPlaylistUser(ListUser LU, string idUser) {
// I.S. : LU terdefinisi
// F.S. : menampilkan playlist user dengan idUser jika ada
    adrUser U = findUser(LU, idUser);
    if (U == nullptr) {
        cout << "[!] User tidak ditemukan!" << endl;
    } else {
        cout << "=== PLAYLIST " << U->info.username << " ===" << endl;
        printPlaylist(U);
    }
}

void showAllUserPlaylist(ListUser LU) {
// I.S. : LU terdefinisi
// F.S. : menampilkan semua pengguna beserta playlist-nya
    if (LU.first == nullptr) {
        cout << "[i] Belum ada pengguna." << endl;
    } else {
        for (adrUser U = LU.first; U != nullptr; U = U->next) {
            cout << "[" << U->info.idUser << "] " << U->info.username
                << " (" << U->info.tipeAkun << ")" << endl;
            printPlaylist(U);
            cout << endl;
        }
    }
}

void showUserBySong(ListUser LU, ListLagu LL, string idLagu) {
// I.S. : LU dan LL terdefinisi
// F.S. : menampilkan pengguna yang menyimpan lagu dengan idLagu
    adrLagu L = findLagu(LL, idLagu);
    if (L == nullptr) {
        cout << "[!] Lagu tidak ditemukan di katalog!" << endl;
    } else {
        cout << "=== PENGGUNA YANG MENYIMPAN '" << L->info.judul << "' ===" << endl;
        int jumlah = 0;
        for (adrUser U = LU.first; U != nullptr; U = U->next) {
            adrRelasi R = findRelasi(U, idLagu);
            if (R != nullptr) {
                jumlah++;
                cout << jumlah << ". [" << U->info.idUser << "] " << U->info.username
                    << " (" << U->info.tipeAkun << ")" << endl;
            }
        }
        if (jumlah == 0) {
            cout << "[i] Belum ada pengguna yang menyimpan lagu ini." << endl;
        } else {
            cout << "Total: " << jumlah << " pengguna" << endl;
        }
    }
}

void cariUser(ListUser LU, string keyword) {
// I.S. : LU terdefinisi
// F.S. : menampilkan pengguna yang username-nya mengandung keyword
    int jumlah = 0;
    for (adrUser P = LU.first; P != nullptr; P = P->next) {
        if (mengandung(P->info.username, keyword)) {
            if (jumlah == 0) cout << "=== HASIL PENCARIAN PENGGUNA ===" << endl;
            jumlah++;
            cout << jumlah << ". [" << P->info.idUser << "] " << P->info.username
                 << " (" << P->info.tipeAkun << ")" << endl;
        }
    }
    if (jumlah == 0) {
        cout << "[!] Pengguna dengan kata kunci '" << keyword << "' tidak ditemukan." << endl;
    }
}

void cariLagu(ListLagu LL, string keyword) {
// I.S. : LL terdefinisi
// F.S. : lagu yang judulnya mengandung keyword tercetak
    int jumlah = 0;
    for (adrLagu P = LL.first; P != nullptr; P = P->next) {
        if (mengandung(P->info.judul, keyword)) {
            if (jumlah == 0) cout << "=== HASIL PENCARIAN LAGU ===" << endl;
            jumlah++;
            printLagu(P, jumlah);
        }
    }
    if (jumlah == 0) {
        cout << "[!] Lagu dengan kata kunci '" << keyword << "' tidak ditemukan." << endl;
    }
}

void musicTwin(ListUser LU, string idUser1, string idUser2) {
// I.S. : LU terdefinisi
// F.S. : menampilkan lagu yang sama dan persentase kecocokan dua user
    adrUser A = findUser(LU, idUser1);
    adrUser B = findUser(LU, idUser2);
    if (A == nullptr || B == nullptr) {
        cout << "[!] Salah satu atau kedua user tidak ditemukan!" << endl;
    } else if (A == B) {
        cout << "[!] Pilih dua user yang berbeda!" << endl;
    } else {
        cout << "=== MUSIC TWIN: " << A->info.username << " & " << B->info.username << " ===" << endl;
        int sama = 0;
        for (adrRelasi R = A->firstRelasi; R != nullptr; R = R->next) {
            if (findRelasi(B, R->toLagu->info.idLagu) != nullptr) {
                sama++;
                if (sama == 1) cout << "Lagu yang sama:" << endl;
                cout << "  " << sama << ". " << R->toLagu->info.judul << " - "
                     << R->toLagu->info.artis << endl;
            }
        }
        if (sama == 0) cout << "Tidak ada lagu yang sama." << endl;

        int total = hitungRelasi(A) + hitungRelasi(B);
        int persen = 0;
        if (total > 0) {
            persen = sama * 2 * 100 / total;
        }
        cout << "Tingkat kecocokan: " << persen << "%" << endl;
    }
}

void totalDurasiPlaylist(ListUser LU, string idUser) {
// I.S. : LU terdefinisi
// F.S. : jumlah lagu dan total durasi playlist user tercetak
    adrUser U = findUser(LU, idUser);
    if (U == nullptr) {
        cout << "[!] User tidak ditemukan!" << endl;
    } else {
        int total = 0;
        int jumlah = 0;
        for (adrRelasi R = U->firstRelasi; R != nullptr; R = R->next) {
            total += R->toLagu->info.durasiDetik;
            jumlah++;
        }
        cout << "Playlist " << U->info.username << ": " << jumlah << " lagu" << endl;
        cout << "Total durasi: ";
        printDurasiTotal(total);
        cout << " (" << total << " detik)" << endl;
    }
}

void penyanyiTerbanyak(ListUser LU, string idUser) {
// I.S. : LU terdefinisi
// F.S. : artis terbanyak di playlist user tercetak
    adrUser U = findUser(LU, idUser);
    if (U == nullptr) {
        cout << "[!] User tidak ditemukan!" << endl;
    } else if (U->firstRelasi == nullptr) {
        cout << "[i] Playlist " << U->info.username << " masih kosong." << endl;
    } else {
        int maxC = 0;
        for (adrRelasi R = U->firstRelasi; R != nullptr; R = R->next) {
            int c = hitungArtis(U, R->toLagu->info.artis);
            if (c > maxC) {
                maxC = c;
            }
        }
        cout << "=== PENYANYI TERBANYAK DI PLAYLIST " << U->info.username << " ===" << endl;
        for (adrRelasi R = U->firstRelasi; R != nullptr; R = R->next) {
            if (hitungArtis(U, R->toLagu->info.artis) == maxC) {
                bool sudah = false;
                for (adrRelasi Q = U->firstRelasi; Q != R; Q = Q->next) {
                    if (toLower(Q->toLagu->info.artis) == toLower(R->toLagu->info.artis)) {
                        sudah = true;
                    }
                }
                if (!sudah) {
                    cout << R->toLagu->info.artis << " (" << maxC << " lagu)" << endl;
                }
            }
        }
    }
}

void menuUtama(int &pilihan) {
    cout << endl;
    cout << "=========================================" << endl;
    cout << "        BERRYSIC - MUSIC STREAMING       " << endl;
    cout << "=========================================" << endl;
    cout << "1. Tambah Pengguna Baru" << endl;
    cout << "2. Tambah Lagu ke Katalog" << endl;
    cout << "3. Tambah Lagu ke Playlist User" << endl;
    cout << "4. Hapus Lagu dari Playlist User" << endl;
    cout << "5. Hapus Lagu dari Server" << endl;
    cout << "6. Hapus Akun Pengguna" << endl;
    cout << "7. Tampilkan Semua Pengguna" << endl;
    cout << "8. Tampilkan Katalog Lagu" << endl;
    cout << "9. Tampilkan Playlist User" << endl;
    cout << "10. Tampilkan Semua User & Playlist-nya" << endl;
    cout << "11. Cek Siapa Saja yang Menyimpan Lagu" << endl;
    cout << "12. Cari Pengguna" << endl;
    cout << "13. Cari Lagu" << endl;
    cout << "14. Top Trending Song" << endl;
    cout << "15. Cek Music Twin (Kecocokan 2 User)" << endl;
    cout << "16. Urutkan Lagu Berdasarkan Judul" << endl;
    cout << "17. Tampilkan Total Durasi Playlist" << endl;
    cout << "18. Penyanyi Paling Banyak di Playlist User" << endl;
    cout << "0. Keluar" << endl;
    cout << "Pilih menu: ";
    cin >> pilihan;
}
