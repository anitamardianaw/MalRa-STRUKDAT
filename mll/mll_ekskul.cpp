#include <iostream>
#include "mll_ekskul.h"
using namespace std;

void createListSiswa(ListSiswa &LS) {
    // I.S. belum terdefinisi; F.S. list siswa jadi NULL
    LS.first = NULL;
}

adrSiswa alokasiSiswa(InfotypeSiswa data) {
    // I.S. data ada; F.S. balikin node siswa baru
    // list relasi di-set NULL dulu karena belum ambil ekskul
    adrSiswa P = new ElmSiswa;
    P->info = data;
    P->firstRelasi = NULL;
    P->next = NULL;
    return P;
}

void insertLastSiswa(ListSiswa &LS, adrSiswa P) {
    // I.S. LS & P ada; F.S. P masuk di akhir LS
    if (P != NULL) {
        if (LS.first == NULL) {
            LS.first = P;
        } else {
            adrSiswa Q = LS.first;
            while (Q->next != NULL) {
                Q = Q->next;
            }
            Q->next = P;
        }
    }
}

adrSiswa findSiswa(ListSiswa LS, string nisn) {
    // I.S. LS & nisn ada; F.S. balikin alamat siswa atau NULL
    // pakai flag ketemu biar loop berhenti pas ketemu tanpa return di tengah
    adrSiswa P = LS.first;
    adrSiswa hasil = NULL;
    bool ketemu = false;

    while (P != NULL && !ketemu) {
        if (P->info.nisn == nisn) {
            hasil = P;
            ketemu = true;
        } else {
            P = P->next;
        }
    }
    return hasil;
}

