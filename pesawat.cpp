#include "pesawat.h"
#include "maskapai.h"
#include <iostream>

Pesawat* createPesawat(string idPesawat, string nomorRegistrasi,
                       string tipePesawat, int kapasitasKursi,
                       int tahunPembuatan, string idMaskapai) {
    Pesawat* P = new Pesawat;

    P->idPesawat = idPesawat;
    P->nomorRegistrasi = nomorRegistrasi;
    P->tipePesawat = tipePesawat;
    P->kapasitasKursi = kapasitasKursi;
    P->tahunPembuatan = tahunPembuatan;
    P->idMaskapai = idMaskapai;
    P->status = SIAP_BEROPERASI;
    P->next = nullptr;

    return P;
}

void insertLastPesawat(Maskapai* M, Pesawat* P) {
    if (M->firstPesawat == nullptr) {
        M->firstPesawat = P;
    } else {
        Pesawat* terakhir = M->firstPesawat;

        while (terakhir->next != nullptr) {
            terakhir = terakhir->next;
        }

        terakhir->next = P;
    }
}

void showPesawatOfMaskapai(Maskapai* M) {
    Pesawat* P = M->firstPesawat;

    if (P == nullptr) {
        cout << endl << M->namaMaskapai << " belum memiliki pesawat." << endl;
        return;
    }

    cout << endl << "Armada " << M->namaMaskapai << endl;
    cout << left;

    cout.width(10);
    cout << "ID Pesawat" << " | ";
    cout.width(12);
    cout << "Registrasi" << " | ";
    cout.width(18);
    cout << "Tipe Pesawat" << " | ";
    cout.width(15);
    cout << "Tahun Pembuatan" << " | Status" << endl;

    while (P != nullptr) {
        cout.width(10);
        cout << P->idPesawat << " | ";
        cout.width(12);
        cout << P->nomorRegistrasi << " | ";
        cout.width(18);
        cout << P->tipePesawat << " | ";
        cout.width(15);
        cout << P->tahunPembuatan << " | ";

        if (P->status == SIAP_BEROPERASI) {
            cout << "Siap beroperasi" << endl;
        } else {
            cout << "Dalam perbaikan" << endl;
        }

        P = P->next;
    }
}
int hitungPesawat(Maskapai* M) {
    int jumlah = 0;
    Pesawat* P = M->firstPesawat;

    while (P != nullptr) {
        jumlah++;
        P = P->next;
    }

    return jumlah;
}

void showRataRataUmurPesawat(Maskapai* M, int tahunAcuan) {
    Pesawat* P = M->firstPesawat;
    double totalUmur = 0.0;
    int jumlah = 0;

    while (P != nullptr) {
        totalUmur += tahunAcuan - P->tahunPembuatan;
        jumlah++;
        P = P->next;
    }

    if (jumlah == 0) {
        cout << M->namaMaskapai
             << " belum memiliki pesawat. Rata-rata umur belum tersedia."
             << endl;
    } else {
        double rataRata = totalUmur / jumlah;

        cout << "Rata-rata umur pesawat " << M->namaMaskapai
             << " pada tahun " << tahunAcuan
             << " adalah " << rataRata << " tahun." << endl;
    }
}

int hitungPesawatTipe(Maskapai* M, const string &tipe) {
    int jumlah = 0;
    Pesawat* P = M->firstPesawat;

    while (P != nullptr) {
        if (P->tipePesawat == tipe) {
            jumlah++;
        }
        P = P->next;
    }

    return jumlah;
}

bool hapusPesawatDariMaskapai(Maskapai* M, const string &idPesawat) {
    Pesawat* sekarang = M->firstPesawat;
    Pesawat* sebelumnya = nullptr;

    while (sekarang != nullptr && sekarang->idPesawat != idPesawat) {
        sebelumnya = sekarang;
        sekarang = sekarang->next;
    }

    if (sekarang == nullptr) {
        return false;
    }

    if (sebelumnya == nullptr) {
        M->firstPesawat = sekarang->next;
    } else {
        sebelumnya->next = sekarang->next;
    }

    delete sekarang;
    return true;
}
