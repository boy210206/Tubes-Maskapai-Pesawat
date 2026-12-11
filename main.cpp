#include <iostream>
#include <string>
#include "maskapai.h"
#include "pesawat.h"
#include "bst.h"
#include <sstream>

using namespace std;

// I.S. root adalah akar BST. Pengguna akan memilih maskapai.
// F.S. Mengembalikan pointer ke maskapai yang ditemukan atau nullptr.
Maskapai* pilihMaskapai(NodeBST* root) {
    string idCari;
    cout << "Masukkan ID maskapai: ";

    if (!getline(cin, idCari)) {
        return nullptr;
    }

    Maskapai* hasil = cariMaskapaiBST(root, idCari);

    if (hasil == nullptr) {
        cout << "ID maskapai tidak ditemukan." << endl;
    }

    return hasil;
}

// I.S. M menunjuk ke maskapai yang ditemukan melalui BST.
// F.S. Profil maskapai dan daftar pesawatnya ditampilkan.
void tampilkanProfilDanArmada(Maskapai* M) {
    cout << endl << "Profil Maskapai" << endl;
    cout << "ID maskapai  : " << M->idMaskapai << endl;
    cout << "Nama maskapai: " << M->namaMaskapai << endl;
    cout << "Kode IATA    : " << M->kodeIATA << endl;
    cout << "Negara asal  : " << M->negaraAsal << endl;

    showPesawatOfMaskapai(M);
}

// I.S. Daftar maskapai dan BST sudah diinisialisasi.
// F.S. Jika ID masih tersedia dan profil terisi, maskapai baru masuk
//      ke daftar maskapai dan BST dengan armada awal kosong.
void tambahMaskapai(ListMaskapai &daftarMaskapai, NodeBST* &root) {
    string id;
    string nama;
    string kodeIATA;
    string negaraAsal;

    cout << endl << "Tambah Maskapai" << endl;
    cout << "ID maskapai  : ";
    if (!getline(cin, id)) {
        return;
    }

    if (id.empty()) {
        cout << "ID maskapai harus diisi." << endl;
        return;
    }

    if (cariMaskapaiBST(root, id) != nullptr) {
        cout << "ID " << id << " sudah terdaftar." << endl;
        return;
    }

    cout << "Nama maskapai: ";
    if (!getline(cin, nama)) {
        return;
    }

    cout << "Kode IATA    : ";
    if (!getline(cin, kodeIATA)) {
        return;
    }

    cout << "Negara asal  : ";
    if (!getline(cin, negaraAsal)) {
        return;
    }

    if (nama.empty() || kodeIATA.empty() || negaraAsal.empty()) {
        cout << "Nama maskapai, kode IATA, dan negara asal harus diisi." << endl;
        return;
    }

    Maskapai* baru = createMaskapai(id, nama, kodeIATA, negaraAsal);
    insertFirstMaskapai(daftarMaskapai, baru);
    insertBST(root, baru);

    cout << "Maskapai " << nama << " (" << id
         << ") berhasil ditambahkan." << endl;
}

// I.S. Teks berisi masukan pengguna.
// F.S. Menghasilkan true jika teks berisi satu bilangan bulat positif.
//      Jika valid, nilai menyimpan angka tersebut.
bool bacaAngkaPositif(const string &teks, int &nilai) {
    istringstream input(teks);
    char karakterTambahan;

    if (!(input >> nilai) || nilai <= 0) {
        return false;
    }

    return !(input >> karakterTambahan);
}

// I.S. Operator akan memilih status untuk satu unit pesawat.
// F.S. Jika pilihan valid, status diisi dan fungsi menghasilkan true.
//      Jika pilihan tidak valid atau input berakhir, fungsi menghasilkan false.
bool pilihStatusPesawat(StatusPesawat &status) {
    string pilihan;

    cout << "1. Siap beroperasi" << endl;
    cout << "2. Dalam perbaikan" << endl;
    cout << "Pilih status pesawat: ";

    if (!getline(cin, pilihan)) {
        return false;
    }

    if (pilihan == "1") {
        status = SIAP_BEROPERASI;
    } else if (pilihan == "2") {
        status = DALAM_PERBAIKAN;
    } else {
        cout << "Pilihan status tidak valid." << endl;
        return false;
    }

    return true;
}

