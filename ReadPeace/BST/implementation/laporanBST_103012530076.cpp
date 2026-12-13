#include "../header/laporanBST.h"

/* Mengembalikan node dengan key maksimum (paling kanan), nullptr jika kosong */
address maxNode(address root) {
    address p = root;
    if (p != nullptr) {
        while (p->right != nullptr) {
            p = p->right;
        }
    }
    return p;
}

/* Mengembalikan tinggi pohon dalam jumlah level (pohon kosong = 0, 1 node = 1) */
int heightTree(address root) {
    int tinggi = 0;
    if (root != nullptr) {
        int kiri = heightTree(root->left);
        int kanan = heightTree(root->right);
        if (kiri > kanan) {
            tinggi = kiri + 1;
        } else {
            tinggi = kanan + 1;
        }
    }
    return tinggi;
}

/* Mengembalikan jumlah node pada pohon */
int countNode(address root) {
    int jumlah = 0;
    if (root != nullptr) {
        jumlah = 1 + countNode(root->left) + countNode(root->right);
    }
    return jumlah;
}

/* Menghasilkan ID laporan acak 4 digit (1000-9999) yang belum ada di T.
   Syarat: srand() sudah dipanggil di program utama */
int generateIdLaporan(bst T) {
    int id = 1000 + rand() % 9000;
    while (findNode(T.root, id) != nullptr) {
        id = 1000 + rand() % 9000;
    }
    return id;
}

/* I.S. : T mungkin kosong
   F.S. : x tersisip ke T */
void insertBST(bst &T, infotype x) {
    insertNode(T.root, x);
}