void deleteSiswa(ListSiswa &LS, string nisn, adrSiswa &P) {
    // I.S. LS & nisn ada; F.S. relasi & node siswa kehapus ke P
    P = NULL;
    if (LS.first != NULL) {
        adrSiswa curr = LS.first;
        adrSiswa prev = NULL;
        bool ketemu = false;

        while (curr != NULL && !ketemu) {
            if (curr->info.nisn == nisn) {
                ketemu = true;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }

        if (ketemu) {
            // bersihin dulu semua relasi milik siswa ini dan update jumlahPeserta ekskul
            adrRelasi R = curr->firstRelasi;
            while (R != NULL) {
                adrRelasi hapusR = R;
                if (hapusR->ekskul != NULL && hapusR->ekskul->info.jumlahPeserta > 0) {
                    hapusR->ekskul->info.jumlahPeserta--;
                }
                R = R->next;
                delete hapusR;
            }
            curr->firstRelasi = NULL;

            // lepas node siswa dari list utama tanpa di-delete biar bisa dibalikin lewat P
            if (prev == NULL) {
                LS.first = curr->next;
            } else {
                prev->next = curr->next;
            }
            curr->next = NULL;
            P = curr;
        }
    }
}

void createListEkskul(ListEkskul &LE) {
    // I.S. belum terdefinisi; F.S. list ekskul jadi NULL
    LE.first = NULL;
}

adrEkskul alokasiEkskul(InfotypeEkskul data) {
    // I.S. data ada; F.S. balikin node ekskul baru
    // jumlahPeserta dipaksa 0 di awal biar selalu sinkron sama relasi yang masuk
    adrEkskul C = new ElmEkskul;
    C->info = data;
    C->info.jumlahPeserta = 0;
    C->next = NULL;
    return C;
}

void insertFirstEkskul(ListEkskul &LE, adrEkskul C) {
    // I.S. LE & C ada; F.S. C masuk di awal LE
    if (C != NULL) {
        C->next = LE.first;
        LE.first = C;
    }
}

adrEkskul findEkskul(ListEkskul LE, string kodeEkskul) {
    // I.S. LE & kode ada; F.S. balikin alamat ekskul atau NULL
    adrEkskul C = LE.first;
    adrEkskul hasil = NULL;
    bool ketemu = false;

    while (C != NULL && !ketemu) {
        if (C->info.kodeEkskul == kodeEkskul) {
            hasil = C;
            ketemu = true;
        } else {
            C = C->next;
        }
    }
    return hasil;
}

void deleteEkskul(ListSiswa &LS, ListEkskul &LE, string kodeEkskul, adrEkskul &C) {
    // I.S. LS, LE & kode ada; F.S. relasi & node ekskul kehapus ke C
    C = NULL;
    if (LE.first != NULL) {
        // hapus relasi ekskul ini di semua siswa dulu sebelum node ekskul dilepas
        adrSiswa P = LS.first;
        while (P != NULL) {
            deleteRelasi(P, kodeEkskul);
            P = P->next;
        }

        adrEkskul curr = LE.first;
        adrEkskul prev = NULL;
        bool ketemu = false;

        while (curr != NULL && !ketemu) {
            if (curr->info.kodeEkskul == kodeEkskul) {
                ketemu = true;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }

        if (ketemu) {
            if (prev == NULL) {
                LE.first = curr->next;
            } else {
                prev->next = curr->next;
            }
            curr->next = NULL;
            C = curr;
        }
    }
}

adrRelasi alokasiRelasi(adrEkskul C) {
    // I.S. C ada; F.S. balikin node relasi baru
    adrRelasi R = new ElmRelasi;
    R->ekskul = C;
    R->next = NULL;
    return R;
}

void insertLastRelasi(adrSiswa P, adrRelasi R) {
    // I.S. P & R ada; F.S. R masuk di akhir relasi P
    if (P != NULL && R != NULL) {
        if (P->firstRelasi == NULL) {
            P->firstRelasi = R;
        } else {
            adrRelasi Q = P->firstRelasi;
            while (Q->next != NULL) {
                Q = Q->next;
            }
            Q->next = R;
        }
        // tambah jumlahPeserta tiap ada relasi baru yang masuk
        if (R->ekskul != NULL) {
            R->ekskul->info.jumlahPeserta++;
        }
    }
}

adrRelasi findRelasi(adrSiswa P, string kodeEkskul) {
    // I.S. P & kode ada; F.S. balikin alamat relasi atau NULL
    adrRelasi hasil = NULL;
    if (P != NULL) {
        adrRelasi R = P->firstRelasi;
        bool ketemu = false;

        while (R != NULL && !ketemu) {
            if (R->ekskul != NULL && R->ekskul->info.kodeEkskul == kodeEkskul) {
                hasil = R;
                ketemu = true;
            } else {
                R = R->next;
            }
        }
    }
    return hasil;
}

void deleteRelasi(adrSiswa P, string kodeEkskul) {
    // I.S. P & kode ada; F.S. relasi ekskul tsb kehapus
    if (P != NULL && P->firstRelasi != NULL) {
        adrRelasi curr = P->firstRelasi;
        adrRelasi prev = NULL;
        bool ketemu = false;

        while (curr != NULL && !ketemu) {
            if (curr->ekskul != NULL && curr->ekskul->info.kodeEkskul == kodeEkskul) {
                ketemu = true;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }

        if (ketemu) {
            if (prev == NULL) {
                P->firstRelasi = curr->next;
            } else {
                prev->next = curr->next;
            }
            // kurangin jumlahPeserta kalau relasinya berhasil dihapus
            if (curr->ekskul != NULL && curr->ekskul->info.jumlahPeserta > 0) {
                curr->ekskul->info.jumlahPeserta--;
            }
            delete curr;
        }
    }
}

void showAllSiswa(ListSiswa LS) {
    // I.S. LS ada; F.S. tampil semua siswa
    if (LS.first == NULL) {
        cout << "Belum ada data siswa." << endl;
    } else {
        adrSiswa P = LS.first;
        int i = 1;
        while (P != NULL) {
            cout << i << ". " << P->info.nisn << " - " << P->info.nama << " (" << P->info.kelas << ")" << endl;
            P = P->next;
            i++;
        }
    }
}

void showAllEkskul(ListEkskul LE) {
    // I.S. LE ada; F.S. tampil semua ekskul
    if (LE.first == NULL) {
        cout << "Belum ada data ekskul." << endl;
    } else {
        adrEkskul C = LE.first;
        int i = 1;
        while (C != NULL) {
            cout << i << ". " << C->info.kodeEkskul << " - " << C->info.namaEkskul
                 << " (" << C->info.jamKegiatan << ") - peserta "
                 << C->info.jumlahPeserta << "/" << C->info.kuota << endl;
            C = C->next;
            i++;
        }
    }
}

void showEkskulSiswa(adrSiswa P) {
    // I.S. P ada; F.S. tampil ekskul yang diambil siswa P
    if (P == NULL) {
        cout << "Siswanya ga ketemu." << endl;
    } else {
        cout << "Ekskul yang diambil " << P->info.nama << " (" << P->info.nisn << "):" << endl;
        if (P->firstRelasi == NULL) {
            cout << "- Belum ambil ekskul." << endl;
        } else {
            adrRelasi R = P->firstRelasi;
            int i = 1;
            while (R != NULL) {
                cout << i << ". " << R->ekskul->info.kodeEkskul << " - "
                     << R->ekskul->info.namaEkskul << " (" << R->ekskul->info.jamKegiatan << ")" << endl;
                R = R->next;
                i++;
            }
        }
    }
}