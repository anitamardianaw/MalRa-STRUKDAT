#ifndef FITUR_EKSKUL_H
#define FITUR_EKSKUL_H

#include <iostream>
#include <string>
#include "../mll/mll_ekskul.h"
#include "../bst/bst_presensi.h"
using namespace std;

// fungsionalitas saran: antrian saat kuota ekskul penuh
typedef struct ElmWaiting *adrWaiting;

struct ElmWaiting {
    string nisn;
    string kodeEkskul;
    adrWaiting next;
};

struct ListWaiting {
    adrWaiting first;
};

// menu dan data awal
void tampilMenu(); // I.S. sembarang; F.S. menampilkan daftar menu utama sistem keanggotaan ekstrakurikuler
void isiDataAwal(ListSiswa &LS, ListEkskul &LE); // I.S. LS dan LE terinisialisasi; F.S. terisi data awal siswa, ekskul, dan relasi awal

// inti tubes
bool cekBentrokJadwal(adrSiswa S, string jamTarget); // I.S. S & jamTarget ada; F.S. balikin true kalau jadwal target bentrok dengan ekskul yg sudah diambil S
bool daftarEkskulSiswa(ListSiswa LS, ListEkskul LE, string nisn, string kodeEkskul); // I.S. LS, LE, nisn & kode ada; F.S. relasi masuk kalau kuota cukup & jadwal tidak bentrok
void tampilEkskulTerpopuler(ListEkskul LE); // I.S. LE ada; F.S. cetak ekskul urut peserta terbanyak tanpa ubah LE asli
void tampilEkskulKurangKuota(ListEkskul LE, int kuotaMinimal); // I.S. LE & kuotaMinimal ada; F.S. cetak ekskul yang pesertanya kurang dari kuotaMinimal

// fungsionalitas saran
bool masukWaitingList(ListWaiting &LW, ListSiswa LS, ListEkskul LE, string nisn, string kodeEkskul); // I.S. LW, LS, LE, nisn & kode ada; F.S. masuk antrian kalau kuota penuh & belum terdaftar
void tampilWaitingList(ListWaiting LW); // I.S. LW ada; F.S. cetak semua antrean waiting list
void cetakKartuAnggota(ListSiswa LS, ListEkskul LE, string nisn, string kodeEkskul); // I.S. LS, LE, nisn & kode ada; F.S. cetak kartu anggota kalau terdaftar di ekskul
void tampilStatistikKelas(adrNode root, ListSiswa LS); // I.S. root & LS ada; F.S. cetak status presensi siswa beserta kelasnya

#endif
