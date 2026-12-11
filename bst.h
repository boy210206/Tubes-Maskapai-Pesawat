#ifndef BST_H_INCLUDED
#define BST_H_INCLUDED

#include "maskapai.h"

struct NodeBST {
    Maskapai* maskapai;
    NodeBST* left;
    NodeBST* right;
};

// I.S. root adalah akar BST atau nullptr. M menunjuk ke maskapai yang valid.
// F.S. M masuk ke BST jika ID maskapainya belum terdaftar.
void insertBST(NodeBST* &root, Maskapai* M);

// I.S. root adalah akar BST atau nullptr. ID pencarian tersedia.
// F.S. Mengembalikan pointer ke maskapai yang ditemukan, atau nullptr.
Maskapai* cariMaskapaiBST(NodeBST* root, const string &idMaskapai);

// I.S. root adalah akar BST atau nullptr.
// F.S. Seluruh node BST dilepas dan root menjadi nullptr.
void hapusBST(NodeBST* &root);
// I.S. root adalah akar BST atau nullptr.
// F.S. Entri dengan idMaskapai dihapus jika ditemukan.
//      Data maskapai yang ditunjuk tetap berada di MLL.
void hapusEntriBST(NodeBST* &root, const string &idMaskapai);

#endif // BST_H_INCLUDED
