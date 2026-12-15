#include "FoodRescue.h"
#include <cstdlib>
#include <cctype>

/* ============================================================
   FOODRESQUE - File 3 dari 3 : main.cpp
   Isi: validasi input CLI, menu, dan pemanggilan fungsi ADT
   ============================================================ */

// Daftar kategori yang boleh dipilih (supaya tidak ada salah ketik)
const string DAFTAR_KATEGORI[4] = {
    "Makanan Berat", "Roti & Pastry", "Minuman", "Buah & Sayur"
};


/* ============================================================
   VALIDASI INPUT CLI
   Semua input dibaca sebagai teks (getline) lalu divalidasi,
   jadi program tidak error / looping saat user salah ketik.
   ============================================================ */
string bacaBaris() {
    string s;
    if (!getline(cin, s)) {             // Ctrl+D / input habis
        cout << "\nInput berakhir. Program ditutup.\n";
        exit(0);
    }
    return s;
}

string trim(string s) {
    size_t awal = 0;
    while (awal < s.size() && isspace((unsigned char)s[awal])) awal++;
    size_t akhir = s.size();
    while (akhir > awal && isspace((unsigned char)s[akhir - 1])) akhir--;
    return s.substr(awal, akhir - awal);
}

// Baca angka bulat dalam rentang [minVal, maxVal]
int bacaAngka(string prompt, int minVal, int maxVal) {
    while (true) {
        cout << prompt;
        string s = trim(bacaBaris());
        if (s.empty()) {
            cout << "[!] Input tidak boleh kosong.\n";
            continue;
        }
        bool angka = true;
        for (size_t i = 0; i < s.size(); i++)
            if (!isdigit((unsigned char)s[i])) angka = false;
        if (!angka) {
            cout << "[!] Input harus berupa angka bulat positif.\n";
            continue;
        }
        if (s.size() > 9) {
            cout << "[!] Angka terlalu besar.\n";
            continue;
        }
        int v = atoi(s.c_str());
        if (v < minVal || v > maxVal) {
            cout << "[!] Angka harus antara " << minVal << " dan " << maxVal << ".\n";
            continue;
        }
        return v;
    }
}

// Baca teks tidak kosong dengan batas panjang
string bacaTeks(string prompt, size_t maxLen) {
    while (true) {
        cout << prompt;
        string s = trim(bacaBaris());
        if (s.empty()) {
            cout << "[!] Input tidak boleh kosong.\n";
            continue;
        }
        if (s.size() > maxLen) {
            cout << "[!] Maksimal " << maxLen << " karakter.\n";
            continue;
        }
        return s;
    }
}

// Baca ID: huruf/angka saja, 2-10 karakter, otomatis huruf besar
string bacaID(string prompt) {
    while (true) {
        cout << prompt;
        string s = trim(bacaBaris());
        if (s.empty()) {
            cout << "[!] ID tidak boleh kosong.\n";
            continue;
        }
        bool valid = true;
        for (size_t i = 0; i < s.size(); i++)
            if (!isalnum((unsigned char)s[i])) valid = false;
        if (!valid) {
            cout << "[!] ID hanya boleh huruf dan angka (tanpa spasi/simbol).\n";
            continue;
        }
        if (s.size() < 2 || s.size() > 10) {
            cout << "[!] ID harus 2-10 karakter.\n";
            continue;
        }
        return toUpper(s);
    }
}

bool konfirmasi(string prompt) {
    while (true) {
        cout << prompt << " (y/n): ";
        string s = toLower(trim(bacaBaris()));
        if (s == "y" || s == "ya")      return true;
        if (s == "n" || s == "tidak")   return false;
        cout << "[!] Jawab dengan y atau n.\n";
    }
}

string pilihKategori() {
    cout << "Kategori:\n";
    for (int i = 0; i < 4; i++)
        cout << "  " << (i + 1) << ". " << DAFTAR_KATEGORI[i] << "\n";
    int p = bacaAngka("Pilih kategori (1-4)       : ", 1, 4);
    return DAFTAR_KATEGORI[p - 1];
}


/* ============================================================
   DATA AWAL (contoh) - hapus pemanggilannya di main() bila
   ingin katalog kosong saat program dibuka
   ============================================================ */
