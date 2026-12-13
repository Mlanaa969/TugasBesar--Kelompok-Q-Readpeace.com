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

