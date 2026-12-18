#include <iostream>
#include "fitur_ekskul.h"
using namespace std;

// inti tubes: cek jadwal ekskul target bentrok ga sama ekskul yg udah diambil siswa
bool cekBentrokJadwal(adrSiswa S, string jamTarget) {
    // I.S. S & jamTarget ada; F.S. balikin true kalau jadwal target bentrok dengan ekskul yg sudah diambil S
    bool bentrok = false;
    if (S != nullptr) {
        adrRelasi R = S->firstRelasi;
        while (R != nullptr && !bentrok) {
            if (R->ekskul != nullptr && R->ekskul->info.jamKegiatan == jamTarget) {
                bentrok = true;
            } else {
                R = R->next;
            }
        }
    }
    return bentrok;
}

// inti tubes: daftar ekskul + cek kuota & bentrok jadwal
bool daftarEkskulSiswa(ListSiswa LS, ListEkskul LE, string nisn, string kodeEkskul) {
    // I.S. LS, LE, nisn & kode ada; F.S. relasi masuk kalau kuota cukup & jadwal tidak bentrok
    bool berhasil = false;
    adrSiswa S = findSiswa(LS, nisn);
    adrEkskul C = findEkskul(LE, kodeEkskul);

    if (S != nullptr && C != nullptr) {
        bool sudahAmbil = (findRelasi(S, kodeEkskul) != nullptr);
        bool kuotaPenuh = (C->info.jumlahPeserta >= C->info.kuota);
        bool jadwalBentrok = cekBentrokJadwal(S, C->info.jamKegiatan);

        if (!sudahAmbil && !kuotaPenuh && !jadwalBentrok) {
            insertLastRelasi(S, alokasiRelasi(C));
            berhasil = true;
        }
    }
    return berhasil;
}

// inti tubes: ekskul terpopuler tanpa ubah list asli
void tampilEkskulTerpopuler(ListEkskul LE) {
    // I.S. LE ada; F.S. cetak ekskul urut peserta terbanyak tanpa ubah LE asli
    if (LE.first == nullptr) {
        cout << "Belum ada data ekskul." << endl;
    } else {
        // disalin ke list baru biar urutan LE aslinya ga ikut keacak
        ListEkskul salinan;
        createListEkskul(salinan);
        adrEkskul curr = LE.first;
        while (curr != nullptr) {
            adrEkskul nodeBaru = alokasiEkskul(curr->info);
            nodeBaru->info.jumlahPeserta = curr->info.jumlahPeserta;
            insertFirstEkskul(salinan, nodeBaru);
            curr = curr->next;
        }

        bool tukar = true;
        while (tukar) {
            tukar = false;
            adrEkskul p = salinan.first;
            while (p != nullptr && p->next != nullptr) {
                if (p->info.jumlahPeserta < p->next->info.jumlahPeserta) {
                    InfotypeEkskul temp = p->info;
                    p->info = p->next->info;
                    p->next->info = temp;
                    tukar = true;
                }
                p = p->next;
            }
        }

        cout << "Ekskul terpopuler:" << endl;
        adrEkskul tampil = salinan.first;
        int rank = 1;
        while (tampil != nullptr) {
            cout << rank << ". " << tampil->info.kodeEkskul << " - " << tampil->info.namaEkskul
                 << " (" << tampil->info.jumlahPeserta << " peserta)" << endl;
            tampil = tampil->next;
            rank++;
        }

        while (salinan.first != nullptr) {
            adrEkskul hapus = salinan.first;
            salinan.first = salinan.first->next;
            delete hapus;
        }
    }
}

// inti tubes: ekskul di bawah kuota minimal
void tampilEkskulKurangKuota(ListEkskul LE, int kuotaMinimal) {
    // I.S. LE & kuotaMinimal ada; F.S. cetak ekskul yang pesertanya kurang dari kuotaMinimal
    if (LE.first == nullptr) {
        cout << "Belum ada data ekskul." << endl;
    } else {
        cout << "Ekskul di bawah kuota minimal (" << kuotaMinimal << "):" << endl;
        adrEkskul C = LE.first;
        int no = 1;
        while (C != nullptr) {
            if (C->info.jumlahPeserta < kuotaMinimal) {
                cout << no << ". " << C->info.kodeEkskul << " - " << C->info.namaEkskul
                     << " (" << C->info.jumlahPeserta << "/" << kuotaMinimal << ")" << endl;
                no++;
            }
            C = C->next;
        }
        if (no == 1) {
            cout << "- Semua ekskul sudah memenuhi kuota minimal." << endl;
        }
    }
}

