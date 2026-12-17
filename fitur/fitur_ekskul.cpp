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
    // I.S. LS, LE, nisn & kode ada; F.S. siswa terdaftar di 1 ekskul yang dipilih jika kuota cukup
    bool berhasil = false;
    adrSiswa S = findSiswa(LS, nisn);
    adrEkskul C = findEkskul(LE, kodeEkskul);

    if (S != nullptr && C != nullptr) {
        if (findRelasi(S, kodeEkskul) != nullptr) {
            cout << "Siswa sudah terdaftar di " << C->info.namaEkskul << "." << endl;
        } else if (C->info.jumlahPeserta >= C->info.kuota) {
            cout << "Kuota " << C->info.namaEkskul << " penuh." << endl;
        } else if (S->firstRelasi == nullptr) {
            insertLastRelasi(S, alokasiRelasi(C));
            berhasil = true;
        } else {
            adrEkskul lama = S->firstRelasi->ekskul;
            if (cekBentrokJadwal(S, C->info.jamKegiatan)) {
                cout << "Jadwal bentrok (" << C->info.jamKegiatan << ")! ";
            }
            cout << "Ekskul hanya pilih 1.\n";
            cout << "1. Tetap di " << lama->info.namaEkskul << " (" << lama->info.jamKegiatan << ")\n";
            cout << "2. Pindah ke " << C->info.namaEkskul << " (" << C->info.jamKegiatan << ")\n";
            cout << "Pilih (1/2): ";

            int opsi;
            cin >> opsi;
            if (opsi == 2) {
                deleteRelasi(S, lama->info.kodeEkskul);
                insertLastRelasi(S, alokasiRelasi(C));
                cout << "Info: " << S->info.nama << " pindah ke " << C->info.namaEkskul
                     << " (tetap 1 ekskul)." << endl;
                berhasil = true;
            } else {
                cout << "Info: Tetap di " << lama->info.namaEkskul << "." << endl;
            }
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