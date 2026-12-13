#include "../header/laporanBST.h"
/* Alfito Maulana_103012530032 */

/* I.S. : T sembarang
   F.S. : T kosong (root = nullptr) */
void createBST(bst &T) {
    T.root = nullptr;
}

/* Mengembalikan alamat node baru berisi x dengan left = right = nullptr */
address createNode(infotype x) {
    address p = new elemenNode;
    p->info = x;
    p->left = nullptr;
    p->right = nullptr;
    return p;
}

/* I.S. : root mungkin kosong
   F.S. : x tersisip berdasarkan key idLaporan; key yang sudah ada diabaikan */
void insertNode(address &root, infotype x) {
    if (root == nullptr) {
        root = createNode(x);
    } else if (x.idLaporan < root->info.idLaporan) {
        insertNode(root->left, x);
    } else if (x.idLaporan > root->info.idLaporan) {
        insertNode(root->right, x);
    }
}

/* I.S. : root mungkin kosong
   F.S. : node dengan key tersebut dihapus (jika ada) */
void deleteNode(address &root, int key) {
    if (root != nullptr) {
        if (key < root->info.idLaporan) {
            deleteNode(root->left, key);
        } else if (key > root->info.idLaporan) {
            deleteNode(root->right, key);
        } else {
            if (root->left == nullptr && root->right == nullptr) {
                delete root;
                root = nullptr;
            } else if (root->left == nullptr) {
                address temp = root;
                root = root->right;
                delete temp;
            } else if (root->right == nullptr) {
                address temp = root;
                root = root->left;
                delete temp;
            } else {
                address pengganti = minNode(root->right);
                root->info = pengganti->info;
                deleteNode(root->right, pengganti->info.idLaporan);
            }
        }
    }
}

/* Mengembalikan alamat node dengan key, nullptr jika tidak ada */
address findNode(address root, int key) {
    address hasil = nullptr;
    if (root != nullptr) {
        if (key == root->info.idLaporan) {
            hasil = root;
        } else if (key < root->info.idLaporan) {
            hasil = findNode(root->left, key);
        } else {
            hasil = findNode(root->right, key);
        }
    }
    return hasil;
}

/* I.S. : x terdefinisi
   F.S. : data laporan x ditampilkan */
void printLaporan(infotype x) {
    cout << "[ID Laporan: " << x.idLaporan << "] Penugasan: " << x.idPenugasan
         << " | Tgl: " << x.tanggalLaporan
         << " | Jam Aktual: " << x.jamAktual
         << " | Status: " << x.statusLaporan << endl;
    cout << "    Aktivitas: " << x.deskripsiAktivitas
         << " | Hasil: " << x.hasilKegiatan << endl;
}

/* I.S. : root mungkin kosong
   F.S. : seluruh node ditampilkan secara in-order (kiri, akar, kanan) */
void inOrder(address root) {
    if (root != nullptr) {
        inOrder(root->left);
        printLaporan(root->info);
        inOrder(root->right);
    }
}

/* F.S. : seluruh node ditampilkan secara pre-order (akar, kiri, kanan) */
void preOrder(address root) {
    if (root != nullptr) {
        printLaporan(root->info);
        preOrder(root->left);
        preOrder(root->right);
    }
}

/* F.S. : seluruh node ditampilkan secara post-order (kiri, kanan, akar) */
void postOrder(address root) {
    if (root != nullptr) {
        postOrder(root->left);
        postOrder(root->right);
        printLaporan(root->info);
    }
}

/* Mengembalikan node dengan key minimum (paling kiri), nullptr jika kosong */
address minNode(address root) {
    address p = root;
    if (p != nullptr) {
        while (p->left != nullptr) {
            p = p->left;
        }
    }
    return p;
}

