
#include <cstdio>
#include <cstdlib>
#include <cstring>

constexpr int MAKS_ANGGOTA = 10;
constexpr int PANJANG = 16;
constexpr int IURAN = 5000;

// Tingkat 1: fungsi utama
void tampilkanAnggota(const char nama[][PANJANG], const bool sudah[], const int tanggal[], int jumlah);
void catatPembayaran(const char nama[][PANJANG], bool sudah[], int tanggal[], int jumlah);
void tampilkanBelumBayar(const char nama[][PANJANG], const bool sudah[], const int tanggal[], int jumlah);
void cetakTotalKas(const bool sudah[], int jumlah);

// Tingkat 2: fungsi pembantu
int bacaBulat(const char* label, int bawah, int atas);
void cetakBaris(const char nama[][PANJANG], const bool sudah[], const int tanggal[], int i);
int hitungSudahBayar(const bool sudah[], int jumlah);

int main() {
    char nama[MAKS_ANGGOTA][PANJANG] = {
        "Andi", "Bayu", "Dina", "Eka",
        "Fajar", "Gita", "Hana", "Imam"
    };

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

// Membaca bilangan bulat sesuai batas yang ditentukan.
int bacaBulat(const char* label, int bawah, int atas) {
    // TODO: Implementasikan pembacaan dan validasi input.
    return bawah;
}

// Mencetak data satu anggota.
void cetakBaris(const char nama[][PANJANG], const bool sudah[], const int tanggal[], int i) {
    // TODO: Tampilkan nomor, nama, dan status pembayaran.
}

// Menghitung jumlah anggota yang sudah membayar.
int hitungSudahBayar(const bool sudah[], int jumlah) {
    // TODO: Hitung jumlah anggota yang sudah membayar.
    return 0;
}

// Menampilkan seluruh anggota beserta status pembayaran.
void tampilkanAnggota(const char nama[][PANJANG], const bool sudah[], const int tanggal[], int jumlah) {
    // TODO: Tampilkan seluruh daftar anggota.
}

// Mencatat pembayaran iuran anggota.
void catatPembayaran(const char nama[][PANJANG], bool sudah[], int tanggal[], int jumlah) {
    // TODO: Tampilkan daftar anggota.
    // TODO: Pilih anggota yang akan membayar.
    // TODO: Periksa apakah anggota sudah membayar.
    // TODO: Masukkan tanggal pembayaran.
    // TODO: Simpan status pembayaran.
}

// Menampilkan anggota yang belum membayar.
void tampilkanBelumBayar(const char nama[][PANJANG], const bool sudah[], const int tanggal[], int jumlah) {
    // TODO: Tampilkan anggota yang belum membayar.
    // TODO: Hitung jumlah anggota yang belum membayar.
    // TODO: Tampilkan pesan jika semua sudah membayar.
}

// Menampilkan total kas yang terkumpul.
void cetakTotalKas(const bool sudah[], int jumlah) {
    // TODO: Hitung jumlah anggota yang sudah membayar.
    // TODO: Hitung jumlah anggota yang belum membayar.
    // TODO: Hitung total kas (jumlah bayar * IURAN).
    // TODO: Tampilkan hasil perhitungan.
}