#include "../mll/mll_ekskul.h"
#include "../bst/bst_presensi.h"
#include "../fitur/fitur_ekskul.h"
using namespace std;

void isiDataAwal(ListSiswa &LS, ListEkskul &LE) {
    InfotypeSiswa s1 = {"1001", "Anita Mardiana", "X IPA 1"};
    InfotypeSiswa s2 = {"1002", "Dillah Emeylia", "XI IPS 2"};
    InfotypeSiswa s3 = {"1003", "Farrell Jeremiah", "X IPA 2"};
    insertLastSiswa(LS, alokasiSiswa(s1));
    insertLastSiswa(LS, alokasiSiswa(s2));
    insertLastSiswa(LS, alokasiSiswa(s3));

    InfotypeEkskul e1 = {"EKS01", "Basket", "Selasa 15:30", 2, 0};
    InfotypeEkskul e2 = {"EKS02", "Futsal", "Rabu 16:00", 15, 0};
    InfotypeEkskul e3 = {"EKS03", "Voli", "Jumat 15:30", 12, 0};
    InfotypeEkskul e4 = {"EKS04", "Badminton", "Kamis 15:30", 10, 0};
    InfotypeEkskul e5 = {"EKS05", "Pramuka", "Selasa 15:30", 20, 0}; // jadwal bentrok dengan Basket
    InfotypeEkskul e6 = {"EKS06", "OSIS", "Senin 16:00", 15, 0};

    insertFirstEkskul(LE, alokasiEkskul(e1));
    insertFirstEkskul(LE, alokasiEkskul(e2));
    insertFirstEkskul(LE, alokasiEkskul(e3));
    insertFirstEkskul(LE, alokasiEkskul(e4));
    insertFirstEkskul(LE, alokasiEkskul(e5));
    insertFirstEkskul(LE, alokasiEkskul(e6));

    daftarEkskulSiswa(LS, LE, "1002", "EKS03");
}