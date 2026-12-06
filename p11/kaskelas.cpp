// Kas Kelas: daftar anggota, catat pembayaran iuran, siapa belum bayar, total kas.
// Dirancang top-down (lihat rancangan.md): main hanya menu dan pemanggilan fungsi.
#include <cstdio>
#include <cstdlib>
#include <cstring>

constexpr int MAKS_ANGGOTA = 10;
constexpr int PANJANG = 16;      // panjang tempat nama, termasuk '\0'
constexpr int IURAN = 5000;      // iuran per anggota (rupiah)

// Tingkat 1: sub-masalah yang dipanggil main
void tampilkanAnggota(const char nama[][PANJANG], const bool sudah[], const int tanggal[], int jumlah);
void catatPembayaran(const char nama[][PANJANG], bool sudah[], int tanggal[], int jumlah);
void tampilkanBelumBayar(const char nama[][PANJANG], const bool sudah[], const int tanggal[], int jumlah);
void cetakTotalKas(const bool sudah[], int jumlah);
// Tingkat 2: pembantu (bacaBulat juga dipakai main)
int bacaBulat(const char* label, int bawah, int atas);
void cetakBaris(const char nama[][PANJANG], const bool sudah[], const int tanggal[], int i);
int hitungSudahBayar(const bool sudah[], int jumlah);

int main() {
    char nama[MAKS_ANGGOTA][PANJANG] = {"Andi", "Bayu", "Dina", "Eka", "Fajar", "Gita", "Hana", "Imam"};
    bool sudah[MAKS_ANGGOTA] = {};
    int tanggal[MAKS_ANGGOTA] = {};
    const int jumlah_anggota = 8;

    for (int pilihan = -1; pilihan != 0;) {
        std::printf("\n=== Kas Kelas ===\n");
        std::printf("1. Daftar anggota\n");
        std::printf("2. Catat pembayaran\n");
        std::printf("3. Yang belum bayar\n");
        std::printf("4. Total kas\n");
        std::printf("0. Selesai\n");
        pilihan = bacaBulat("Pilihan", 0, 4);

        switch (pilihan) {
            case 1:
                tampilkanAnggota(nama, sudah, tanggal, jumlah_anggota);
                break;
            case 2:
                catatPembayaran(nama, sudah, tanggal, jumlah_anggota);
                break;
            case 3:
                tampilkanBelumBayar(nama, sudah, tanggal, jumlah_anggota);
                break;
            case 4:
                cetakTotalKas(sudah, jumlah_anggota);
                break;
            default:
                std::printf("Kas ditutup. Terima kasih.\n");
        }
    }
    return 0;
}

// Membaca satu baris dan menerimanya hanya bila isinya satu bilangan bulat dalam [bawah, atas].
// Baris yang terlalu panjang ditolak dan sisanya dibuang. Jika masukan habis (EOF), mengembalikan bawah.
int bacaBulat(const char* label, int bawah, int atas) {
    char baris[32];
    for (;;) {
        std::printf("%s: ", label);
        if (std::fgets(baris, sizeof baris, stdin) == nullptr) {
            return bawah;
        }
        const std::size_t panjang = std::strlen(baris);
        const bool terlalu_panjang = (panjang == sizeof baris - 1 && baris[panjang - 1] != '\n');
        if (terlalu_panjang) {
            int c = 0;
            while ((c = std::getchar()) != '\n' && c != EOF) {
            }
        } else {
            char* akhir = nullptr;
            const long nilai = std::strtol(baris, &akhir, 10);
            if (akhir != baris && (*akhir == '\n' || *akhir == '\0') && nilai >= bawah && nilai <= atas) {
                return static_cast<int>(nilai);
            }
        }
        std::printf("Harus bilangan bulat %d sampai %d. ", bawah, atas);
    }
}

// Mencetak satu anggota: nomor, nama, dan status bayar beserta tanggalnya.
void cetakBaris(const char nama[][PANJANG], const bool sudah[], const int tanggal[], int i) {
    if (sudah[i]) {
        std::printf("%2d  %-10s sudah bayar (tgl %d)\n", i + 1, nama[i], tanggal[i]);
    } else {
        std::printf("%2d  %-10s belum bayar\n", i + 1, nama[i]);
    }
}

// Menghitung banyaknya anggota yang sudah bayar.
int hitungSudahBayar(const bool sudah[], int jumlah) {
    int banyak = 0;
    for (int i = 0; i < jumlah; i++) {
        if (sudah[i]) {
            banyak++;
        }
    }
    return banyak;
}

// Mencetak seluruh anggota beserta status bayarnya.
void tampilkanAnggota(const char nama[][PANJANG], const bool sudah[], const int tanggal[], int jumlah) {
    std::printf("\n--- Daftar Anggota ---\n");
    for (int i = 0; i < jumlah; i++) {
        cetakBaris(nama, sudah, tanggal, i);
    }
}

// Satu pencatatan: pilih anggota, tolak bila sudah bayar, lalu catat tanggal bayarnya.
void catatPembayaran(const char nama[][PANJANG], bool sudah[], int tanggal[], int jumlah) {
    tampilkanAnggota(nama, sudah, tanggal, jumlah);
    const int nomor = bacaBulat("Nomor anggota yang bayar (0 batal)", 0, jumlah);
    if (nomor == 0) {
        std::printf("Pencatatan dibatalkan.\n");
        return;
    }
    const int i = nomor - 1;
    if (sudah[i]) {
        std::printf("%s sudah bayar tanggal %d.\n", nama[i], tanggal[i]);
        return;
    }
    tanggal[i] = bacaBulat("Tanggal bayar (1-31)", 1, 31);
    sudah[i] = true;
    std::printf("Iuran %s sebesar %d dicatat tanggal %d.\n", nama[i], IURAN, tanggal[i]);
}

// Mencetak hanya anggota yang belum bayar, beserta banyaknya; memberi tahu bila semua sudah.
void tampilkanBelumBayar(const char nama[][PANJANG], const bool sudah[], const int tanggal[], int jumlah) {
    std::printf("\n--- Belum Bayar ---\n");
    for (int i = 0; i < jumlah; i++) {
        if (!sudah[i]) {
            cetakBaris(nama, sudah, tanggal, i);
        }
    }
    const int belum = jumlah - hitungSudahBayar(sudah, jumlah);
    if (belum == 0) {
        std::printf("Semua anggota sudah bayar.\n");
    } else {
        std::printf("Total %d anggota belum bayar.\n", belum);
    }
}

// Mencetak banyaknya anggota yang sudah bayar, yang belum, dan total kas terkumpul.
void cetakTotalKas(const bool sudah[], int jumlah) {
    const int bayar = hitungSudahBayar(sudah, jumlah);
    std::printf("\n--- Total Kas ---\n");
    std::printf("Sudah bayar : %d\n", bayar);
    std::printf("Belum bayar : %d\n", jumlah - bayar);
    std::printf("Total kas   : %d\n", bayar * IURAN);
}
