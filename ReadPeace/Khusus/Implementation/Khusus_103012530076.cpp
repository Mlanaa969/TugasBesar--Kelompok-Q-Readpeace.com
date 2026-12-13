#include "khusus.h"

int hitungTotalJamRelawan(adrParent P) {
    int total = 0;
    adrRelasi R = P->listRelasi.first;
    while (R != nullptr) {
        total = total + R->info.jamKontribusi;
        R = R->next;
    }
    return total;
}

/* Mengembalikan jumlah penugasan (relawan) pada kegiatan C */
int hitungJumlahRelawanKegiatan(ListParent LP, adrChild C) {
    int jumlah = 0;
    adrParent P = LP.first;
    while (P != nullptr) {
        adrRelasi R = P->listRelasi.first;
        while (R != nullptr) {
            if (R->valChild == C) {
                jumlah++;
            }
            R = R->next;
        }
        P = P->next;
    }
    return jumlah;
}