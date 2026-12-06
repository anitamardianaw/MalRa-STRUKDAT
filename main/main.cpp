#include <iostream>
#include <string>
#include "../mll/mll_ekskul.h"
#include "../bst/bst_presensi.h"
#include "../fitur/fitur_ekskul.h"
using namespace std;

// isi data awal biar pas dites ga kosong
void isiDataAwal(ListSiswa &LS, ListEkskul &LE) {
    InfotypeSiswa s1 = {"1001", "Anita Mardiana", "X IPA 1"};
    InfotypeSiswa s2 = {"1002", "Dillah Emeylia", "XI IPS 2"};
    InfotypeSiswa s3 = {"1003", "Farrell Jeremiah", "X IPA 2"};
    insertLastSiswa(LS, alokasiSiswa(s1));
    insertLastSiswa(LS, alokasiSiswa(s2));
    insertLastSiswa(LS, alokasiSiswa(s3));

    // beberapa jam sengaja disamain buat tes bentrok, ada juga kuota kecil buat tes penuh/waiting list
    InfotypeEkskul e1 = {"EKS01", "Basket", "Selasa 15:30", 2, 0};
    InfotypeEkskul e2 = {"EKS02", "Futsal", "Rabu 16:00", 15, 0};
    InfotypeEkskul e3 = {"EKS03", "Voli", "Jumat 15:30", 12, 0};
    InfotypeEkskul e4 = {"EKS04", "Badminton", "Kamis 15:30", 10, 0};
    InfotypeEkskul e5 = {"EKS05", "Teater", "Rabu 15:30", 12, 0};
    InfotypeEkskul e6 = {"EKS06", "Tari", "Kamis 16:00", 12, 0};
    InfotypeEkskul e7 = {"EKS07", "Debat", "Senin 15:30", 10, 0};
    InfotypeEkskul e8 = {"EKS08", "Bahasa Belanda", "Selasa 16:00", 15, 0};
    InfotypeEkskul e9 = {"EKS09", "Coding", "Jumat 16:00", 15, 0};
    InfotypeEkskul e10 = {"EKS10", "Pramuka", "Selasa 15:30", 20, 0}; // bentrok sama Basket
    InfotypeEkskul e11 = {"EKS11", "OSIS", "Senin 16:00", 15, 0};

    insertFirstEkskul(LE, alokasiEkskul(e1));
    insertFirstEkskul(LE, alokasiEkskul(e2));
    insertFirstEkskul(LE, alokasiEkskul(e3));
    insertFirstEkskul(LE, alokasiEkskul(e4));
    insertFirstEkskul(LE, alokasiEkskul(e5));
    insertFirstEkskul(LE, alokasiEkskul(e6));
    insertFirstEkskul(LE, alokasiEkskul(e7));
    insertFirstEkskul(LE, alokasiEkskul(e8));
    insertFirstEkskul(LE, alokasiEkskul(e9));
    insertFirstEkskul(LE, alokasiEkskul(e10));
    insertFirstEkskul(LE, alokasiEkskul(e11));

    // daftarin dillah ke ekskul voli dari awal
    daftarEkskulSiswa(LS, LE, "1002", "EKS03");
}

// tampilkan pilihan menu
void tampilMenu() {
    cout << "\n====================" << endl;
    cout << "     MENU EKSKUL    " << endl;
    cout << "====================" << endl;
    cout << "1. Tambah Data Siswa" << endl;
    cout << "2. Tambah Data Ekstrakurikuler" << endl;
    cout << "3. Tampilkan Seluruh Data Siswa dan Ekstrakurikuler" << endl;
    cout << "4. Pendaftaran Ekstrakurikuler Siswa" << endl;
    cout << "5. Tampilkan Ekstrakurikuler yang Diikuti Siswa" << endl;
    cout << "6. Pencatatan Presensi Siswa (BST)" << endl;
    cout << "7. Tampilkan Detail Presensi dan Ekstrakurikuler Siswa" << endl;
    cout << "8. Tampilkan Ekstrakurikuler Terpopuler dan Kurang Kuota" << endl;
    cout << "9. Pendaftaran Antrean Waiting List" << endl;
    cout << "10. Cetak Kartu Anggota Ekstrakurikuler" << endl;
    cout << "11. Tampilkan Statistik Kehadiran per Kelas" << endl;
    cout << "0. Keluar" << endl;
    cout << "Pilih menu: ";
}

int main() {
    ListSiswa LS;
    ListEkskul LE;
    TreePresensi TP;
    ListWaiting LW;

    createListSiswa(LS);
    createListEkskul(LE);
    createTree(TP);
    LW.first = NULL; // I.S. belum terdefinisi; F.S. waiting list jadi NULL

    isiDataAwal(LS, LE);

    int pilih = -1;
    while (pilih != 0) {
        tampilMenu();
        cin >> pilih;

        if (pilih == 1) {
            InfotypeSiswa data;
            cout << "NISN                                : ";
            cin >> data.nisn;
            cin.ignore();
            cout << "Nama Lengkap (contoh: Dillah Emeylia) : ";
            getline(cin, data.nama);
            cout << "Kelas                               : ";
            getline(cin, data.kelas);

            if (findSiswa(LS, data.nisn) == NULL) {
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
            cout << "Jam Kegiatan         : ";
            getline(cin, data.jamKegiatan);
            cout << "Kuota Peserta        : ";
            cin >> data.kuota;
            data.jumlahPeserta = 0;

            if (findEkskul(LE, data.kodeEkskul) == NULL) {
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
            cout << "NISN Siswa           : ";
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
            cout << "NISN Siswa                               : ";
            cin >> p.nisn;
            cout << "Kode Ekstrakurikuler                     : ";
            cin >> p.kodeEkskul;
            cout << "Tanggal (DD/MM/YYYY, contoh: 06/12/2026) : ";
            cin >> p.tanggal;
            cout << "Status Kehadiran (Hadir/Izin/Sakit)  : ";
            cin >> p.status;

            if (catatPresensiSiswa(TP, LS, p)) {
                cout << "Data presensi berhasil dicatat ke dalam BST." << endl;
            } else {
                cout << "Pencatatan presensi gagal. Pastikan data siswa dan keanggotaan ekstrakurikuler sesuai." << endl;
            }
        } else if (pilih == 7) {
            if (TP.root == NULL) {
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
            cout << "NISN Siswa           : ";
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
            cout << "NISN Siswa           : ";
            cin >> nisn;
            cout << "Kode Ekstrakurikuler : ";
            cin >> kode;
            cetakKartuAnggota(LS, LE, nisn, kode);
        } else if (pilih == 11) {
            if (TP.root == NULL) {
                cout << "Data presensi belum tersedia." << endl;
            } else {
                tampilStatistikKelas(TP.root, LS);
            }
        } else if (pilih != 0) {
            cout << "Pilihan menu tidak valid." << endl;
        }
    }

    return 0;
}