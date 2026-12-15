#include "FoodRescue.h"
#include <iomanip>
#include <sstream>
#include <cctype>

/* ============================================================
   FOODRESQUE - File 2 dari 3 : Foodresque.cpp (implementasi ADT)
   ============================================================ */


/* ============================================================
   FUNGSI BANTU UMUM
   ============================================================ */
string toUpper(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = toupper((unsigned char)s[i]);
    return s;
}

string toLower(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = tolower((unsigned char)s[i]);
    return s;
}

string angkaKeString(int n) {
    ostringstream oss;
    oss << n;
    return oss.str();
}

// ATRIBUT "Status Ketersediaan" -> otomatis menyesuaikan stok
void perbaruiStatus(Makanan &m) {
    if (m.stok > 0) m.status = "Tersedia";
    else            m.status = "Habis";
}

// ---- helper cetak tabel makanan ----
static void cetakGaris() {
    cout << string(84, '-') << "\n";
}

static void cetakHeaderTabel() {
    cetakGaris();
    cout << left << setw(4)  << "No"
         << setw(8)  << "ID"
         << setw(26) << "Nama Makanan"
         << setw(18) << "Kategori"
         << setw(12) << "Harga"
         << setw(6)  << "Stok"
         << setw(10) << "Status" << "\n";
    cetakGaris();
}

static void cetakBaris(Makanan m, int no) {
    cout << left << setw(4)  << no
         << setw(8)  << m.id
         << setw(26) << m.nama
         << setw(18) << m.kategori
         << setw(12) << ("Rp" + angkaKeString(m.harga))
         << setw(6)  << m.stok
         << setw(10) << m.status << "\n";
}


/* ############################################################
   #  STRUKTUR DATA 1 : DOUBLY LINKED LIST (KatalogMakanan)    #
   ############################################################ */

void createKatalog(KatalogMakanan &K) {
    K.first  = NULL;
    K.last   = NULL;
    K.jumlah = 0;
}

bool katalogKosong(KatalogMakanan K) {
    return K.first == NULL;
}

AddressMakanan alokasiMakanan(Makanan data) {
    AddressMakanan P = new NodeMakanan;
    perbaruiStatus(data);
    P->info = data;
    P->next = NULL;
    P->prev = NULL;
    return P;
}

/* ------------------------------------------------------------
   [CREATE] Tambah makanan (insert last)
   Return false jika ID sudah dipakai (ID harus unik)
   ------------------------------------------------------------ */
bool tambahMakanan(KatalogMakanan &K, Makanan data) {
    if (sequentialSearchID(K, data.id) != NULL) return false;

    AddressMakanan P = alokasiMakanan(data);
    if (K.first == NULL) {              // list masih kosong
        K.first = P;
        K.last  = P;
    } else {                            // sambung di belakang
        P->prev       = K.last;
        K.last->next  = P;
        K.last        = P;
    }
    K.jumlah++;
    return true;
}

/* ------------------------------------------------------------
   [READ / VIEW] Tampilkan seluruh data
   ------------------------------------------------------------ */
void tampilSemua(KatalogMakanan K) {
    if (katalogKosong(K)) {
        cout << "Katalog masih kosong.\n";
        return;
    }
    cetakHeaderTabel();
    int no = 1;
    AddressMakanan P = K.first;         // jalan maju lewat next
    while (P != NULL) {
        cetakBaris(P->info, no++);
        P = P->next;
    }
    cetakGaris();
    cout << "Total: " << K.jumlah << " jenis makanan\n";
}

void tampilTerbalik(KatalogMakanan K) {
    if (katalogKosong(K)) {
        cout << "Katalog masih kosong.\n";
        return;
    }
    cetakHeaderTabel();
    int no = 1;
    AddressMakanan P = K.last;          // jalan mundur lewat prev
    while (P != NULL) {
        cetakBaris(P->info, no++);
        P = P->prev;
    }
    cetakGaris();
    cout << "Total: " << K.jumlah << " jenis makanan (urutan terbalik)\n";
}

void tampilDetail(Makanan m) {
    cout << "  ID       : " << m.id       << "\n"
         << "  Nama     : " << m.nama     << "\n"
         << "  Kategori : " << m.kategori << "\n"
         << "  Harga    : Rp" << m.harga  << "\n"
         << "  Stok     : " << m.stok     << "\n"
         << "  Status   : " << m.status   << "\n";
}

/* ------------------------------------------------------------
   [UPDATE] Ubah data makanan berdasarkan ID (ID tidak berubah)
   ------------------------------------------------------------ */
