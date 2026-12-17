#include <iostream>
#include "bst_presensi.h"
using namespace std;

void createTree(TreePresensi &T) {
    // I.S. belum terdefinisi; F.S. root tree jadi nullptr
    T.root = nullptr;
}

adrNode alokasiNode(InfotypePresensi data) {
    // I.S. data ada; F.S. balikin node BST baru
    // pointer anak di-set nullptr dulu biar aman pas baru dibuat
    adrNode P = new ElmBST;
    P->info = data;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

void insertNode(adrNode &root, adrNode P) {
    // I.S. root & P ada; F.S. P masuk ke BST sesuai nisn
    if (P != nullptr) {
        if (root == nullptr) {
            root = P;
        } else if (P->info.nisn < root->info.nisn) {
            // nisn lebih kecil masuk ke kiri
            insertNode(root->left, P);
        } else if (P->info.nisn > root->info.nisn) {
            // nisn lebih besar masuk ke kanan
            insertNode(root->right, P);
        } else {
            // kalau nisn sama, node baru di-delete biar tidak dobel
            delete P;
        }
    }
}

adrNode searchNode(adrNode root, string nisn) {
    // I.S. root & nisn ada; F.S. balikin alamat node atau nullptr
    adrNode P = root;
    adrNode hasil = nullptr;
    bool ketemu = false;

    // pakai flag ketemu biar loop berhenti pas ketemu tanpa return di tengah
    while (P != nullptr && !ketemu) {
        if (P->info.nisn == nisn) {
            hasil = P;
            ketemu = true;
        } else if (nisn < P->info.nisn) {
            P = P->left;
        } else {
            P = P->right;
        }
    }
    return hasil;
}

adrNode findMinNode(adrNode root) {
    // I.S. root ada; F.S. balikin node nisn terkecil atau nullptr
    adrNode P = root;
    while (P != nullptr && P->left != nullptr) {
        P = P->left;
    }
    return P;
}

adrNode findMaxNode(adrNode root) {
    // I.S. root ada; F.S. balikin node nisn terbesar atau nullptr
    // nilai terbesar di BST selalu ada di ujung kanan
    adrNode P = root;
    while (P != nullptr && P->right != nullptr) {
        P = P->right;
    }
    return P;
}

void deleteNode(adrNode &root, string nisn, adrNode &P) {
    // I.S. root & nisn ada; F.S. node kehapus dari BST dan masuk ke P
    P = nullptr;
    if (root != nullptr) {
        if (nisn < root->info.nisn) {
            deleteNode(root->left, nisn, P);
        } else if (nisn > root->info.nisn) {
            deleteNode(root->right, nisn, P);
        } else {
            P = root;
            if (root->left == nullptr && root->right == nullptr) {
                // kasus daun (tidak punya anak)
                root = nullptr;
            } else if (root->left == nullptr) {
                // kasus cuma punya anak kanan
                root = root->right;
                P->right = nullptr;
            } else if (root->right == nullptr) {
                // kasus cuma punya anak kiri
                root = root->left;
                P->left = nullptr;
            } else {
                // kasus punya 2 anak: ambil successor paling kecil di kanan lalu hapus node pengganti itu
                adrNode suksesor = findMinNode(root->right);
                InfotypePresensi dataSuksesor = suksesor->info;
                adrNode dihapus = nullptr;
                deleteNode(root->right, dataSuksesor.nisn, dihapus);
                root->info = dataSuksesor;
                P = dihapus;
            }
        }
    }
}

void inOrder(adrNode root) {
    // I.S. root ada; F.S. tampil presensi urut nisn
    // kiri -> root -> kanan, hasilnya otomatis terurut naik sesuai nisn
    if (root != nullptr) {
        inOrder(root->left);
        cout << root->info.nisn << " (" << root->info.kodeEkskul << ", " << root->info.tanggal << ") - " << root->info.status << endl;
        inOrder(root->right);
    }
}

void preOrder(adrNode root) {
    // I.S. root ada; F.S. tampil presensi pre-order
    // root -> kiri -> kanan
    if (root != nullptr) {
        cout << root->info.nisn << " (" << root->info.kodeEkskul << ", " << root->info.tanggal << ") - " << root->info.status << endl;
        preOrder(root->left);
        preOrder(root->right);
    }
}

void postOrder(adrNode root) {
    // I.S. root ada; F.S. tampil presensi post-order
    // kiri -> kanan -> root
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        cout << root->info.nisn << " (" << root->info.kodeEkskul << ", " << root->info.tanggal << ") - " << root->info.status << endl;
    }
}

int countNode(adrNode root) {
    // I.S. root ada; F.S. balikin jumlah node di tree
    int total = 0;
    if (root != nullptr) {
        total = 1 + countNode(root->left) + countNode(root->right);
    }
    return total;
}

int treeHeight(adrNode root) {
    // I.S. root ada; F.S. balikin tinggi tree
    // tinggi dihitung dari node sekarang + cabang paling tinggi di bawahnya
    int tinggi = 0;
    if (root != nullptr) {
        int kiri = treeHeight(root->left);
        int kanan = treeHeight(root->right);
        if (kiri > kanan) {
            tinggi = 1 + kiri;
        } else {
            tinggi = 1 + kanan;
        }
    }
    return tinggi;
}

bool catatPresensiSiswa(TreePresensi &T, ListSiswa LS, InfotypePresensi data) {
    // I.S. T, LS & data ada; F.S. masuk/update BST kalau nisn & ekskul valid
    bool sukses = false;
    // cek dulu nisn-nya ada di list siswa MLL atau tidak
    adrSiswa S = findSiswa(LS, data.nisn);

    if (S != nullptr) {
        // pastiin juga siswa ini memang terdaftar di ekskul tersebut
        adrRelasi R = findRelasi(S, data.kodeEkskul);
        if (R != nullptr) {
            adrNode ada = searchNode(T.root, data.nisn);
            if (ada != nullptr) {
                // kalau nisn sudah ada di BST, update data presensi terbaru
                ada->info = data;
            } else {
                insertNode(T.root, alokasiNode(data));
            }
            sukses = true;
        }
    }
    return sukses;
}

void tampilkanDetailPresensi(adrNode root, ListSiswa LS) {
    // I.S. root & LS ada; F.S. cetak presensi + info siswa & ekskul
    if (root != nullptr) {
        tampilkanDetailPresensi(root->left, LS);

        adrSiswa S = findSiswa(LS, root->info.nisn);
        cout << "NISN " << root->info.nisn;
        if (S != nullptr) {
            cout << " - " << S->info.nama << " (" << S->info.kelas << ")";
        }
        cout << " -> " << root->info.kodeEkskul << " [" << root->info.tanggal << ": " << root->info.status << "]" << endl;

        if (S != nullptr) {
            showEkskulSiswa(S);
        }
        cout << endl;

        tampilkanDetailPresensi(root->right, LS);
    }
}