#include <iostream>
#include <string>
#include "../mll/mll_ekskul.h"
#include "../bst/bst_presensi.h"
#include "../fitur/fitur_ekskul.h"
using namespace std;

int main() {
    ListSiswa LS;
    ListEkskul LE;
    TreePresensi TP;
    ListWaiting LW;

    createListSiswa(LS);
    createListEkskul(LE);
    createTree(TP);
    LW.first = nullptr; // I.S. belum terdefinisi; F.S. waiting list jadi nullptr

    isiDataAwal(LS, LE);

    int pilih = -1;
    while (pilih != 0) {
        tampilMenu();
        cin >> pilih;

        if (pilih == 1) {
            InfotypeSiswa data;
            cout << "NISN : ";
            cin >> data.nisn;
            cin.ignore();
            cout << "Nama Lengkap (contoh: Dillah Emeylia) : ";
            getline(cin, data.nama);
            cout << "Kelas : ";
            getline(cin, data.kelas);

            if (findSiswa(LS, data.nisn) == nullptr) {
                insertLastSiswa(LS, alokasiSiswa(data));
                cout << "Data siswa berhasil ditambahkan." << endl;
            } else {
                cout << "NISN telah terdaftar dalam sistem." << endl;
            }
        } else if (pilih == 2) {
            InfotypeEkskul data;
            cout << "Kode Ekstrakurikuler : ";
            cin >> data.kodeEkskul;
            cin.ignore();
            cout << "Nama Ekstrakurikuler : ";
            getline(cin, data.namaEkskul);
            cout << "Jam Kegiatan (Hari JJ:MM, contoh: Selasa 15:30) : ";
            getline(cin, data.jamKegiatan);
            cout << "Kuota Peserta : ";
            cin >> data.kuota;
            data.jumlahPeserta = 0;

            if (findEkskul(LE, data.kodeEkskul) == nullptr) {
                insertFirstEkskul(LE, alokasiEkskul(data));
                cout << "Data ekstrakurikuler berhasil ditambahkan." << endl;
            } else {
                cout << "Kode ekstrakurikuler sudah digunakan." << endl;
            }
        } else if (pilih == 3) {
            cout << "\nDaftar Siswa" << endl;
            showAllSiswa(LS);
            cout << "\nDaftar Ekstrakurikuler" << endl;
            showAllEkskul(LE);
        } else if (pilih == 4) {
            string nisn, kode;
            cout << "NISN Siswa : ";
            cin >> nisn;
            cout << "Kode Ekstrakurikuler : ";
            cin >> kode;

            if (daftarEkskulSiswa(LS, LE, nisn, kode)) {
                cout << "Pendaftaran ekstrakurikuler berhasil dilakukan." << endl;
            } else {
                cout << "Pendaftaran gagal. Periksa ketersediaan data, kuota peserta, jadwal bentrok, atau status pendaftaran." << endl;
            }
        } else if (pilih == 5) {
            string nisn;
            cout << "NISN Siswa : ";
            cin >> nisn;
            showEkskulSiswa(findSiswa(LS, nisn));
        } else if (pilih == 6) {
            InfotypePresensi p;
            cout << "NISN Siswa : ";
            cin >> p.nisn;
            cout << "Kode Ekstrakurikuler : ";
            cin >> p.kodeEkskul;
            cout << "Tanggal (DD/MM/YYYY, contoh: 06/12/2026) : ";
            cin >> p.tanggal;
            cout << "Status Kehadiran (Hadir/Izin/Sakit) : ";
            cin >> p.status;

            if (catatPresensiSiswa(TP, LS, p)) {
                cout << "Data presensi berhasil dicatat ke dalam BST." << endl;
            } else {
                cout << "Pencatatan presensi gagal. Pastikan data siswa dan keanggotaan ekstrakurikuler sesuai." << endl;
            }
        } else if (pilih == 7) {
            if (TP.root == nullptr) {
                cout << "Data presensi belum tersedia." << endl;
            } else {
                tampilkanDetailPresensi(TP.root, LS);
            }
        } else if (pilih == 8) {
            int batas;
            cout << "Masukkan batas kuota minimal: ";
            cin >> batas;
            tampilEkskulTerpopuler(LE);
            cout << endl;
            tampilEkskulKurangKuota(LE, batas);
        } else if (pilih == 9) {
            string nisn, kode;
            cout << "NISN Siswa : ";
            cin >> nisn;
            cout << "Kode Ekstrakurikuler : ";
            cin >> kode;

            if (masukWaitingList(LW, LS, LE, nisn, kode)) {
                cout << "Siswa berhasil dimasukkan ke dalam waiting list." << endl;
            } else {
                cout << "Siswa tidak dapat masuk ke waiting list. Periksa status kuota, keanggotaan, atau antrean yang sudah ada." << endl;
            }
        } else if (pilih == 10) {
            string nisn, kode;
            cout << "NISN Siswa : ";
            cin >> nisn;
            cout << "Kode Ekstrakurikuler : ";
            cin >> kode;
            cetakKartuAnggota(LS, LE, nisn, kode);
        } else if (pilih == 11) {
            if (TP.root == nullptr) {
                cout << "Data presensi belum tersedia." << endl;
            } else {
                tampilStatistikKelas(TP.root, LS);
            }
        } else if (pilih == 12) {
            tampilWaitingList(LW);
        } else if (pilih != 0) {
            cout << "Pilihan menu tidak valid." << endl;
        }
    }

    return 0;
}