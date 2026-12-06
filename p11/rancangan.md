# Rancangan Top-Down: Kas Kelas

Rancangan ini ditulis sebelum `kaskelas.cpp` dibuat; kode hanya mengikuti keputusan di sini.

## 1. Masalah dan pengguna

Bendahara sebuah kelas menagih iuran kas tetap Rp5000 per anggota. Ia perlu melihat siapa yang
sudah dan belum bayar, mencatat pembayaran beserta tanggalnya, dan mengetahui total kas yang
terkumpul. Kelas berisi 8 anggota. Pengguna: satu bendahara, di satu komputer, lewat terminal.

## 2. Data yang disimpan (larik sejajar, indeks yang sama = satu anggota)

| Larik | Tipe | Isi | Berubah selama program? |
|---|---|---|---|
| `nama[MAKS_ANGGOTA][PANJANG]` | `char` (larik teks) | nama anggota | tidak |
| `sudah[MAKS_ANGGOTA]` | `bool` | `true` bila anggota sudah bayar | ya, saat pembayaran dicatat |
| `tanggal[MAKS_ANGGOTA]` | `int` | tanggal bayar 1 sampai 31, 0 bila belum | ya, saat pembayaran dicatat |
| `jumlah_anggota` | `int` | banyaknya anggota terpakai (8 dari daya tampung `MAKS_ANGGOTA` = 10) | tidak |

Konstanta: `MAKS_ANGGOTA` = 10, `PANJANG` = 16, `IURAN` = 5000.

## 3. Bagan hierarki

```
main
 |- bacaBulat              (tingkat 2, juga dipakai catatPembayaran)
 |- tampilkanAnggota       (tingkat 1)
 |    |- cetakBaris        (tingkat 2)
 |- catatPembayaran        (tingkat 1)
 |    |- tampilkanAnggota
 |    |- bacaBulat
 |- tampilkanBelumBayar    (tingkat 1)
 |    |- cetakBaris
 |    |- hitungSudahBayar  (tingkat 2)
 |- cetakTotalKas          (tingkat 1)
      |- hitungSudahBayar
```

## 4. Tabel fungsi

| Fungsi | Tugas (satu kalimat) | Parameter | Mengembalikan | Tahap |
|---|---|---|---|---|
| `main` | Menu utama berulang: daftar, catat, belum bayar, total kas, selesai | - | 0 | 1 |
| `bacaBulat(label, bawah, atas)` | Membaca bilangan bulat dalam rentang sampai sah | label, batas bawah, batas atas | `int` yang sah | 2 |
| `cetakBaris(nama, sudah, tanggal, i)` | Mencetak satu anggota beserta status bayarnya | tiga larik `const`, indeks | `void` | 2 |
| `hitungSudahBayar(sudah, jumlah)` | Menghitung banyaknya anggota yang sudah bayar | `sudah` `const`, jumlah | `int` | 2 |
| `tampilkanAnggota(nama, sudah, tanggal, jumlah)` | Mencetak seluruh anggota beserta status bayarnya | tiga larik `const`, jumlah | `void` | 2 |
| `catatPembayaran(nama, sudah, tanggal, jumlah)` | Mencatat pembayaran satu anggota bila belum bayar | `nama` `const`; `sudah` dan `tanggal` diubah | `void` | 3 |
| `tampilkanBelumBayar(nama, sudah, tanggal, jumlah)` | Mencetak hanya anggota yang belum bayar dan banyaknya | tiga larik `const`, jumlah | `void` | 3 |
| `cetakTotalKas(sudah, jumlah)` | Mencetak yang sudah bayar, yang belum, dan total kas | `sudah` `const`, jumlah | `void` | 3 |

## 5. Rencana tahap

1. Tahap 1 (kerangka): konstanta, semua prototipe, `main` lengkap, semua fungsi stub. Dibangun, dijalankan, menu bisa dipilih.
2. Tahap 2: `bacaBulat`, `cetakBaris`, `hitungSudahBayar`, `tampilkanAnggota`. Menu 1 sudah benar dan masukan salah sudah ditolak.
3. Tahap 3: `catatPembayaran`, `tampilkanBelumBayar`, `cetakTotalKas`. Semua menu bekerja; uji dengan `contoh_masukan.txt`.

## 6. Uji yang direncanakan

1. Catat Dina (nomor 3) bayar tanggal 12: berhasil dan daftar menampilkan "sudah bayar (tgl 12)"; catat Dina lagi: ditolak "sudah bayar tanggal 12".
2. Setelah Dina bayar, menu "belum bayar" mencetak 7 anggota tanpa Dina dan "Total 7 anggota belum bayar".
3. Nomor anggota `abc`, `99`, `3x`, tanggal `0` dan `32`, serta pilihan menu `x`: semuanya ditolak, tidak ada perulangan tanpa akhir.
4. Setelah Dina (tgl 12) dan Bayu (tgl 2) bayar: total kas menunjukkan sudah bayar 2, belum bayar 6, total kas 10000.
