#include <iostream>
#include "mll_ekskul.h"
using namespace std;

void createListSiswa(ListSiswa &LS) {
    // I.S. belum terdefinisi; F.S. list siswa jadi nullptr
    LS.first = nullptr;
}

adrSiswa alokasiSiswa(InfotypeSiswa data) {
    // I.S. data ada; F.S. balikin node siswa baru
    // list relasi di-set nullptr dulu karena belum ambil ekskul
    adrSiswa P = new ElmSiswa;
    P->info = data;
    P->firstRelasi = nullptr;
    P->next = nullptr;
    return P;
}

void insertLastSiswa(ListSiswa &LS, adrSiswa P) {
    // I.S. LS & P ada; F.S. P masuk di akhir LS
    if (P != nullptr) {
        if (LS.first == nullptr) {
            LS.first = P;
        } else {
            adrSiswa Q = LS.first;
            while (Q->next != nullptr) {
                Q = Q->next;
            }
            Q->next = P;
        }
    }
}

adrSiswa findSiswa(ListSiswa LS, string nisn) {
    // I.S. LS & nisn ada; F.S. balikin alamat siswa atau nullptr
    // pakai flag ketemu biar loop berhenti pas ketemu tanpa return di tengah
    adrSiswa P = LS.first;
    adrSiswa hasil = nullptr;
    bool ketemu = false;

    while (P != nullptr && !ketemu) {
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
    P = nullptr;
    if (LS.first != nullptr) {
        adrSiswa curr = LS.first;
        adrSiswa prev = nullptr;
        bool ketemu = false;

        while (curr != nullptr && !ketemu) {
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
            while (R != nullptr) {
                adrRelasi hapusR = R;
                if (hapusR->ekskul != nullptr && hapusR->ekskul->info.jumlahPeserta > 0) {
                    hapusR->ekskul->info.jumlahPeserta--;
                }
                R = R->next;
                delete hapusR;
            }
            curr->firstRelasi = nullptr;

            // lepas node siswa dari list utama tanpa di-delete biar bisa dibalikin lewat P
            if (prev == nullptr) {
                LS.first = curr->next;
            } else {
                prev->next = curr->next;
            }
            curr->next = nullptr;
            P = curr;
        }
    }
}

void createListEkskul(ListEkskul &LE) {
    // I.S. belum terdefinisi; F.S. list ekskul jadi nullptr
    LE.first = nullptr;
}

adrEkskul alokasiEkskul(InfotypeEkskul data) {
    // I.S. data ada; F.S. balikin node ekskul baru
    // jumlahPeserta dipaksa 0 di awal biar selalu sinkron sama relasi yang masuk
    adrEkskul C = new ElmEkskul;
    C->info = data;
    C->info.jumlahPeserta = 0;
    C->next = nullptr;
    return C;
}

void insertFirstEkskul(ListEkskul &LE, adrEkskul C) {
    // I.S. LE & C ada; F.S. C masuk di awal LE
    if (C != nullptr) {
        C->next = LE.first;
        LE.first = C;
    }
}

adrEkskul findEkskul(ListEkskul LE, string kodeEkskul) {
    // I.S. LE & kode ada; F.S. balikin alamat ekskul atau nullptr
    adrEkskul C = LE.first;
    adrEkskul hasil = nullptr;
    bool ketemu = false;

    while (C != nullptr && !ketemu) {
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
    C = nullptr;
    if (LE.first != nullptr) {
        // hapus relasi ekskul ini di semua siswa dulu sebelum node ekskul dilepas
        adrSiswa P = LS.first;
        while (P != nullptr) {
            deleteRelasi(P, kodeEkskul);
            P = P->next;
        }

        adrEkskul curr = LE.first;
        adrEkskul prev = nullptr;
        bool ketemu = false;

        while (curr != nullptr && !ketemu) {
            if (curr->info.kodeEkskul == kodeEkskul) {
                ketemu = true;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }

        if (ketemu) {
            if (prev == nullptr) {
                LE.first = curr->next;
            } else {
                prev->next = curr->next;
            }
            curr->next = nullptr;
            C = curr;
        }
    }
}

adrRelasi alokasiRelasi(adrEkskul C) {
    // I.S. C ada; F.S. balikin node relasi baru
    adrRelasi R = new ElmRelasi;
    R->ekskul = C;
    R->next = nullptr;
    return R;
}

void insertLastRelasi(adrSiswa P, adrRelasi R) {
    // I.S. P & R ada; F.S. R masuk di akhir relasi P
    if (P != nullptr && R != nullptr) {
        if (P->firstRelasi == nullptr) {
            P->firstRelasi = R;
        } else {
            adrRelasi Q = P->firstRelasi;
            while (Q->next != nullptr) {
                Q = Q->next;
            }
            Q->next = R;
        }
        // tambah jumlahPeserta tiap ada relasi baru yang masuk
        if (R->ekskul != nullptr) {
            R->ekskul->info.jumlahPeserta++;
        }
    }
}

adrRelasi findRelasi(adrSiswa P, string kodeEkskul) {
    // I.S. P & kode ada; F.S. balikin alamat relasi atau nullptr
    adrRelasi hasil = nullptr;
    if (P != nullptr) {
        adrRelasi R = P->firstRelasi;
        bool ketemu = false;

        while (R != nullptr && !ketemu) {
            if (R->ekskul != nullptr && R->ekskul->info.kodeEkskul == kodeEkskul) {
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
    if (P != nullptr && P->firstRelasi != nullptr) {
        adrRelasi curr = P->firstRelasi;
        adrRelasi prev = nullptr;
        bool ketemu = false;

        while (curr != nullptr && !ketemu) {
            if (curr->ekskul != nullptr && curr->ekskul->info.kodeEkskul == kodeEkskul) {
                ketemu = true;
            } else {
                prev = curr;
                curr = curr->next;
            }
        }

        if (ketemu) {
            if (prev == nullptr) {
                P->firstRelasi = curr->next;
            } else {
                prev->next = curr->next;
            }
            // kurangin jumlahPeserta kalau relasinya berhasil dihapus
            if (curr->ekskul != nullptr && curr->ekskul->info.jumlahPeserta > 0) {
                curr->ekskul->info.jumlahPeserta--;
            }
            delete curr;
        }
    }
}

void showAllSiswa(ListSiswa LS) {
    // I.S. LS ada; F.S. tampil semua siswa
    if (LS.first == nullptr) {
        cout << "Belum ada data siswa." << endl;
    } else {
        adrSiswa P = LS.first;
        int i = 1;
        while (P != nullptr) {
            cout << i << ". " << P->info.nisn << " - " << P->info.nama << " (" << P->info.kelas << ")" << endl;
            P = P->next;
            i++;
        }
    }
}

void showAllEkskul(ListEkskul LE) {
    // I.S. LE ada; F.S. tampil semua ekskul
    if (LE.first == nullptr) {
        cout << "Belum ada data ekskul." << endl;
    } else {
        adrEkskul C = LE.first;
        int i = 1;
        while (C != nullptr) {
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
    if (P == nullptr) {
        cout << "Siswanya ga ketemu." << endl;
    } else {
        cout << "Ekskul yang diambil " << P->info.nama << " (" << P->info.nisn << "):" << endl;
        if (P->firstRelasi == nullptr) {
            cout << "- Belum ambil ekskul." << endl;
        } else {
            adrRelasi R = P->firstRelasi;
            int i = 1;
            while (R != nullptr) {
                if (R->ekskul != nullptr) {
                    cout << i << ". " << R->ekskul->info.kodeEkskul << " - "
                         << R->ekskul->info.namaEkskul << " (" << R->ekskul->info.jamKegiatan << ")" << endl;
                    i++;
                }
                R = R->next;
            }
        }
    }
}

void showSiswaEkskul(ListSiswa LS, adrEkskul C) {
    // I.S. LS & C ada; F.S. tampil semua siswa yang mengambil ekskul C
    if (C == nullptr) {
        cout << "Ekskulnya ga ketemu." << endl;
    } else {
        cout << "Siswa yang mengambil " << C->info.namaEkskul << " (" << C->info.kodeEkskul << "):" << endl;
        adrSiswa P = LS.first;
        int i = 1;
        while (P != nullptr) {
            if (findRelasi(P, C->info.kodeEkskul) != nullptr) {
                cout << i << ". " << P->info.nisn << " - " << P->info.nama << " (" << P->info.kelas << ")" << endl;
                i++;
            }
            P = P->next;
        }
        if (i == 1) {
            cout << "- Belum ada siswa yang mengambil ekskul ini." << endl;
        }
    }
}

int hitungEkskulSiswa(adrSiswa P) {
    // I.S. P ada; F.S. balikin jumlah ekskul (child) yang diambil siswa P
    int total = 0;
    if (P != nullptr) {
        adrRelasi R = P->firstRelasi;
        while (R != nullptr) {
            if (R->ekskul != nullptr) {
                total++;
            }
            R = R->next;
        }
    }
    return total;
}

int hitungSiswaEkskul(ListSiswa LS, string kodeEkskul) {
    // I.S. LS & kodeEkskul ada; F.S. balikin jumlah siswa (parent) yang mengambil ekskul tsb
    int total = 0;
    adrSiswa P = LS.first;
    while (P != nullptr) {
        if (findRelasi(P, kodeEkskul) != nullptr) {
            total++;
        }
        P = P->next;
    }
    return total;
}