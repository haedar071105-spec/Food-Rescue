# Foodresque

Sistem penjualan makanan surplus harian (food rescue) berbasis **C++ CLI**.
Dibuat untuk tugas Struktur Data dengan pemisahan ADT.

## Struktur File

| File | Isi |
|------|-----|
| `Foodresque.h` | Deklarasi tipe data (atribut makanan, Doubly Linked List, Queue, Stack) dan prototipe fungsi |
| `Foodresque.cpp` | Implementasi seluruh ADT, pencarian, dan logika transaksi |
| `main.cpp` | Menu CLI, validasi input, pemanggilan fungsi ADT |

## Struktur Data

| Struktur Data | ADT | Fungsi |
|---------------|-----|--------|
| Doubly Linked List | `KatalogMakanan` | Penyimpanan utama data makanan |
| Queue (FIFO) | `AntreanPesanan` | Antrean pesanan / transaksi masuk |
| Stack (LIFO) | `RiwayatAksi` | Log aksi selama sesi + pembatalan pesanan terakhir |

## Atribut Data Makanan

| Atribut | Keterangan |
|---------|------------|
| ID Makanan | Kunci unik (huruf/angka, 2-10 karakter), contoh `FR01` |
| Nama Makanan | Maks 25 karakter |
| Kategori | Makanan Berat, Roti & Pastry, Minuman, Buah & Sayur |
| Harga | Angka positif |
| Stok / Porsi | Angka >= 0 |
| Status Ketersediaan | `Tersedia` / `Habis`, otomatis mengikuti stok |

## Fitur

- **CRUD**: tambah, lihat, ubah, dan hapus data makanan
- **Transaksi (Queue)**: buat pesanan (enqueue), proses pesanan terdepan (dequeue) dengan struk, lihat antrean, laporan penjualan
- **Pencarian**: Sequential Search (ID / nama / kategori) dan Binary Search (ID)
- **View**: tampil depan ke belakang dan belakang ke depan
- **Riwayat (Stack)**: log aksi terbaru di atas, plus pembatalan pesanan terakhir (undo)
- **Validasi CLI**: angka, rentang, input kosong, ID duplikat, panjang teks, dan konfirmasi y/n

## Aturan Bisnis

- Stok berkurang saat pesanan masuk antrean, dan dikembalikan jika pesanan dibatalkan.
- Makanan yang masih ada di antrean tidak bisa dihapus.
- Pembatalan hanya berlaku untuk aksi `PESAN` yang ada di puncak stack.

## Cara Compile & Jalankan

```bash
g++ Foodresque.cpp main.cpp -o foodresque
./foodresque        # Windows: foodresque.exe
```

Di Code::Blocks: tambahkan ketiga file ke satu project, lalu Build & Run.

## Anggota Kelompok

| Nama | NIM |
|------|-----|
| (isi) | (isi) |
