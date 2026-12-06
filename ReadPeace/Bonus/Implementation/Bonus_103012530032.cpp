#include "bonus.h"

/* Alfito Maulana_103012530032 */

int hitungTotalJamKegiatan(ListParent LP, adrChild C) {
    int total = 0;
    adrParent P = LP.first;
    while (P != nullptr) {
        adrRelasi R = P->listRelasi.first;
        while (R != nullptr) {
            if (R->valChild == C) {
                total = total + R->info.jamKontribusi;
            }
            R = R->next;
        }
        P = P->next;
    }
    return total;
}

/* I.S. : LP dan LC terdefinisi
   F.S. : kegiatan dengan total jam kontribusi relawan terbanyak ditampilkan */
void showKegiatanJamTerbanyak(ListParent LP, ListChild LC) {
    int maks = -1;
    adrChild C = LC.first;
    while (C != nullptr) {
        if (hitungTotalJamKegiatan(LP, C) > maks) {
            maks = hitungTotalJamKegiatan(LP, C);
        }
        C = C->next;
    }
    if (maks < 0) {
        cout << "Data kegiatan kosong." << endl;
    } else {
        cout << "Kegiatan dengan total jam kontribusi terbanyak (" << maks << " jam):" << endl;
        C = LC.first;
        while (C != nullptr) {
            if (hitungTotalJamKegiatan(LP, C) == maks) {
                cout << "- [" << C->info.idKegiatan << "] " << C->info.namaKegiatan
                     << " | Lokasi: " << C->info.lokasi << endl;
            }
            C = C->next;
        }
    }
}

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