// I.S. Daftar maskapai dan BST sudah tersedia.
// F.S. Pesawat dengan ID dan registrasi unik ditambahkan ke akhir
//      armada maskapai yang dipilih jika seluruh masukan valid.
void tambahPesawat(ListMaskapai daftarMaskapai, NodeBST* root, int tahunAcuan) {
    if (daftarMaskapai.first == nullptr) {
        cout << "Tambahkan maskapai terlebih dahulu." << endl;
        return;
    }

    cout << endl << "Tambah Pesawat" << endl;
    showAllMaskapai(daftarMaskapai);

    Maskapai* pemilik = pilihMaskapai(root);
    if (pemilik == nullptr) {
        return;
    }

    string idPesawat, registrasi, tipe, teksKursi, teksTahun;

    cout << "ID pesawat      : ";
    if (!getline(cin, idPesawat)) {
        return;
    }

    cout << "Nomor registrasi: ";
    if (!getline(cin, registrasi)) {
        return;
    }

    if (idPesawat.empty() || registrasi.empty()) {
        cout << "ID pesawat dan nomor registrasi harus diisi." << endl;
        return;
    }

    // Periksa seluruh armada agar satu unit tidak tercatat dua kali.
    Maskapai* M = daftarMaskapai.first;
    bool duplikat = false;

    while (M != nullptr && !duplikat) {
        Pesawat* P = M->firstPesawat;

        while (P != nullptr && !duplikat) {
            duplikat = (P->idPesawat == idPesawat ||
                        P->nomorRegistrasi == registrasi);
            P = P->next;
        }

        M = M->next;
    }

    if (duplikat) {
        cout << "ID pesawat atau nomor registrasi sudah terdaftar." << endl;
        return;
    }

    cout << "Tipe pesawat    : ";
    if (!getline(cin, tipe)) {
        return;
    }

    cout << "Kapasitas kursi : ";
    if (!getline(cin, teksKursi)) {
        return;
    }

    cout << "Tahun pembuatan : ";
    if (!getline(cin, teksTahun)) {
        return;
    }

    int kursi, tahun;

    if (tipe.empty()) {
        cout << "Tipe pesawat harus diisi." << endl;
        return;
    }

    if (!bacaAngkaPositif(teksKursi, kursi)) {
        cout << "Kapasitas kursi harus berupa bilangan bulat positif." << endl;
        return;
    }

    if (teksTahun.size() != 4 || !bacaAngkaPositif(teksTahun, tahun) ||
        tahun < 1000 || tahun > tahunAcuan) {
        cout << "Masukkan tahun pembuatan 4 angka, maksimal "
             << tahunAcuan << "." << endl;
        return;
    }

        StatusPesawat statusAwal;
    if (!pilihStatusPesawat(statusAwal)) {
        return;
    }

    Pesawat* baru = createPesawat(
        idPesawat, registrasi, tipe, kursi, tahun, pemilik->idMaskapai
    );

    baru->status = statusAwal;
    insertLastPesawat(pemilik, baru);

    cout << "Pesawat " << idPesawat << " berhasil ditambahkan ke armada "
         << pemilik->namaMaskapai << "." << endl;
}

// I.S. Daftar maskapai dan BST sudah tersedia.
// F.S. Operator melihat ID dan registrasi armada maskapai yang dipilih.
//      Pesawat dihapus jika ID yang dimasukkan ditemukan di armada tersebut.
void menuHapusPesawat(ListMaskapai daftarMaskapai, NodeBST* root) {
    if (daftarMaskapai.first == nullptr) {
        cout << "Daftar maskapai masih kosong." << endl;
        return;
    }

    cout << endl << "Hapus Pesawat dari Maskapai" << endl;
    showAllMaskapai(daftarMaskapai);

    Maskapai* pemilik = pilihMaskapai(root);
    if (pemilik == nullptr) {
        return;
    }

    if (pemilik->firstPesawat == nullptr) {
        cout << pemilik->namaMaskapai << " belum memiliki pesawat." << endl;
        return;
    }

    cout << endl << "Armada " << pemilik->namaMaskapai << endl;
    cout << left;
    cout.width(12);
    cout << "ID Pesawat" << " | Registrasi" << endl;

    Pesawat* P = pemilik->firstPesawat;
    while (P != nullptr) {
        cout.width(12);
        cout << P->idPesawat << " | " << P->nomorRegistrasi << endl;
        P = P->next;
    }

    string idPesawat;
    cout << "Masukkan ID pesawat yang akan dihapus: ";
    if (!getline(cin, idPesawat)) {
        return;
    }

    if (hapusPesawatDariMaskapai(pemilik, idPesawat)) {
        cout << "Pesawat " << idPesawat << " berhasil dihapus dari armada "
             << pemilik->namaMaskapai << "." << endl;
    } else {
        cout << "ID pesawat tidak ditemukan di armada "
             << pemilik->namaMaskapai << "." << endl;
    }
}