void isiDataAwal(KatalogMakanan &K) {
    Makanan data[5] = {
        {"FR01", "Rice Bowl Ayam",    "Makanan Berat", 15000, 10, ""},
        {"FR02", "Roti Gandum",       "Roti & Pastry",  8000, 15, ""},
        {"FR03", "Salad Buah",        "Buah & Sayur",  12000,  8, ""},
        {"FR04", "Es Teh Manis",      "Minuman",        5000, 20, ""},
        {"FR05", "Croissant Cokelat", "Roti & Pastry", 10000,  0, ""}
    };
    for (int i = 0; i < 5; i++) tambahMakanan(K, data[i]);
}


/* ============================================================
   [CREATE] TAMBAH MAKANAN  -> Doubly Linked List
   ============================================================ */
void menuTambah(KatalogMakanan &K, RiwayatAksi &R) {
    cout << "\n=== [CREATE] TAMBAH MAKANAN ===\n";
    Makanan m;

    // ---- input ATRIBUT DATA ----
    while (true) {
        m.id = bacaID("ID Makanan (contoh FR06)  : ");
        if (sequentialSearchID(K, m.id) == NULL) break;
        cout << "[!] ID sudah dipakai. Gunakan ID lain.\n";
    }
    m.nama     = bacaTeks("Nama Makanan (maks 25)   : ", 25);
    m.kategori = pilihKategori();
    m.harga    = bacaAngka("Harga (Rp)                : ", 1, 100000000);
    m.stok     = bacaAngka("Stok / Porsi              : ", 0, 9999);
    perbaruiStatus(m);                  // status otomatis dari stok

    if (tambahMakanan(K, m)) {
        pushRiwayat(R, "TAMBAH", m.id + " - " + m.nama, 0);   // catat ke STACK
        cout << "[OK] Makanan berhasil ditambahkan (status: " << m.status << ").\n";
    } else {
        cout << "[!] Gagal menambah makanan.\n";
    }
}


/* ============================================================
   [READ] LIHAT DATA  -> Doubly Linked List
   ============================================================ */
void menuLihat(KatalogMakanan K) {
    cout << "\n=== [READ] DAFTAR MAKANAN (depan -> belakang) ===\n";
    tampilSemua(K);
}

void menuLihatTerbalik(KatalogMakanan K) {
    cout << "\n=== [READ] DAFTAR MAKANAN (belakang -> depan) ===\n";
    tampilTerbalik(K);
}


/* ============================================================
   [UPDATE] UBAH DATA MAKANAN  -> Doubly Linked List
   ============================================================ */
void menuUbah(KatalogMakanan &K, RiwayatAksi &R) {
    cout << "\n=== [UPDATE] UBAH DATA MAKANAN ===\n";
    if (katalogKosong(K)) {
        cout << "Katalog masih kosong.\n";
        return;
    }
    string id = bacaID("Masukkan ID makanan yang diubah: ");
    AddressMakanan P = sequentialSearchID(K, id);
    if (P == NULL) {
        cout << "[!] ID " << id << " tidak ditemukan.\n";
        return;
    }

    cout << "Data saat ini:\n";
    tampilDetail(P->info);

    cout << "\nBagian yang diubah:\n"
         << "  1. Nama\n  2. Kategori\n  3. Harga\n  4. Stok\n  5. Semua data\n  0. Batal\n";
    int p = bacaAngka("Pilih (0-5): ", 0, 5);
    if (p == 0) {
        cout << "Perubahan dibatalkan.\n";
        return;
    }

    Makanan baru = P->info;             // salin data lama, ubah yang dipilih
    if (p == 1 || p == 5) baru.nama     = bacaTeks("Nama baru (maks 25)       : ", 25);
    if (p == 2 || p == 5) baru.kategori = pilihKategori();
    if (p == 3 || p == 5) baru.harga    = bacaAngka("Harga baru (Rp)           : ", 1, 100000000);
    if (p == 4 || p == 5) baru.stok     = bacaAngka("Stok baru                 : ", 0, 9999);

    if (updateMakanan(K, id, baru)) {
        pushRiwayat(R, "UBAH", id + " - " + baru.nama, 0);    // catat ke STACK
        cout << "[OK] Data berhasil diubah. Data terbaru:\n";
        AddressMakanan terbaru = sequentialSearchID(K, id);   // status ikut stok
        if (terbaru != NULL) tampilDetail(terbaru->info);
    } else {
        cout << "[!] Gagal mengubah data.\n";
    }
}


/* ============================================================
   [DELETE] HAPUS MAKANAN  -> Doubly Linked List
   ============================================================ */
