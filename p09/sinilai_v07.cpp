// SiNilai v0.7: hasil memecah v0.6 menjadi sembilan fungsi kecil (refactoring).
// Satu fungsi satu tugas; data dibagi lewat parameter dan return, bukan variabel global..
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

// Hanya konstanta yang boleh berada di luar fungsi, karena nilainya tidak pernah berubah.
const double W_KEHADIRAN = 0.10;
const double W_MINGGUAN = 0.45;
const double W_UTS = 0.25;
const double W_UAS = 0.20;

int bacaJumlah();
string bacaNama();
double bacaKomponen(string label);
void bacaData(string& nama, string& npm, double& kehadiran, double& mingguan, double& uts, double& uas);
double hitungNilaiAkhir(double kehadiran, double mingguan, double uts, double uas);
string hurufMutu(double nilai_akhir);
void cetakBaris(string nama, double nilai_akhir, string huruf, bool lulus);
void perbaruiPenghitung(char awal, int& a, int& b, int& c, int& d, int& e);
void cetakSebaran(int a, int b, int c, int d, int e);

int main() {
    cout << "=== SiNilai v0.7 ===\n";
    int peserta = bacaJumlah();
    cout << fixed << setprecision(2);

    double deret_nilai = 0;
    int lolos = 0;
    int mutu_a = 0, mutu_b = 0, mutu_c = 0, mutu_d = 0, mutu_e = 0;
    double rekor = -1;
    string pemegang_rekor;

    for (int ke = 1; ke <= peserta; ke++) {
        string nama, npm;
        double hadir = 0, mingguan = 0, ujian_tengah = 0, ujian_akhir = 0;

        cout << "\n--- Mahasiswa ke-" << ke << " dari " << peserta << " ---\n";
        bacaData(nama, npm, hadir, mingguan, ujian_tengah, ujian_akhir);

        double angka = hitungNilaiAkhir(hadir, mingguan, ujian_tengah, ujian_akhir);
        string huruf = hurufMutu(angka);
        bool lulus = angka >= 60;
        cetakBaris(nama, angka, huruf, lulus);

        deret_nilai += angka;
        if (lulus) {
            lolos++;
        }
        perbaruiPenghitung(huruf.front(), mutu_a, mutu_b, mutu_c, mutu_d, mutu_e);
        if (angka > rekor) {
            rekor = angka;
            pemegang_rekor = nama;
        }
    }

    cout << "\n=== Laporan Kelas ===\n";
    cout << "Jumlah mahasiswa : " << peserta << "\n";
    cout << "Lulus            : " << lolos << "\n";
    cout << "Belum lulus      : " << peserta - lolos << "\n";
    cout << "Rata-rata kelas  : " << deret_nilai / peserta << "\n";
    cout << "Tertinggi        : " << pemegang_rekor << " (" << rekor << ")\n";
    cetakSebaran(mutu_a, mutu_b, mutu_c, mutu_d, mutu_e);
    return 0;
}

// Minta jumlah mahasiswa sampai berupa bilangan bulat >= 1.
int bacaJumlah() {
    int banyak = 0;
    bool sah = false;
    cout << "Jumlah mahasiswa (paling sedikit 1): ";
    do {
        cin >> banyak;
        if (cin.fail() || banyak < 1) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Harus bilangan bulat paling sedikit 1. Coba lagi: ";
        } else {
            sah = true;
        }
    } while (!sah);
    cin.ignore(1000, '\n');
    return banyak;
}