// I.S. Daftar maskapai dan BST berisi data yang saling terhubung.
// F.S. Maskapai yang dipilih dihapus dari BST dan MLL jika armadanya kosong.
//      Jika masih memiliki pesawat, alasan penolakan ditampilkan.
void menuHapusMaskapai(ListMaskapai &daftarMaskapai, NodeBST* &root) {
    if (daftarMaskapai.first == nullptr) {
        cout << "Daftar maskapai masih kosong." << endl;
        return;
    }

    cout << endl << "Hapus Maskapai" << endl;
    showAllMaskapai(daftarMaskapai);

    Maskapai* target = pilihMaskapai(root);
    if (target == nullptr) {
        return;
    }

    if (target->firstPesawat != nullptr) {
        cout << target->namaMaskapai << " masih memiliki "
             << hitungPesawat(target) << " pesawat." << endl;
        cout << "Hapus pesawatnya melalui menu 8 terlebih dahulu." << endl;
        return;
    }

    string id = target->idMaskapai;
    string nama = target->namaMaskapai;

    hapusEntriBST(root, id);
    hapusNodeMaskapai(daftarMaskapai, target);

    cout << "Maskapai " << nama << " (" << id
         << ") berhasil dihapus." << endl;
}

// I.S. Daftar maskapai dan BST sudah tersedia.
// F.S. Status pesawat berubah jika maskapai, ID pesawat,
//      dan pilihan status yang dimasukkan valid.
void menuUbahStatusPesawat(ListMaskapai daftarMaskapai, NodeBST* root) {
    if (daftarMaskapai.first == nullptr) {
        cout << "Daftar maskapai masih kosong." << endl;
        return;
    }

    cout << endl << "Ubah Status Pesawat" << endl;
    showAllMaskapai(daftarMaskapai);

    Maskapai* pemilik = pilihMaskapai(root);
    if (pemilik == nullptr) {
        return;
    }

    showPesawatOfMaskapai(pemilik);
    if (pemilik->firstPesawat == nullptr) {
        return;
    }

    string idPesawat;
    cout << "Masukkan ID pesawat: ";
    if (!getline(cin, idPesawat)) {
        return;
    }

    Pesawat* P = pemilik->firstPesawat;
    while (P != nullptr && P->idPesawat != idPesawat) {
        P = P->next;
    }

    if (P == nullptr) {
        cout << "ID pesawat tidak ditemukan di armada "
             << pemilik->namaMaskapai << "." << endl;
        return;
    }

    StatusPesawat statusBaru;
    if (pilihStatusPesawat(statusBaru)) {
        P->status = statusBaru;
        cout << "Status pesawat " << P->idPesawat << " tersimpan." << endl;
        showPesawatOfMaskapai(pemilik);
    }
}