bool updateMakanan(KatalogMakanan &K, string id, Makanan dataBaru) {
    AddressMakanan P = sequentialSearchID(K, id);
    if (P == NULL) return false;

    dataBaru.id = P->info.id;           // kunci unik tidak boleh berubah
    perbaruiStatus(dataBaru);           // status ikut stok
    P->info = dataBaru;
    return true;
}

/* ------------------------------------------------------------
   [DELETE] Hapus makanan berdasarkan ID
   Ada 4 kasus: satu-satunya node, node depan, node belakang, node tengah
   ------------------------------------------------------------ */
bool hapusMakanan(KatalogMakanan &K, string id) {
    AddressMakanan P = sequentialSearchID(K, id);
    if (P == NULL) return false;

    if (P == K.first && P == K.last) {          // satu-satunya node
        K.first = NULL;
        K.last  = NULL;
    } else if (P == K.first) {                  // hapus depan
        K.first       = P->next;
        K.first->prev = NULL;
    } else if (P == K.last) {                   // hapus belakang
        K.last        = P->prev;
        K.last->next  = NULL;
    } else {                                    // hapus tengah
        P->prev->next = P->next;
        P->next->prev = P->prev;
    }
    delete P;
    K.jumlah--;
    return true;
}

/* ------------------------------------------------------------
   [SEARCH] SEQUENTIAL SEARCH
   Menelusuri node satu per satu dari depan sampai belakang
   ------------------------------------------------------------ */
// Versi cari ID persis (dipakai untuk cek ID unik, update, delete, pesan)
AddressMakanan sequentialSearchID(KatalogMakanan K, string id) {
    AddressMakanan P = K.first;
    while (P != NULL) {
        if (P->info.id == id) return P;
        P = P->next;
    }
    return NULL;
}

// Versi tampil hasil: mode 1 = ID, 2 = Nama (mengandung kata), 3 = Kategori
void sequentialSearch(KatalogMakanan K, int mode, string keyword) {
    string key   = toLower(keyword);
    int    ketemu = 0;

    AddressMakanan P = K.first;
    while (P != NULL) {
        bool cocok = false;
        if (mode == 1)      cocok = (toLower(P->info.id) == key);
        else if (mode == 2) cocok = (toLower(P->info.nama).find(key)     != string::npos);
        else if (mode == 3) cocok = (toLower(P->info.kategori).find(key) != string::npos);

        if (cocok) {
            if (ketemu == 0) cetakHeaderTabel();
            ketemu++;
            cetakBaris(P->info, ketemu);
        }
        P = P->next;
    }

    if (ketemu == 0) {
        cout << "Data tidak ditemukan.\n";
    } else {
        cetakGaris();
        cout << ketemu << " data ditemukan (Sequential Search)\n";
    }
}

/* ------------------------------------------------------------
   [SEARCH] BINARY SEARCH berdasarkan ID
   Binary search butuh data terurut, jadi:
   1) salin alamat node ke array (vector)
   2) urutkan berdasarkan ID (Insertion Sort)
   3) cari dengan membagi dua rentang
   iterasi = jumlah langkah pencarian (untuk ditampilkan)
   ------------------------------------------------------------ */
AddressMakanan binarySearchID(KatalogMakanan K, string id, int &iterasi) {
    vector<AddressMakanan> arr;
    AddressMakanan P = K.first;
    while (P != NULL) {
        arr.push_back(P);
        P = P->next;
    }

    // Insertion Sort berdasarkan ID
    int n = (int)arr.size();
    for (int i = 1; i < n; i++) {
        AddressMakanan key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j]->info.id > key->info.id) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }

    // Binary Search
    int low = 0, high = n - 1;
    iterasi = 0;
    while (low <= high) {
        iterasi++;
        int mid = (low + high) / 2;
        if (arr[mid]->info.id == id)       return arr[mid];
        else if (arr[mid]->info.id < id)   low  = mid + 1;
        else                               high = mid - 1;
    }
    return NULL;
}

void kosongkanKatalog(KatalogMakanan &K) {
    AddressMakanan P = K.first;
    while (P != NULL) {
        AddressMakanan hapus = P;
        P = P->next;
        delete hapus;
    }
    createKatalog(K);
}


/* ############################################################
   #  STRUKTUR DATA 2 : QUEUE (AntreanPesanan) - FIFO          #
   ############################################################ */

void createAntrean(AntreanPesanan &Q) {
    Q.head            = NULL;
    Q.tail            = NULL;
    Q.jumlah          = 0;
    Q.counterNo       = 0;
    Q.totalPendapatan = 0;
    Q.pesananSelesai  = 0;
}

bool antreanKosong(AntreanPesanan Q) {
    return Q.head == NULL;
}