// Minta nama sampai sah, lalu ubah ke bentuk Huruf Besar Di Awal Kata.
string bacaNama() {
    string isian;
    bool sah = false;
    do {
        cout << "Nama      : ";
        getline(cin, isian);
        bool ada_huruf = any_of(isian.begin(), isian.end(), [](char ch) { return ch != ' '; });
        bool ada_angka = any_of(isian.begin(), isian.end(), [](char ch) { return isdigit(ch) != 0; });
        if (!ada_huruf) {
            cout << "Nama tidak boleh kosong.\n";
        } else if (ada_angka) {
            cout << "Nama tidak boleh mengandung angka.\n";
        } else {
            sah = true;
        }
    } while (!sah);

    bool huruf_pertama = true;
    for (char& ch : isian) {
        if (ch == ' ') {
            huruf_pertama = true;
            continue;
        }
        ch = huruf_pertama ? toupper(ch) : tolower(ch);
        huruf_pertama = false;
    }
    return isian;
}

// Minta satu angka antara 0 dan 100. Hanya angka dalam rentang itu yang dikembalikan.
double bacaKomponen(string label) {
    double isian = 0;
    cout << label << " : ";
    for (;;) {
        cin >> isian;
        if (!cin.fail() && isian >= 0 && isian <= 100) {
            return isian;
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Harus angka 0 sampai 100. " << label << " : ";
    }
}

// Enam parameter referensi = enam "slot" milik pemanggil yang diisi di sini.
void bacaData(string& nama, string& npm, double& kehadiran, double& mingguan, double& uts, double& uas) {
    nama = bacaNama();
    cout << "NPM       : ";
    getline(cin, npm);
    kehadiran = bacaKomponen("Kehadiran ");
    mingguan = bacaKomponen("Mingguan  ");
    uts = bacaKomponen("UTS       ");
    uas = bacaKomponen("UAS       ");
    cin.ignore(1000, '\n');
}

double hitungNilaiAkhir(double kehadiran, double mingguan, double uts, double uas) {
    double bagian_hadir = kehadiran * W_KEHADIRAN;
    double bagian_mingguan = mingguan * W_MINGGUAN;
    double bagian_uts = uts * W_UTS;
    double bagian_uas = uas * W_UAS;
    return bagian_hadir + bagian_mingguan + bagian_uts + bagian_uas;
}

// Dibagi dua kelompok (>= 70 dan di bawahnya); tiap cabang langsung return.
string hurufMutu(double nilai_akhir) {
    if (nilai_akhir >= 70) {
        if (nilai_akhir >= 85) {
            return "A";
        }
        if (nilai_akhir >= 80) {
            return "B+";
        }
        if (nilai_akhir >= 75) {
            return "B";
        }
        return "C+";
    }
    if (nilai_akhir >= 60) {
        return "C";
    }
    if (nilai_akhir >= 50) {
        return "D";
    }
    return "E";
}

void cetakBaris(string nama, double nilai_akhir, string huruf, bool lulus) {
    cout << "  " << left << setw(20) << nama << right << setw(7) << nilai_akhir << "  ";
    cout << left << setw(3) << huruf;
    if (lulus) {
        cout << "Lulus" << "\n";
    } else {
        cout << "Belum lulus" << "\n";
    }
}

// Cari penghitung yang tepat dulu, baru dinaikkan satu kali di akhir.
void perbaruiPenghitung(char awal, int& a, int& b, int& c, int& d, int& e) {
    int* sasaran = &e;
    switch (awal) {
        case 'A':
            sasaran = &a;
            break;
        case 'B':
            sasaran = &b;
            break;
        case 'C':
            sasaran = &c;
            break;
        case 'D':
            sasaran = &d;
            break;
        default:
            break;
    }
    ++(*sasaran);
}

// Semua parameter pass by value: fungsi ini hanya membaca angka lalu mencetak.
void cetakSebaran(int a, int b, int c, int d, int e) {
    const string urutan_huruf = "ABCDE";
    const int isi[] = {a, b, c, d, e};
    cout << "Sebaran huruf mutu:\n";
    for (int idx = 0; idx < 5; idx++) {
        string batang;
        int sisa = isi[idx];
        while (sisa > 0) {
            batang += '#';
            sisa--;
        }
        cout << "  " << urutan_huruf[idx] << " : " << batang << " (" << isi[idx] << ")\n";
    }
}
