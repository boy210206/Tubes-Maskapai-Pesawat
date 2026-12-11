#include "maskapai.h"
#include "pesawat.h"
#include <iostream>

void createListMaskapai(ListMaskapai &L) {
    L.first = nullptr;
    L.last = nullptr;
}
// I.S. L sudah diinisialisasi dan tipe pesawat yang dicari tersedia.
// F.S. Menampilkan semua maskapai dengan jumlah unit tipe tersebut
//      paling banyak, atau pesan jika tidak ada unit yang cocok.
void showMaskapaiTerbanyakPerTipe(ListMaskapai L, const string &tipe);

Maskapai* createMaskapai(string idMaskapai, string namaMaskapai,
                         string kodeIATA, string negaraAsal) {
    Maskapai* P = new Maskapai;

    P->idMaskapai = idMaskapai;
    P->namaMaskapai = namaMaskapai;
    P->kodeIATA = kodeIATA;
    P->negaraAsal = negaraAsal;

    P->firstPesawat = nullptr;
    P->next = nullptr;
    P->prev = nullptr;

    return P;
}

void insertFirstMaskapai(ListMaskapai &L, Maskapai* P) {
    P->prev = nullptr;
    P->next = L.first;

    if (L.first == nullptr) {
        L.last = P;
    } else {
        L.first->prev = P;
    }

    L.first = P;
}

void showAllMaskapai(ListMaskapai L) {
    Maskapai* P = L.first;

    if (P == nullptr) {
        cout << "Daftar maskapai masih kosong." << endl;
    } else {
        cout << endl << "Daftar Maskapai" << endl;
        cout << left;

        cout.width(4);
        cout << "ID" << " | ";
        cout.width(20);
        cout << "Nama Maskapai" << " | ";
        cout.width(9);
        cout << "Kode IATA" << " | Negara Asal" << endl;

        while (P != nullptr) {
            cout.width(4);
            cout << P->idMaskapai << " | ";
            cout.width(20);
            cout << P->namaMaskapai << " | ";
            cout.width(9);
            cout << P->kodeIATA << " | " << P->negaraAsal << endl;

            P = P->next;
        }

        cout << endl;
    }
}

void showJumlahPesawat(ListMaskapai L) {
    Maskapai* M = L.first;

    if (M == nullptr) {
        cout << "Daftar maskapai masih kosong." << endl;
    } else {
        cout << endl << "Jumlah Pesawat per Maskapai" << endl;
        cout << left;

        cout.width(20);
        cout << "Nama Maskapai" << " | Jumlah Pesawat" << endl;

        while (M != nullptr) {
            cout.width(20);
            cout << M->namaMaskapai << " | " << hitungPesawat(M) << endl;

            M = M->next;
        }
    }
}

void showMaskapaiTerbanyakPerTipe(ListMaskapai L, const string &tipe) {
    Maskapai* M = L.first;
    int terbanyak = 0;

    // Penelusuran pertama mencari jumlah tertinggi.
    while (M != nullptr) {
        int jumlah = hitungPesawatTipe(M, tipe);

        if (jumlah > terbanyak) {
            terbanyak = jumlah;
        }

        M = M->next;
    }

    cout << endl << "Pencarian tipe pesawat: " << tipe << endl;

    if (L.first == nullptr) {
        cout << "Daftar maskapai masih kosong." << endl;
    } else if (terbanyak == 0) {
        cout << "Belum ada maskapai yang mengoperasikan tipe ini." << endl;
    } else {
        cout << left;
        cout.width(20);
        cout << "Nama Maskapai" << " | Jumlah Unit" << endl;

        // Penelusuran kedua menampilkan semua maskapai yang mencapai maksimum.
        M = L.first;
        while (M != nullptr) {
            if (hitungPesawatTipe(M, tipe) == terbanyak) {
                cout.width(20);
                cout << M->namaMaskapai << " | " << terbanyak << endl;
            }

            M = M->next;
        }
    }
}

void hapusNodeMaskapai(ListMaskapai &L, Maskapai* M) {
    if (M->prev == nullptr) {
        L.first = M->next;
    } else {
        M->prev->next = M->next;
    }

    if (M->next == nullptr) {
        L.last = M->prev;
    } else {
        M->next->prev = M->prev;
    }

    delete M;
}

