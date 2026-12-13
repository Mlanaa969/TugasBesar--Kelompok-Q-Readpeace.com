#include "khusus.h"
/* Alfito Maulana_103012530032 */


/* I.S. : LP terdefinisi
   F.S. : relawan dengan total jam kontribusi terbanyak ditampilkan */
void showRelawanJamTerbanyak(ListParent LP) {
    int maks = -1;
    adrParent P = LP.first;
    while (P != nullptr) {
        if (hitungTotalJamRelawan(P) > maks) {
            maks = hitungTotalJamRelawan(P);
        }
        P = P->next;
    }
    if (maks < 0) {
        cout << "Data relawan kosong." << endl;
    } else {
        cout << "Relawan dengan total jam kontribusi terbanyak (" << maks << " jam):" << endl;
        P = LP.first;
        while (P != nullptr) {
            if (hitungTotalJamRelawan(P) == maks) {
                cout << "- [" << P->info.idRelawan << "] " << P->info.nama
                     << " | Keahlian: " << P->info.keahlian
                     << " | Telp: " << P->info.telepon << endl;
            }
            P = P->next;
        }
    }
}

/* I.S. : LP dan LC terdefinisi
   F.S. : kegiatan dengan jumlah relawan terbanyak ditampilkan */
void showKegiatanRelawanTerbanyak(ListParent LP, ListChild LC) {
    int maks = -1;
    adrChild C = LC.first;
    while (C != nullptr) {
        if (hitungJumlahRelawanKegiatan(LP, C) > maks) {
            maks = hitungJumlahRelawanKegiatan(LP, C);
        }
        C = C->next;
    }
    if (maks < 0) {
        cout << "Data kegiatan kosong." << endl;
    } else {
        cout << "Kegiatan dengan relawan terbanyak (" << maks << " relawan):" << endl;
        C = LC.first;
        while (C != nullptr) {
            if (hitungJumlahRelawanKegiatan(LP, C) == maks) {
                cout << "- [" << C->info.idKegiatan << "] " << C->info.namaKegiatan
                     << " | Lokasi: " << C->info.lokasi
                     << " | Tanggal: " << C->info.tanggal << endl;
            }
            C = C->next;
        }
    }
}