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
        } else if (pilih == 13) {
            int sub = -1;
            cout << "\nUtilitas / Uji BST" << endl;
            cout << "1. In-Order" << endl;
            cout << "2. Pre-Order" << endl;
            cout << "3. Post-Order" << endl;
            cout << "4. Info Tree (Jumlah Node, Tinggi, Min, Max)" << endl;
            cout << "5. Hapus Node BST berdasarkan NISN" << endl;
            cout << "Pilih: ";
            cin >> sub;

            if (sub == 1) {
                if (TP.root == nullptr) {
                    cout << "Tree presensi masih kosong." << endl;
                } else {
                    inOrder(TP.root);
                }
            } else if (sub == 2) {
                if (TP.root == nullptr) {
                    cout << "Tree presensi masih kosong." << endl;
                } else {
                    preOrder(TP.root);
                }
            } else if (sub == 3) {
                if (TP.root == nullptr) {
                    cout << "Tree presensi masih kosong." << endl;
                } else {
                    postOrder(TP.root);
                }
            } else if (sub == 4) {
                if (TP.root == nullptr) {
                    cout << "Tree presensi masih kosong." << endl;
                } else {
                    adrNode minNode = findMinNode(TP.root);
                    adrNode maxNode = findMaxNode(TP.root);
                    cout << "Jumlah Node : " << countNode(TP.root) << endl;
                    cout << "Tinggi Tree : " << treeHeight(TP.root) << endl;
                    if (minNode != nullptr && maxNode != nullptr) {
                        cout << "Min NISN : " << minNode->info.nisn << endl;
                        cout << "Max NISN : " << maxNode->info.nisn << endl;
                    }
                }
            } else if (sub == 5) {
                string nisnHapus;
                cout << "NISN yang ingin dihapus dari BST : ";
                cin >> nisnHapus;
                adrNode dihapus = nullptr;
                deleteNode(TP.root, nisnHapus, dihapus);
                if (dihapus != nullptr) {
                    cout << "Node presensi dengan NISN " << nisnHapus << " berhasil dihapus." << endl;
                } else {
                    cout << "Node dengan NISN tersebut tidak ditemukan di BST." << endl;
                }
            } else {
                cout << "Pilihan utilitas tidak valid." << endl;
            }
        } else if (pilih == 14) {
            int sub = -1;
            cout << "\nUtilitas / Uji MLL" << endl;
            cout << "1. Tampilkan Siswa dari Ekskul Tertentu" << endl;
            cout << "2. Hitung Jumlah Ekskul yang Diambil Siswa" << endl;
            cout << "3. Hitung Jumlah Siswa pada Ekskul Tertentu" << endl;
            cout << "Pilih: ";
            cin >> sub;

            if (sub == 1) {
                string kode;
                cout << "Kode Ekstrakurikuler : ";
                cin >> kode;
                showSiswaEkskul(LS, findEkskul(LE, kode));
            } else if (sub == 2) {
                string nisn;
                cout << "NISN Siswa : ";
                cin >> nisn;
                adrSiswa S = findSiswa(LS, nisn);
                if (S != nullptr) {
                    cout << "Jumlah ekskul yang diambil " << S->info.nama << " : "
                         << hitungEkskulSiswa(S) << endl;
                } else {
                    cout << "Siswa tidak ditemukan." << endl;
                }
            } else if (sub == 3) {
                string kode;
                cout << "Kode Ekstrakurikuler : ";
                cin >> kode;
                adrEkskul C = findEkskul(LE, kode);
                if (C != nullptr) {
                    cout << "Jumlah siswa pada " << C->info.namaEkskul << " : "
                         << hitungSiswaEkskul(LS, kode) << endl;
                } else {
                    cout << "Ekskul tidak ditemukan." << endl;
                }
            } else {
                cout << "Pilihan utilitas tidak valid." << endl;
            }
        } else if (pilih != 0) {
            cout << "Pilihan menu tidak valid." << endl;
        }
    }

    return 0;
}