void menuHapus(KatalogMakanan &K, AntreanPesanan Q, RiwayatAksi &R) {
    cout << "\n=== [DELETE] HAPUS MAKANAN ===\n";
    if (katalogKosong(K)) {
        cout << "Katalog masih kosong.\n";
        return;
    }
    string id = bacaID("Masukkan ID makanan yang dihapus: ");
    AddressMakanan P = sequentialSearchID(K, id);
    if (P == NULL) {
        cout << "[!] ID " << id << " tidak ditemukan.\n";
        return;
    }
    if (idAdaDiAntrean(Q, id)) {
        cout << "[!] Tidak bisa dihapus: masih ada pesanan " << id << " di antrean. Proses/batalkan dulu.\n";
        return;
    }

    tampilDetail(P->info);
    string ket = P->info.id + " - " + P->info.nama;
    if (!konfirmasi("Yakin hapus data ini?")) {
        cout << "Penghapusan dibatalkan.\n";
        return;
    }
    if (hapusMakanan(K, id)) {
        pushRiwayat(R, "HAPUS", ket, 0);                       // catat ke STACK
        cout << "[OK] Data berhasil dihapus.\n";
    }
}


/* ============================================================
   [SEARCH] PENCARIAN DATA
   ============================================================ */
void menuSequential(KatalogMakanan K) {
    cout << "\n=== [SEARCH] SEQUENTIAL SEARCH ===\n";
    if (katalogKosong(K)) {
        cout << "Katalog masih kosong.\n";
        return;
    }
    cout << "Cari berdasarkan:\n  1. ID\n  2. Nama (mengandung kata)\n  3. Kategori\n";
    int p = bacaAngka("Pilih (1-3): ", 1, 3);

    if (p == 1) {
        string id = bacaID("Masukkan ID : ");
        sequentialSearch(K, 1, id);
    } else if (p == 2) {
        string kata = bacaTeks("Masukkan kata kunci nama : ", 25);
        sequentialSearch(K, 2, kata);
    } else {
        string kata = bacaTeks("Masukkan kata kunci kategori : ", 25);
        sequentialSearch(K, 3, kata);
    }
}

void menuBinary(KatalogMakanan K) {
    cout << "\n=== [SEARCH] BINARY SEARCH (berdasarkan ID) ===\n";
    if (katalogKosong(K)) {
        cout << "Katalog masih kosong.\n";
        return;
    }
    string id = bacaID("Masukkan ID : ");
    int iterasi = 0;
    AddressMakanan P = binarySearchID(K, id, iterasi);
    if (P == NULL) {
        cout << "Data tidak ditemukan (" << iterasi << " langkah pencarian).\n";
    } else {
        cout << "Data ditemukan dalam " << iterasi << " langkah (Binary Search):\n";
        tampilDetail(P->info);
    }
}


/* ============================================================
   [TRANSAKSI] PENJUALAN  -> Queue (+ Stack untuk log)
   ============================================================ */
void menuBuatPesanan(KatalogMakanan &K, AntreanPesanan &Q, RiwayatAksi &R) {
    cout << "\n=== [TRANSAKSI] BUAT PESANAN BARU (ENQUEUE) ===\n";
    if (katalogKosong(K)) {
        cout << "Katalog masih kosong, belum ada yang bisa dipesan.\n";
        return;
    }
    tampilSemua(K);

    string pembeli = bacaTeks("Nama pembeli (maks 25)    : ", 25);
    string id      = bacaID("ID makanan yang dipesan    : ");

    AddressMakanan P = sequentialSearchID(K, id);
    if (P == NULL) {
        cout << "[!] ID " << id << " tidak ditemukan.\n";
        return;
    }
    if (P->info.stok <= 0) {
        cout << "[!] " << P->info.nama << " sudah Habis.\n";
        return;
    }

    int jumlah = bacaAngka("Jumlah porsi (maks " + angkaKeString(P->info.stok) + ")      : ",
                           1, P->info.stok);

    int no = buatPesanan(K, Q, pembeli, id, jumlah);
    if (no > 0) {
        pushRiwayat(R, "PESAN",
                    "#" + angkaKeString(no) + " " + pembeli + " - " + angkaKeString(jumlah) + "x " + P->info.nama,
                    no);                                       // catat ke STACK
        cout << "[OK] Pesanan #" << no << " masuk antrean (posisi ke-" << Q.jumlah << ").\n";
        cout << "     Sisa stok " << P->info.nama << ": " << P->info.stok
             << " (" << P->info.status << ")\n";
    } else {
        cout << "[!] Pesanan gagal dibuat.\n";
    }
}