int main() {
    ListMaskapai daftarMaskapai;
    createListMaskapai(daftarMaskapai);

    // Buat data maskapai.
    Maskapai* garuda = createMaskapai(
        "M01", "Garuda Indonesia", "GA", "Indonesia"
    );

    Maskapai* citilink = createMaskapai(
        "M02", "Citilink", "QG", "Indonesia"
    );

    insertFirstMaskapai(daftarMaskapai, garuda);
    insertFirstMaskapai(daftarMaskapai, citilink);

    // Tambahkan dua pesawat latihan ke armada Garuda Indonesia.
    Pesawat* pesawatGaruda = createPesawat(
        "P01", "PK-TST", "Boeing 737-800", 162, 2018, garuda->idMaskapai
    );

    Pesawat* pesawatGarudaKedua = createPesawat(
        "P02", "PK-TSU", "Airbus A330-300", 287, 2020, garuda->idMaskapai
    );

    insertLastPesawat(garuda, pesawatGaruda);
    insertLastPesawat(garuda, pesawatGarudaKedua);

    Pesawat* pesawatUjiSeri = createPesawat(
    "P03", "PK-UJI", "Boeing 737-800", 162, 2020, citilink->idMaskapai
    );
    insertLastPesawat(citilink, pesawatUjiSeri);

    // Bangun BST dari maskapai yang sudah terdaftar di MLL.
    NodeBST* root = nullptr;
    Maskapai* M = daftarMaskapai.first;

    while (M != nullptr) {
        insertBST(root, M);
        M = M->next;
    }

    const int tahunAcuan = 2026;
    string pilihan;

    do {
        cout << endl << "=== MENU MASKAPAI DAN PESAWAT ===" << endl;
        cout << "1. Tampilkan jumlah pesawat setiap maskapai" << endl;
        cout << "2. Tampilkan armada satu maskapai" << endl;
        cout << "3. Hitung rata-rata umur pesawat pada tahun "<< tahunAcuan << endl;
        cout << "4. Cari maskapai dengan pesawat terbanyak untuk tipe tertentu"<< endl;
        cout << "5. Cari profil dan armada berdasarkan ID maskapai" << endl;
        cout << "6. Tambah maskapai" << endl;
        cout << "7. Tambah pesawat ke maskapai" << endl;
        cout << "8. Hapus pesawat dari maskapai" << endl;
        cout << "9. Hapus maskapai" << endl;
        cout << "10. Ubah status pesawat" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan Anda: ";

        if (getline(cin, pilihan)) {
            if (pilihan == "1") {
                showJumlahPesawat(daftarMaskapai);

            } else if (pilihan == "2" || pilihan == "3" || pilihan == "5") {
                showAllMaskapai(daftarMaskapai);
                Maskapai* hasil = pilihMaskapai(root);

                if (hasil != nullptr) {
                    if (pilihan == "2") {
                        showPesawatOfMaskapai(hasil);
                    } else if (pilihan == "3") {
                        showRataRataUmurPesawat(hasil, tahunAcuan);
                    } else {
                        tampilkanProfilDanArmada(hasil);
                    }
                }

            } else if (pilihan == "4") {
                string tipe;
                cout << "Masukkan tipe pesawat, contoh Boeing 737-800: ";

                if (getline(cin, tipe)) {
                    showMaskapaiTerbanyakPerTipe(daftarMaskapai, tipe);
                }

            } else if (pilihan == "6") {
                tambahMaskapai(daftarMaskapai, root);

            } else if (pilihan == "7") {
                tambahPesawat(daftarMaskapai, root, tahunAcuan);

            } else if (pilihan == "8") {
                menuHapusPesawat(daftarMaskapai, root);

            } else if (pilihan == "9") {
                menuHapusMaskapai(daftarMaskapai, root);

            } else if (pilihan == "10") {
                menuUbahStatusPesawat(daftarMaskapai, root);

            } else if (pilihan == "0") {
                cout << "Program selesai." << endl;

            } else {
                cout << "Pilihan tidak tersedia. Masukkan angka 0 sampai 10." << endl;
            }
        }
    } while (cin && pilihan != "0");

    // Lepaskan BST sebelum menghapus maskapai yang ditunjuknya.
    hapusBST(root);

    // Hapus armada setiap maskapai, kemudian hapus maskapainya.
    while (daftarMaskapai.first != nullptr) {
        Maskapai* maskapai = daftarMaskapai.first;

        while (maskapai->firstPesawat != nullptr) {
            Pesawat* pesawat = maskapai->firstPesawat;
            maskapai->firstPesawat = pesawat->next;
            delete pesawat;
        }

        daftarMaskapai.first = maskapai->next;

        if (daftarMaskapai.first != nullptr) {
            daftarMaskapai.first->prev = nullptr;
        } else {
            daftarMaskapai.last = nullptr;
        }

        delete maskapai;
    }

    return 0;
}
