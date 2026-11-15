// SiNilai v0.6: v0.5 yang tangguh terhadap masukan salah. Dibangun di atas v0.5 (laporan kelas).
// Yang baru: angka dibaca dengan aman (cin.fail, clear, ignore), nama divalidasi dan dirapikan
// huruf per huruf. Perhatikan: pola pembacaan aman ditulis berulang untuk empat komponen;
// itu sengaja, supaya di Pertemuan 9 kamu merasakan sendiri gunanya fungsi.
#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

int main()
{
    const double KOEF_HADIR = 0.10;
    const double KOEF_MINGGUAN = 0.45;
    const double KOEF_UTS = 0.25;
    const double KOEF_UAS = 0.20;
    const double PASSING_GRADE = 60;

    int total = 0;
    cout << "=== SiNilai v0.6 ===\n";
    cout << "Masukkan jumlah mahasiswa: ";
    cin >> total;
    while (cin.fail() || total <= 0)
    {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Input tidak valid. Masukkan jumlah mahasiswa: ";
        cin >> total;
    }
    // TODO 1: do-while di atas berputar tanpa henti kalau pengguna mengetik huruf (cin gagal, isi jadi 0).
    //         Ganti dengan pola input_aman.cpp: baca sekali, lalu while (cin.fail() || jumlah_mahasiswa < 1)
    //         { cin.clear(); cin.ignore(1000, '\n'); minta lagi; }.

    cin.ignore(1000, '\n'); // buang Enter yang tersisa setelah angka, supaya getline nama tidak memungutnya

    cout << fixed << setprecision(2);

    double sigma_nilai = 0;
    int yang_lulus = 0;
    int mutu_a = 0, mutu_b = 0, mutu_c = 0, mutu_d = 0, mutu_e = 0;
    double rekor = -1;
    string pemegang_rekor;

    for (int ke = 1; ke <= total; ke++)
    {
        string nm;
        string npm;
        double n_hadir = 0;
        double n_mingguan = 0;
        double n_uts = 0;
        double n_uas = 0;

        cout << "\n--- Mahasiswa ke-" << ke << " dari " << total << " ---\n";

        cout << "Nama      : ";
        getline(cin, nm);
        // TODO 2: bungkus pembacaan nama dengan do-while seperti validasi_nama.cpp: ulangi selama nama
        //         kosong atau hanya spasi, atau mengandung angka. Periksa huruf per huruf dengan for.
        bool ulangi = true;
        while (ulangi)
        {
            int huruf = 0;
            int angka = 0;

            for (size_t j = 0; j < nm.size(); j++)
            {
                unsigned char c = nm[j];
                huruf += isalpha(c) ? 1 : 0;
                angka += isdigit(c) ? 1 : 0;
            }

            if (huruf == 0 || angka > 0)
            {
                cout << "Nama tidak valid. Masukkan nama lagi: ";
                getline(cin, nm);
            }
            else
            {
                ulangi = false;
            }
        }
        // TODO 3: rapikan nama seperti rapikan_nama.cpp: huruf pertama tiap kata besar, sisanya kecil.
        string nama_rapi = "";
        bool kapital = true;
        for (size_t j = 0; j < nm.size(); j++)
        {
            unsigned char c = nm[j];
            if (c == ' ')
            {
                nama_rapi += ' ';
                kapital = true;
            }
            else if (kapital)
            {
                nama_rapi += (char)toupper(c);
                kapital = false;
            }
            else
            {
                nama_rapi += (char)tolower(c);
            }
        }
        nm = nama_rapi;

        cout << "NPM       : ";
        getline(cin, npm);

        // TODO 4: tambahkan while (cin.fail() || kehadiran < 0 || kehadiran > 100) { clear; ignore; minta lagi; }
        cout << "Kehadiran : ";
        cin >> n_hadir;
        while (cin.fail() || n_hadir < 0 || n_hadir > 100)
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Kehadiran tidak valid. Masukkan lagi: ";
            cin >> n_hadir;
        }

        cout << "Mingguan  : ";
        cin >> n_mingguan;
        while (cin.fail() || n_mingguan < 0 || n_mingguan > 100)
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Mingguan tidak valid. Masukkan lagi: ";
            cin >> n_mingguan;
        }

        cout << "UTS       : ";
        cin >> n_uts;
        while (cin.fail() || n_uts < 0 || n_uts > 100)
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "UTS tidak valid. Masukkan lagi: ";
            cin >> n_uts;
        }

        cout << "UAS       : ";
        cin >> n_uas;
        while (cin.fail() || n_uas < 0 || n_uas > 100)
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "UAS tidak valid. Masukkan lagi: ";
            cin >> n_uas;
        }
        // TODO 5: ulangi pola TODO 4 untuk mingguan, uts, dan uas (ya, empat kali; catat rasanya).

        cin.ignore(1000, '\n'); // buang Enter setelah uas, supaya getline nama mahasiswa berikutnya bersih

        double total_akhir = n_hadir * KOEF_HADIR + n_mingguan * KOEF_MINGGUAN + n_uts * KOEF_UTS + n_uas * KOEF_UAS;

        // dicek dari batas bawah ke atas
        string grade;
        if (total_akhir < 40)
            grade = "E";
        else if (total_akhir < 60)
            grade = "D";
        else if (total_akhir < 65)
            grade = "C";
        else if (total_akhir < 70)
            grade = "C+";
        else if (total_akhir < 75)
            grade = "B";
        else if (total_akhir < 80)
            grade = "B+";
        else
            grade = "A";

        bool passed = total_akhir >= PASSING_GRADE;

        cout << "  " << left << setw(20) << nm << right << setw(7) << total_akhir
             << "  " << left << setw(3) << grade
             << (passed ? "Lulus" : "Belum lulus") << "\n";

        sigma_nilai += total_akhir;
        if (passed)
            yang_lulus += 1;

        char awalan = grade[0];
        if (awalan == 'A')
            mutu_a++;
        else if (awalan == 'B')
            mutu_b++;
        else if (awalan == 'C')
            mutu_c++;
        else if (awalan == 'D')
            mutu_d++;
        else
            mutu_e++;

        if (total_akhir > rekor)
        {
            rekor = total_akhir;
            pemegang_rekor = nm;
        }
    }

    cout << "\n=== Laporan Kelas ===\n";
    cout << "Jumlah mahasiswa : " << total << "\n";
    cout << "Lulus            : " << yang_lulus << "\n";
    cout << "Belum lulus      : " << total - yang_lulus << "\n";
    cout << "Rata-rata kelas  : " << sigma_nilai / total << "\n";
    cout << "Tertinggi        : " << pemegang_rekor << " (" << rekor << ")\n";

    cout << "\nSebaran huruf mutu:\n";
    for (char h = 'A'; h <= 'E'; h++)
    {
        int cacah = (h == 'A')   ? mutu_a
                    : (h == 'B') ? mutu_b
                    : (h == 'C') ? mutu_c
                    : (h == 'D') ? mutu_d
                                 : mutu_e;

        cout << h << " | " << string(cacah, '#') << " " << cacah << "\n";
    }
    return 0;
}