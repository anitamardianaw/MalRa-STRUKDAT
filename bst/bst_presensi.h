#ifndef BST_PRESENSI_H
#define BST_PRESENSI_H

#include <iostream>
#include <string>
#include "../mll/mll_ekskul.h"
using namespace std;

struct InfotypePresensi {
    string nisn;
    string kodeEkskul;
    string tanggal;
    string status;
};

typedef struct ElmBST *adrNode;

struct ElmBST {
    InfotypePresensi info;
    adrNode left;
    adrNode right;
};

struct TreePresensi {
    adrNode root;
};

void createTree(TreePresensi &T); // I.S. belum terdefinisi; F.S. root jadi nullptr
adrNode alokasiNode(InfotypePresensi data); // I.S. data ada; F.S. balikin node baru
void insertNode(adrNode &root, adrNode P); // I.S. root & P ada; F.S. P masuk sesuai nisn
adrNode searchNode(adrNode root, string nisn); // I.S. root & nisn ada; F.S. balikin node atau nullptr
adrNode findMinNode(adrNode root); // I.S. root ada; F.S. balikin node nisn terkecil atau nullptr
adrNode findMaxNode(adrNode root); // I.S. root ada; F.S. balikin node nisn terbesar atau nullptr
void deleteNode(adrNode &root, string nisn, adrNode &P); // I.S. root & nisn ada; F.S. node kehapus & masuk ke P

void inOrder(adrNode root); // I.S. root ada; F.S. tampil presensi urut nisn
void preOrder(adrNode root); // I.S. root ada; F.S. tampil presensi pre-order
void postOrder(adrNode root); // I.S. root ada; F.S. tampil presensi post-order
int countNode(adrNode root); // I.S. root ada; F.S. balikin jumlah node
int treeHeight(adrNode root); // I.S. root ada; F.S. balikin tinggi tree

bool catatPresensiSiswa(TreePresensi &T, ListSiswa LS, InfotypePresensi data); // I.S. T, LS & data ada; F.S. masuk BST kalau nisn & ekskul valid
void tampilkanDetailPresensi(adrNode root, ListSiswa LS); // I.S. root & LS ada; F.S. cetak presensi + info siswa & ekskul

#endif