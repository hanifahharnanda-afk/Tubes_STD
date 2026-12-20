#include "MLL.h"
#include "BST.h"

int main() {
    ListUser LU;
    ListLagu LL;
    createListUser(LU);
    createListLagu(LL);

    int pilihan = -1;
    int userCount = 1;
    int songCount = 1;
    string idU, idL, idU2, keyword;
    infotypeUser u;
    infotypeLagu l;
    int menit, detik;

    while (pilihan != 0) {
        menuUtama(pilihan);
        cout << endl;

        if (pilihan == 1) {
            cout << "== Menambahkan Pengguna Baru ==" << endl;
            string id = "U" + to_string(userCount);
            u.idUser = id;
            cout << "ID Pengguna        : " << u.idUser << endl;
            userCount++;
            if (findUser(LU, u.idUser) != nullptr) {
                cout << "[!] ID User sudah terpakai!" << endl;
            } else {
                cout << "Masukkan Username  : ";
                // cin >> u.username;
                cin.ignore();
                getline(cin,u.username);
                cout << "Tipe akun (free/premium): ";
                cin >> u.tipeAkun;

                while (u.tipeAkun != "free" && u.tipeAkun != "premium") {
                    cout << "[!] Tipe akun harus 'free' atau 'premium'!" << endl;
                    cout << "Tipe akun (free/premium): ";
                    cin >> u.tipeAkun;
                }
                insertLastUser(LU, alokasiUser(u));
                cout << "[+] Pengguna '" << u.username << "' berhasil ditambahkan!" << endl;
            }
            cout << endl;
            cout << "Daftar Pengguna :" << endl;
            showAllUser(LU);
            cout << endl;
        } else if (pilihan == 2) {
            cout << "== Menambahkan Lagu ke Katalog ==" << endl;
            string id = "L" + to_string(songCount);
            l.idLagu = id;
            cout << "ID Lagu             : " << l.idLagu << endl;
            songCount++;
            cout << "Masukkan Judul      : ";
            cin.ignore();
            getline(cin,l.judul);
            cout << "Masukkan Nama Artis : ";
            getline(cin,l.artis);
            cout << "Genre        : ";
            cin >> l.genre;
            cout << "Durasi menit : ";
            cin >> menit;
            cout << "Durasi detik : ";
            cin >> detik;
            while (menit < 0 || detik < 0 || detik > 59 || (menit == 0 && detik == 0)) {
                cout << "[!] Durasi tidak valid (detik harus 0-59, durasi minimal 1 detik)!" << endl;
                cout << "Durasi menit   : ";
                cin >> menit;
                cout << "Durasi detik   : ";
                cin >> detik;
            }
            l.durasiDetik = menit * 60 + detik;
            insertLastLagu(LL, alokasiLagu(l));
            cout << "[+] Lagu '" << l.judul << "' berhasil ditambahkan ke katalog!" << endl;
            cout << endl;
            cout << "Daftar Katalog Lagu :" << endl;
            showKatalogLagu(LL);
            cout << endl;
        } else if (pilihan == 3) {
            cout << "== Menambahkan Lagu ke Playlist User ==" << endl;
            cout << "Daftar Pengguna :" << endl;
            showAllUser(LU);
            cout << endl;
            cout << "Daftar Katalog Lagu :" << endl;
            showKatalogLagu(LL);
            cout << endl;
            cout << "Masukkan ID User : ";
            cin >> idU;
            cout << "Masukkan ID Lagu yang ingin ditambahkan : ";
            cin >> idL;
            addLaguToPlaylist(LU, LL, idU, idL);
        } else if (pilihan == 4) {
            cout << "== Menghapus Lagu dari Playlist User ==" << endl;
            cout << "Masukkan ID User : ";
            cin >> idU;
            cout << "Masukkan ID Lagu yang ingin dihapus : ";
            cin >> idL;
            adrUser U = findUser(LU, idU);
            if (U == nullptr) {
                cout << "[!] User tidak ditemukan!" << endl;
            } else if (findRelasi(U, idL) == nullptr) {
                cout << "[!] Lagu tidak ada di playlist " << U->info.username << "!" << endl;
            } else {
                removeLaguFromPlaylist(U, idL);
                cout << "[-] Lagu berhasil dihapus dari playlist " << U->info.username << "." << endl;
            }
        } else if (pilihan == 5) {
            cout << "== Menghapus Lagu dari Server ==" << endl;
            cout << "Masukkan ID Lagu yang ingin dihapus : ";
            cin >> idL;
            deleteLaguGlobal(LU, LL, idL);
        } else if (pilihan == 6) {
            cout << "== Menghapus Akun Pengguna ==" << endl;
            cout << "Masukkan ID User yang ingin dihapus : ";
            cin >> idU;
            deleteUser(LU, idU);
        } else if (pilihan == 7) {
            cout << "== Daftar Semua Pengguna ==" << endl;
            showAllUser(LU);
        } else if (pilihan == 8) {
            cout << "== Katalog Lagu ==" << endl;
            showKatalogLagu(LL);
        } else if (pilihan == 9) {
            cout << "== Playlist User ==" << endl;
            cout << "Masukkan ID User : ";
            cin >> idU;
            showPlaylistUser(LU, idU);
        } else if (pilihan == 10) {
            cout << "== Semua User & Playlist-nya ==" << endl;
            showAllUserPlaylist(LU);
        } else if (pilihan == 11) {
            cout << "== Cek Siapa Saja yang Menyimpan Lagu ==" << endl;
            cout << "Masukkan ID Lagu : ";
            cin >> idL;
            showUserBySong(LU, LL, idL);
        } else if (pilihan == 12) {
            cout << "== Cari Pengguna ==" << endl;
            cout << "Masukkan username yang dicari : ";
            cin >> keyword;
            cariUser(LU, keyword);
        } else if (pilihan == 13) {
            cout << "== Cari Lagu ==" << endl;
            cout << "Masukkan judul lagu yang dicari : ";
            cin >> keyword;
            cariLagu(LL, keyword);
        } else if (pilihan == 14) {
            cout << "== Top Trending Song ==" << endl;
            topTrendingSong(LU, LL);
        } else if (pilihan == 15) {
            cout << "== Cek Music Twin ==" << endl;
            cout << "ID User pertama : ";
            cin >> idU;
            cout << "ID User kedua   : ";
            cin >> idU2;
            musicTwin(LU, idU, idU2);
        } else if (pilihan == 16) {
            cout << "== Urutkan Lagu Berdasarkan Judul ==" << endl;
            showLaguTerurut(LL);
        } else if (pilihan == 17) {
            cout << "== Total Durasi Playlist ==" << endl;
            cout << "ID User : ";
            cin >> idU;
            totalDurasiPlaylist(LU, idU);
        } else if (pilihan == 18) {
            cout << "== Penyanyi Paling Banyak di Playlist User ==" << endl;
            cout << "ID User : ";
            cin >> idU;
            penyanyiTerbanyak(LU, idU);
        } else if (pilihan == 0) {
            cout << "Terima kasih telah menggunakan BerrySic!" << endl;
        } else {
            cout << "[!] Menu tidak valid!" << endl;
        }
    }

    return 0;
}