// ENQUEUE : pesanan baru masuk dari BELAKANG
void enqueue(AntreanPesanan &Q, Pesanan data) {
    AddressAntrean P = new NodeAntrean;
    P->info = data;
    P->next = NULL;
    if (Q.head == NULL) {
        Q.head = P;
        Q.tail = P;
    } else {
        Q.tail->next = P;
        Q.tail       = P;
    }
    Q.jumlah++;
}

// DEQUEUE : pesanan keluar dari DEPAN (yang paling lama menunggu)
bool dequeue(AntreanPesanan &Q, Pesanan &hasil) {
    if (antreanKosong(Q)) return false;

    AddressAntrean P = Q.head;
    hasil  = P->info;
    Q.head = P->next;
    if (Q.head == NULL) Q.tail = NULL;
    delete P;
    Q.jumlah--;
    return true;
}

// Hapus pesanan tertentu (dipakai untuk pembatalan)
bool hapusPesananByNo(AntreanPesanan &Q, int no, Pesanan &hasil) {
    AddressAntrean P = Q.head, prev = NULL;
    while (P != NULL && P->info.noPesanan != no) {
        prev = P;
        P = P->next;
    }
    if (P == NULL) return false;

    hasil = P->info;
    if (prev == NULL) Q.head = P->next;
    else              prev->next = P->next;
    if (P == Q.tail)  Q.tail = prev;
    delete P;
    Q.jumlah--;
    return true;
}

bool idAdaDiAntrean(AntreanPesanan Q, string idMakanan) {
    AddressAntrean P = Q.head;
    while (P != NULL) {
        if (P->info.idMakanan == idMakanan) return true;
        P = P->next;
    }
    return false;
}

void tampilAntrean(AntreanPesanan Q) {
    if (antreanKosong(Q)) {
        cout << "Antrean pesanan kosong.\n";
        return;
    }
    cout << string(92, '-') << "\n";
    cout << left << setw(8)  << "Urutan"
         << setw(12) << "No.Pesanan"
         << setw(24) << "Pembeli"
         << setw(26) << "Makanan"
         << setw(6)  << "Jml"
         << setw(16) << "Total" << "\n";
    cout << string(92, '-') << "\n";

    int urutan = 1;
    AddressAntrean P = Q.head;
    while (P != NULL) {
        cout << left << setw(8)  << urutan
             << setw(12) << ("#" + angkaKeString(P->info.noPesanan))
             << setw(24) << P->info.namaPembeli
             << setw(26) << P->info.namaMakanan
             << setw(6)  << P->info.jumlah
             << setw(16) << ("Rp" + angkaKeString(P->info.totalHarga));
        if (urutan == 1) cout << "<- DEPAN (diproses berikutnya)";
        cout << "\n";
        urutan++;
        P = P->next;
    }
    cout << string(92, '-') << "\n";
    cout << "Pesanan menunggu: " << Q.jumlah << "\n";
}

void kosongkanAntrean(AntreanPesanan &Q) {
    Pesanan tmp;
    while (dequeue(Q, tmp)) { }
}

/* ------------------------------------------------------------
   [TRANSAKSI] Buat pesanan: stok dikurangi saat pesanan masuk
   antrean (stok "dipesan"), lalu pesanan di-ENQUEUE.
   ------------------------------------------------------------ */
int buatPesanan(KatalogMakanan &K, AntreanPesanan &Q, string namaPembeli, string idMakanan, int jumlah) {
    AddressMakanan P = sequentialSearchID(K, idMakanan);
    if (P == NULL)             return -1;
    if (P->info.stok <= 0)     return -2;
    if (jumlah <= 0)           return -4;
    if (jumlah > P->info.stok) return -3;

    Pesanan ps;
    ps.noPesanan   = ++Q.counterNo;
    ps.namaPembeli = namaPembeli;
    ps.idMakanan   = P->info.id;
    ps.namaMakanan = P->info.nama;
    ps.jumlah      = jumlah;
    ps.totalHarga  = jumlah * P->info.harga;

    P->info.stok -= jumlah;             // kurangi stok
    perbaruiStatus(P->info);            // status otomatis Tersedia/Habis

    enqueue(Q, ps);                     // masuk antrean (FIFO)
    return ps.noPesanan;
}

// Proses pesanan paling depan (DEQUEUE) -> dianggap selesai / terjual
bool prosesPesanan(AntreanPesanan &Q, Pesanan &hasil) {
    if (!dequeue(Q, hasil)) return false;
    Q.totalPendapatan += hasil.totalHarga;
    Q.pesananSelesai++;
    return true;
}

