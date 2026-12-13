#include "bonus.h"

/* I.S. : LP terdefinisi
   F.S. : relawan dengan bidang keahlian = keahlian ditampilkan */
void showRelawanByKeahlian(ListParent LP, string keahlian) {
    int ditemukan = 0;
    adrParent P = LP.first;
    while (P != nullptr) {
        if (P->info.keahlian == keahlian) {
            cout << "- [" << P->info.idRelawan << "] " << P->info.nama
                 << " | Telp: " << P->info.telepon
                 << " | Alamat: " << P->info.alamat << endl;
            ditemukan++;
        }
        P = P->next;
    }
    if (ditemukan == 0) {
        cout << "Tidak ada relawan dengan keahlian \"" << keahlian << "\"." << endl;
    }
}

/* I.S. : LP terdefinisi
   F.S. : riwayat kegiatan yang pernah diikuti relawan idRelawan ditampilkan */
void showRiwayatKegiatanRelawan(ListParent LP, string idRelawan) {
    adrParent P = findParent(LP, idRelawan);
    if (P == nullptr) {
        cout << "Relawan tidak ditemukan." << endl;
    } else {
        cout << "Riwayat kegiatan " << P->info.nama << ":" << endl;
        showRelasi(P->listRelasi);
    }
}

