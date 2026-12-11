#ifndef PESAWAT_H_INCLUDED
#define PESAWAT_H_INCLUDED

#include <string>
using namespace std;

enum StatusPesawat {
    SIAP_BEROPERASI,
    DALAM_PERBAIKAN
};

struct Pesawat {
    string idPesawat;
    string nomorRegistrasi;
    string tipePesawat;
    int kapasitasKursi;
    int tahunPembuatan;
    string idMaskapai; // ID maskapai yang mengoperasikan pesawat ini
    StatusPesawat status;
    Pesawat* next;     // menunjuk ke pesawat berikutnya milik maskapai yang sama
};

// I.S. Data satu unit pesawat dan ID maskapainya tersedia.
// F.S. Menghasilkan pointer ke node pesawat baru dengan data tersebut.
//      Pointer next bernilai nullptr.
Pesawat* createPesawat(string idPesawat, string nomorRegistrasi, string tipePesawat, int kapasitasKursi, int tahunPembuatan, string idMaskapai);

struct Maskapai;

// I.S. M menunjuk ke maskapai dan P menunjuk ke pesawat baru.
//      ID maskapai pada P sesuai dengan ID milik M.
//      P belum terhubung ke armada dan P->next bernilai nullptr.
// F.S. P menjadi pesawat terakhir dalam armada M.
void insertLastPesawat(Maskapai* M, Pesawat* P);
// I.S. M menunjuk ke maskapai yang armadanya bisa berisi atau kosong.
// F.S. Registrasi, tipe, dan tahun pembuatan setiap pesawat ditampilkan.
//      Jika armada kosong, ditampilkan pesan sesuai nama maskapai.
void showPesawatOfMaskapai(Maskapai* M);
// I.S. M menunjuk ke maskapai yang sudah dibuat.
// F.S. Mengembalikan jumlah pesawat milik M, termasuk 0 jika armada kosong.
int hitungPesawat(Maskapai* M);
// I.S. M menunjuk ke maskapai yang sudah dibuat.
//      Tahun acuan minimal sama dengan tahun pembuatan pesawat termuda.
// F.S. Rata-rata umur pesawat ditampilkan dalam tahun.
//      Jika armada kosong, ditampilkan pesan bahwa rata-rata belum tersedia.
void showRataRataUmurPesawat(Maskapai* M, int tahunAcuan);
// I.S. M menunjuk ke maskapai yang sudah dibuat dan tipe dicari tersedia.
// F.S. Mengembalikan jumlah unit milik M yang tipe pesawatnya cocok.
int hitungPesawatTipe(Maskapai* M, const string &tipe);
// I.S. M menunjuk ke maskapai yang dipilih. idPesawat berisi ID yang dicari.
// F.S. Jika ditemukan, pesawat dilepas dari armada dan fungsi menghasilkan true.
//      Jika tidak ditemukan, fungsi menghasilkan false.
bool hapusPesawatDariMaskapai(Maskapai* M, const string &idPesawat);
#endif // PESAWAT_H_INCLUDED