void cetakStruk(Pesanan p) {
    cout << "\n+----------------------------------------+\n";
    cout << "|          STRUK FOODRESQUE              |\n";
    cout << "+----------------------------------------+\n";
    cout << "  No. Pesanan : #" << p.noPesanan   << "\n";
    cout << "  Pembeli     : "  << p.namaPembeli << "\n";
    cout << "  Makanan     : "  << p.namaMakanan << " (" << p.idMakanan << ")\n";
    cout << "  Jumlah      : "  << p.jumlah      << " porsi\n";
    cout << "  Total Bayar : Rp" << p.totalHarga << "\n";
    cout << "+----------------------------------------+\n";
}

void tampilLaporan(AntreanPesanan Q) {
    cout << "\n=== LAPORAN PENJUALAN SESI INI ===\n";
    cout << "  Pesanan menunggu   : " << Q.jumlah          << "\n";
    cout << "  Pesanan selesai    : " << Q.pesananSelesai  << "\n";
    cout << "  Total pendapatan   : Rp" << Q.totalPendapatan << "\n";
}


/* ############################################################
   #  STRUKTUR DATA 3 : STACK (RiwayatAksi) - LIFO             #
   ############################################################ */

void createRiwayat(RiwayatAksi &R) {
    R.top    = NULL;
    R.jumlah = 0;
}

bool riwayatKosong(RiwayatAksi R) {
    return R.top == NULL;
}

// PUSH : catat aksi baru di PUNCAK stack
void pushRiwayat(RiwayatAksi &R, string jenis, string keterangan, int noPesanan) {
    AddressRiwayat P = new NodeRiwayat;
    P->info.jenis      = jenis;
    P->info.keterangan = keterangan;
    P->info.noPesanan  = noPesanan;
    P->next = R.top;
    R.top   = P;
    R.jumlah++;
}

// POP : ambil & hapus aksi paling atas
bool popRiwayat(RiwayatAksi &R, Aksi &hasil) {
    if (riwayatKosong(R)) return false;
    AddressRiwayat P = R.top;
    hasil = P->info;
    R.top = P->next;
    delete P;
    R.jumlah--;
    return true;
}

// PEEK : lihat aksi paling atas tanpa menghapus
bool lihatTopRiwayat(RiwayatAksi R, Aksi &hasil) {
    if (riwayatKosong(R)) return false;
    hasil = R.top->info;
    return true;
}

void tampilRiwayat(RiwayatAksi R) {
    if (riwayatKosong(R)) {
        cout << "Riwayat aksi masih kosong.\n";
        return;
    }
    cout << string(70, '-') << "\n";
    cout << left << setw(6) << "No" << setw(10) << "Aksi" << "Keterangan" << "\n";
    cout << string(70, '-') << "\n";
    int no = 1;
    AddressRiwayat P = R.top;           // dari yang terbaru
    while (P != NULL) {
        cout << left << setw(6) << no++
             << setw(10) << P->info.jenis
             << P->info.keterangan << "\n";
        P = P->next;
    }
    cout << string(70, '-') << "\n";
    cout << "Total aksi tercatat: " << R.jumlah << " (terbaru di atas)\n";
}

void kosongkanRiwayat(RiwayatAksi &R) {
    Aksi tmp;
    while (popRiwayat(R, tmp)) { }
}

/* ------------------------------------------------------------
   Pembatalan sederhana: hanya aksi PESAN yang ada di puncak
   stack yang bisa dibatalkan. Pesanan dikeluarkan dari antrean
   dan stok dikembalikan.
   ------------------------------------------------------------ */
bool batalkanPesananTerakhir(KatalogMakanan &K, AntreanPesanan &Q, RiwayatAksi &R, string &pesan) {
    Aksi a;
    if (!lihatTopRiwayat(R, a)) {
        pesan = "Riwayat aksi kosong, tidak ada yang bisa dibatalkan.";
        return false;
    }
    if (a.jenis != "PESAN") {
        pesan = "Aksi terakhir (" + a.jenis + ") tidak bisa dibatalkan. Hanya pesanan terakhir yang bisa dibatalkan.";
        return false;
    }

    Pesanan ps;
    if (!hapusPesananByNo(Q, a.noPesanan, ps)) {
        pesan = "Pesanan #" + angkaKeString(a.noPesanan) + " sudah tidak ada di antrean.";
        return false;
    }

    AddressMakanan P = sequentialSearchID(K, ps.idMakanan);
    if (P != NULL) {
        P->info.stok += ps.jumlah;      // kembalikan stok
        perbaruiStatus(P->info);
    }

    popRiwayat(R, a);                   // POP aksi dari stack
    pesan = "Pesanan #" + angkaKeString(ps.noPesanan) + " (" + ps.namaMakanan + ") dibatalkan, stok dikembalikan.";
    return true;
}
