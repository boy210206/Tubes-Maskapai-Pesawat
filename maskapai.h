#ifndef MASKAPAI_H_INCLUDED
#define MASKAPAI_H_INCLUDED

#include <string>
using namespace std;

struct Pesawat;

struct Maskapai {
    string idMaskapai;
    string namaMaskapai;
    string kodeIATA;
    string negaraAsal;
    Pesawat* firstPesawat; // menunjuk ke pesawat pertama milik maskapai ini
    Maskapai* next;        // menunjuk ke maskapai berikutnya dalam daftar
    Maskapai* prev;        // menunjuk ke maskapai sebelumnya dalam daftar
};

struct ListMaskapai {
    Maskapai* first; // menandai awal daftar maskapai
    Maskapai* last;  // menandai akhir daftar maskapai
};

// I.S. L tersedia dan belum diinisialisasi.
// F.S. L menjadi list kosong dengan first dan last bernilai nullptr.
void createListMaskapai(ListMaskapai &L);

// I.S. ID, nama maskapai, kode IATA, dan negara asal tersedia.
// F.S. Menghasilkan pointer ke node maskapai baru dengan data tersebut.
//      firstPesawat, next, dan prev bernilai nullptr.
Maskapai* createMaskapai(string idMaskapai, string namaMaskapai, string kodeIATA, string negaraAsal);

// I.S. L sudah diinisialisasi. P menunjuk ke node maskapai baru
//      yang belum terhubung ke list.
// F.S. P menjadi elemen pertama. Jika L semula kosong,
//      P juga menjadi elemen terakhir.
void insertFirstMaskapai(ListMaskapai &L, Maskapai* P);

// I.S. L sudah diinisialisasi dan dapat berisi nol atau lebih maskapai.
// F.S. Seluruh profil maskapai ditampilkan, atau pesan jika daftar kosong.
void showAllMaskapai(ListMaskapai L);
// I.S. L sudah diinisialisasi.
// F.S. Nama dan jumlah pesawat setiap maskapai ditampilkan.
//      Jika daftar maskapai kosong, ditampilkan pesan.
void showJumlahPesawat(ListMaskapai L);
// I.S. L sudah diinisialisasi dan tipe pesawat yang dicari tersedia.
// F.S. Menampilkan semua maskapai dengan jumlah unit tipe tersebut
//      paling banyak, atau pesan jika tidak ada unit yang cocok.
void showMaskapaiTerbanyakPerTipe(ListMaskapai L, const string &tipe);
// I.S. M adalah anggota L, armadanya kosong, dan entrinya sudah dilepas dari BST.
// F.S. M dihapus. Pointer first, last, next, dan prev pada list diperbarui.
void hapusNodeMaskapai(ListMaskapai &L, Maskapai* M);

#endif // MASKAPAI_H_INCLUDED