void menuProsesPesanan(AntreanPesanan &Q, RiwayatAksi &R) {
    cout << "\n=== [TRANSAKSI] PROSES PESANAN TERDEPAN (DEQUEUE) ===\n";
    Pesanan p;
    if (!prosesPesanan(Q, p)) {
        cout << "Antrean pesanan kosong.\n";
        return;
    }
    pushRiwayat(R, "PROSES", "#" + angkaKeString(p.noPesanan) + " " + p.namaPembeli, 0);   // catat ke STACK
    cetakStruk(p);
    cout << "[OK] Pesanan #" << p.noPesanan << " selesai diproses.\n";
}

void menuBatalPesanan(KatalogMakanan &K, AntreanPesanan &Q, RiwayatAksi &R) {
    cout << "\n=== [STACK] BATALKAN PESANAN TERAKHIR ===\n";
    string pesan;
    if (batalkanPesananTerakhir(K, Q, R, pesan)) cout << "[OK] " << pesan << "\n";
    else                                         cout << "[!] "  << pesan << "\n";
}


/* ============================================================
   MENU UTAMA
   ============================================================ */
void tampilMenu() {
    cout << "\n==========================================\n";
    cout << "   FOODRESQUE - Makanan Surplus Harian\n";
    cout << "==========================================\n";
    cout << " -- Kelola Data (Doubly Linked List) --\n";
    cout << "  1. Tambah makanan              [CREATE]\n";
    cout << "  2. Lihat semua makanan         [READ]\n";
    cout << "  3. Lihat semua (terbalik)      [READ]\n";
    cout << "  4. Ubah data makanan           [UPDATE]\n";
    cout << "  5. Hapus makanan               [DELETE]\n";
    cout << " -- Pencarian --\n";
    cout << "  6. Sequential Search\n";
    cout << "  7. Binary Search\n";
    cout << " -- Transaksi (Queue) --\n";
    cout << "  8. Buat pesanan baru           [ENQUEUE]\n";
    cout << "  9. Proses pesanan terdepan     [DEQUEUE]\n";
    cout << " 10. Lihat antrean pesanan\n";
    cout << " 11. Laporan penjualan\n";
    cout << " -- Riwayat Aksi (Stack) --\n";
    cout << " 12. Lihat riwayat aksi\n";
    cout << " 13. Batalkan pesanan terakhir   [UNDO]\n";
    cout << "  0. Keluar\n";
    cout << "------------------------------------------\n";
}

int main() {
    // ---- deklarasi 3 struktur data ----
    KatalogMakanan katalog;     // STRUKTUR DATA 1: Doubly Linked List
    AntreanPesanan antrean;     // STRUKTUR DATA 2: Queue
    RiwayatAksi    riwayat;     // STRUKTUR DATA 3: Stack

    createKatalog(katalog);
    createAntrean(antrean);
    createRiwayat(riwayat);

    isiDataAwal(katalog);       // data contoh (boleh dihapus)

    int pilih;
    do {
        tampilMenu();
        pilih = bacaAngka("Pilih menu (0-13): ", 0, 13);

        switch (pilih) {
            case 1:  menuTambah(katalog, riwayat);                  break;
            case 2:  menuLihat(katalog);                            break;
            case 3:  menuLihatTerbalik(katalog);                    break;
            case 4:  menuUbah(katalog, riwayat);                    break;
            case 5:  menuHapus(katalog, antrean, riwayat);          break;
            case 6:  menuSequential(katalog);                       break;
            case 7:  menuBinary(katalog);                           break;
            case 8:  menuBuatPesanan(katalog, antrean, riwayat);    break;
            case 9:  menuProsesPesanan(antrean, riwayat);           break;
            case 10: cout << "\n=== ANTREAN PESANAN ===\n";
                     tampilAntrean(antrean);                        break;
            case 11: tampilLaporan(antrean);                        break;
            case 12: cout << "\n=== RIWAYAT AKSI ===\n";
                     tampilRiwayat(riwayat);                        break;
            case 13: menuBatalPesanan(katalog, antrean, riwayat);   break;
            case 0:  cout << "\nTerima kasih sudah menyelamatkan makanan!\n"; break;
        }
    } while (pilih != 0);

    // bersihkan memori
    kosongkanKatalog(katalog);
    kosongkanAntrean(antrean);
    kosongkanRiwayat(riwayat);
    return 0;
}
