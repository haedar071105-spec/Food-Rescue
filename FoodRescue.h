#ifndef FOODRESQUE_H
#define FOODRESQUE_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

/* ============================================================
   FOODRESQUE - Sistem Penjualan Makanan Surplus Harian
   File 1 dari 3 : Foodresque.h  (deklarasi ADT)

   Isi file ini:
   [1] ATRIBUT DATA MAKANAN
   [2] STRUKTUR DATA 1 : DOUBLY LINKED LIST  (KatalogMakanan)
   [3] STRUKTUR DATA 2 : QUEUE               (AntreanPesanan)
   [4] STRUKTUR DATA 3 : STACK               (RiwayatAksi)
   ============================================================ */


/* ============================================================
   [1] ATRIBUT DATA MAKANAN
   ============================================================ */
struct Makanan {
    string id;        // ATRIBUT 1: ID Makanan (kunci unik, contoh FR01)
    string nama;      // ATRIBUT 2: Nama Makanan
    string kategori;  // ATRIBUT 3: Kategori (Makanan Berat, Roti & Pastry, dll)
    int    harga;     // ATRIBUT 4: Harga (angka positif)
    int    stok;      // ATRIBUT 5: Stok / Porsi (>= 0)
    string status;    // ATRIBUT 6: Status Ketersediaan (Tersedia / Habis, otomatis dari stok)
};


/* ============================================================
   [2] STRUKTUR DATA 1 : DOUBLY LINKED LIST
       Penyimpanan utama data makanan (KatalogMakanan)
   ============================================================ */
typedef struct NodeMakanan *AddressMakanan;

struct NodeMakanan {
    Makanan        info;   // data makanan
    AddressMakanan next;   // penunjuk ke node berikutnya
    AddressMakanan prev;   // penunjuk ke node sebelumnya (ciri Doubly Linked List)
};

struct KatalogMakanan {
    AddressMakanan first;  // node paling depan
    AddressMakanan last;   // node paling belakang
    int            jumlah; // banyak data
};


/* ============================================================
   [3] STRUKTUR DATA 2 : QUEUE (FIFO)
       Antrean pesanan / transaksi masuk (AntreanPesanan)
   ============================================================ */
struct Pesanan {
    int    noPesanan;     // nomor pesanan (otomatis naik)
    string namaPembeli;
    string idMakanan;
    string namaMakanan;
    int    jumlah;
    int    totalHarga;
};

typedef struct NodeAntrean *AddressAntrean;

struct NodeAntrean {
    Pesanan        info;
    AddressAntrean next;
};

struct AntreanPesanan {
    AddressAntrean head;           // DEPAN antrean (keluar duluan)
    AddressAntrean tail;           // BELAKANG antrean (masuk baru)
    int            jumlah;         // pesanan yang sedang menunggu
    int            counterNo;      // penghitung nomor pesanan
    int            totalPendapatan;// pendapatan dari pesanan yang sudah diproses
    int            pesananSelesai; // jumlah pesanan yang sudah diproses
};


/* ============================================================
   [4] STRUKTUR DATA 3 : STACK (LIFO)
       Log aksi / riwayat selama sesi (RiwayatAksi)
   ============================================================ */
struct Aksi {
    string jenis;       // TAMBAH, UBAH, HAPUS, PESAN, PROSES
    string keterangan;
    int    noPesanan;   // diisi untuk aksi PESAN (0 jika bukan)
};

typedef struct NodeRiwayat *AddressRiwayat;

struct NodeRiwayat {
    Aksi           info;
    AddressRiwayat next;
};

struct RiwayatAksi {
    AddressRiwayat top;     // aksi paling baru
    int            jumlah;
};


/* ============================================================
   FUNGSI BANTU UMUM
   ============================================================ */
string toUpper(string s);
string toLower(string s);
string angkaKeString(int n);
void   perbaruiStatus(Makanan &m);   // status otomatis dari stok


/* ============================================================
   FUNGSI DOUBLY LINKED LIST (KatalogMakanan)
   ============================================================ */
void           createKatalog(KatalogMakanan &K);
bool           katalogKosong(KatalogMakanan K);
AddressMakanan alokasiMakanan(Makanan data);

// ---- [CREATE] ----
bool tambahMakanan(KatalogMakanan &K, Makanan data);

// ---- [READ / VIEW] ----
void tampilSemua(KatalogMakanan K);       // depan -> belakang
void tampilTerbalik(KatalogMakanan K);    // belakang -> depan (pakai prev)
void tampilDetail(Makanan m);

// ---- [UPDATE] ----
bool updateMakanan(KatalogMakanan &K, string id, Makanan dataBaru);

// ---- [DELETE] ----
bool hapusMakanan(KatalogMakanan &K, string id);

// ---- [SEARCH] ----
AddressMakanan sequentialSearchID(KatalogMakanan K, string id);               // dipakai internal
void           sequentialSearch(KatalogMakanan K, int mode, string keyword);  // 1=ID, 2=Nama, 3=Kategori
AddressMakanan binarySearchID(KatalogMakanan K, string id, int &iterasi);     // data diurutkan dulu

void kosongkanKatalog(KatalogMakanan &K);


/* ============================================================
   FUNGSI QUEUE (AntreanPesanan) + LOGIKA TRANSAKSI
   ============================================================ */
void createAntrean(AntreanPesanan &Q);
bool antreanKosong(AntreanPesanan Q);
void enqueue(AntreanPesanan &Q, Pesanan data);
bool dequeue(AntreanPesanan &Q, Pesanan &hasil);
bool hapusPesananByNo(AntreanPesanan &Q, int no, Pesanan &hasil);
bool idAdaDiAntrean(AntreanPesanan Q, string idMakanan);
void tampilAntrean(AntreanPesanan Q);
void kosongkanAntrean(AntreanPesanan &Q);

// ---- [TRANSAKSI] ----
// return: nomor pesanan (> 0) jika sukses
//         -1 ID tidak ditemukan, -2 stok habis, -3 stok tidak cukup, -4 jumlah tidak valid
int  buatPesanan(KatalogMakanan &K, AntreanPesanan &Q, string namaPembeli, string idMakanan, int jumlah);
bool prosesPesanan(AntreanPesanan &Q, Pesanan &hasil);
void cetakStruk(Pesanan p);
void tampilLaporan(AntreanPesanan Q);


/* ============================================================
   FUNGSI STACK (RiwayatAksi)
   ============================================================ */
void createRiwayat(RiwayatAksi &R);
bool riwayatKosong(RiwayatAksi R);
void pushRiwayat(RiwayatAksi &R, string jenis, string keterangan, int noPesanan);
bool popRiwayat(RiwayatAksi &R, Aksi &hasil);
bool lihatTopRiwayat(RiwayatAksi R, Aksi &hasil);
void tampilRiwayat(RiwayatAksi R);
void kosongkanRiwayat(RiwayatAksi &R);

// Pembatalan sederhana: membatalkan PESANAN terakhir (stok dikembalikan)
bool batalkanPesananTerakhir(KatalogMakanan &K, AntreanPesanan &Q, RiwayatAksi &R, string &pesan);

#endif
