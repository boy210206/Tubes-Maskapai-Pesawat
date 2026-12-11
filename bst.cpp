#include "bst.h"

void insertBST(NodeBST* &root, Maskapai* M) {
    if (root == nullptr) {
        root = new NodeBST;
        root->maskapai = M;
        root->left = nullptr;
        root->right = nullptr;
    } else if (M->idMaskapai < root->maskapai->idMaskapai) {
        insertBST(root->left, M);
    } else if (M->idMaskapai > root->maskapai->idMaskapai) {
        insertBST(root->right, M);
    }
}

Maskapai* cariMaskapaiBST(NodeBST* root, const string &idMaskapai) {
    NodeBST* sekarang = root;

    while (sekarang != nullptr &&
           sekarang->maskapai->idMaskapai != idMaskapai) {
        if (idMaskapai < sekarang->maskapai->idMaskapai) {
            sekarang = sekarang->left;
        } else {
            sekarang = sekarang->right;
        }
    }

    if (sekarang == nullptr) {
        return nullptr;
    }

    return sekarang->maskapai;
}

void hapusBST(NodeBST* &root) {
    if (root != nullptr) {
        hapusBST(root->left);
        hapusBST(root->right);
        delete root;
        root = nullptr;
    }
}

void hapusEntriBST(NodeBST* &root, const string &idMaskapai) {
    if (root == nullptr) {
        return;
    }

    if (idMaskapai < root->maskapai->idMaskapai) {
        hapusEntriBST(root->left, idMaskapai);
    } else if (idMaskapai > root->maskapai->idMaskapai) {
        hapusEntriBST(root->right, idMaskapai);
    } else if (root->left != nullptr && root->right != nullptr) {
        // Ambil maskapai dengan ID terkecil di cabang kanan.
        NodeBST* pengganti = root->right;

        while (pengganti->left != nullptr) {
            pengganti = pengganti->left;
        }

        root->maskapai = pengganti->maskapai;
        hapusEntriBST(root->right, pengganti->maskapai->idMaskapai);
    } else {
        // Node memiliki satu anak atau merupakan daun.
        NodeBST* lama = root;

        if (root->left != nullptr) {
            root = root->left;
        } else {
            root = root->right;
        }

        delete lama;
    }
}