// fungsionalitas saran: masuk waiting list pas kuota penuh
bool masukWaitingList(ListWaiting &LW, ListSiswa LS, ListEkskul LE, string nisn, string kodeEkskul) {
    // I.S. LW, LS, LE, nisn & kode ada; F.S. masuk antrian kalau kuota penuh & belum terdaftar
    bool masuk = false;
    adrSiswa S = findSiswa(LS, nisn);
    adrEkskul C = findEkskul(LE, kodeEkskul);

    if (S != nullptr && C != nullptr) {
        bool sudahAmbil = (findRelasi(S, kodeEkskul) != nullptr);
        bool kuotaPenuh = (C->info.jumlahPeserta >= C->info.kuota);

        // cek dulu biar ga dobel antriannya
        bool sudahAntre = false;
        adrWaiting cek = LW.first;
        while (cek != nullptr && !sudahAntre) {
            if (cek->nisn == nisn && cek->kodeEkskul == kodeEkskul) {
                sudahAntre = true;
            } else {
                cek = cek->next;
            }
        }

        if (!sudahAmbil && kuotaPenuh && !sudahAntre) {
            adrWaiting baru = new ElmWaiting;
            baru->nisn = nisn;
            baru->kodeEkskul = kodeEkskul;
            baru->next = nullptr;

            if (LW.first == nullptr) {
                LW.first = baru;
            } else {
                adrWaiting Q = LW.first;
                while (Q->next != nullptr) {
                    Q = Q->next;
                }
                Q->next = baru;
            }
            masuk = true;
        }
    }
    return masuk;
}

// fungsionalitas saran: tampilkan isi waiting list
void tampilWaitingList(ListWaiting LW) {
    // I.S. LW ada; F.S. cetak semua antrean waiting list
    if (LW.first == nullptr) {
        cout << "Waiting list masih kosong." << endl;
    } else {
        cout << "Daftar Waiting List:" << endl;
        adrWaiting Q = LW.first;
        int no = 1;
        while (Q != nullptr) {
            cout << no << ". " << Q->nisn << " -> " << Q->kodeEkskul << endl;
            Q = Q->next;
            no++;
        }
    }
}

// fungsionalitas saran: cetak kartu anggota ekskul
void cetakKartuAnggota(ListSiswa LS, ListEkskul LE, string nisn, string kodeEkskul) {
    // I.S. LS, LE, nisn & kode ada; F.S. cetak kartu anggota kalau terdaftar di ekskul
    adrSiswa S = findSiswa(LS, nisn);
    adrEkskul C = findEkskul(LE, kodeEkskul);

    if (S == nullptr || C == nullptr) {
        cout << "Siswa atau ekskul ga ketemu." << endl;
    } else if (findRelasi(S, kodeEkskul) == nullptr) {
        cout << "Siswa belum terdaftar di " << C->info.namaEkskul << "." << endl;
    } else {
        cout << "Kartu Anggota: " << S->info.nisn << " - " << S->info.nama
             << " (" << S->info.kelas << ") -> " << C->info.kodeEkskul
             << " " << C->info.namaEkskul << " [" << C->info.jamKegiatan << "]" << endl;
    }
}

// fungsionalitas saran: statistik kehadiran per kelas
void tampilStatistikKelas(adrNode root, ListSiswa LS) {
    // I.S. root & LS ada; F.S. cetak status presensi siswa beserta kelasnya
    if (root != nullptr) {
        tampilStatistikKelas(root->left, LS);

        adrSiswa S = findSiswa(LS, root->info.nisn);
        if (S != nullptr) {
            cout << S->info.kelas << " - " << S->info.nisn << " (" << S->info.nama
                 << ") -> " << root->info.kodeEkskul << ": " << root->info.status << endl;
        }

        tampilStatistikKelas(root->right, LS);
    }
}

void tampilMenu() {
    // I.S. sembarang; F.S. menampilkan daftar menu utama sistem keanggotaan ekstrakurikuler
    cout << "\n============================================" << endl;
    cout << "     SISTEM KEANGGOTAAN EKSTRAKURIKULER    " << endl;
    cout << "============================================" << endl;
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
    cout << "12. Tampilkan Antrean Waiting List" << endl;
    cout << "13. Utilitas / Uji BST" << endl;
    cout << "14. Utilitas / Uji MLL" << endl;
    cout << "0. Keluar" << endl;
    cout << "Pilih menu: ";
}
