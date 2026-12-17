#include "../../Header/Kegiatan/kegiatan.h"
/* Alfito Maulana_103012530032 */

void createListChild(ListChild &L) {
    L.first = nullptr;
}

adrChild createElmChild(Kegiatan x) {
    adrChild C = new ElmChild; 
    C->info = x;
    C->next = nullptr;
    return C;
}

void insertFirstChild(ListChild &L, adrChild C) {
    C->next = L.first;
    L.first = C;
}

void insertLastChild(ListChild &L, adrChild C) {
    if (L.first == nullptr) {
        L.first = C;
    } else {
        adrChild Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = C;
    }
}

void insertAfterChild(ListChild &L, adrChild Prec, adrChild C) {
    if (Prec != nullptr) {
        C->next = Prec->next;
        Prec->next = C;
    }
}

void deleteLastChild(ListChild &L, adrChild &C) {
    C = nullptr;
    if (L.first != nullptr) {
        if (L.first->next == nullptr) {
            C = L.first;
            L.first = nullptr;
        } else {
            adrChild Q = L.first;
            while (Q->next->next != nullptr) {
                Q = Q->next;
            }
            C = Q->next;
            Q->next = nullptr;
        }
    }
}

void deleteAfterChild(ListChild &L, adrChild Prec, adrChild &C) {
    C = Prec->next;
    if (C != nullptr) {
        Prec->next = C->next;
        C->next = nullptr;
    }
}

adrChild findChild(ListChild L, string idKegiatan) {
    adrChild C = L.first;
    while (C != nullptr && C->info.idKegiatan != idKegiatan) {
        C = C->next;
    }
    return C;
}

void showChild(ListChild LC) {
    adrChild C = LC.first;
    if (C == nullptr) {
        cout << "List kegiatan kosong." << endl;
    }
    while (C != nullptr) {
        cout << "- [" << C->info.idKegiatan << "] " << C->info.namaKegiatan
             << " | Lokasi: " << C->info.lokasi
             << " | Tanggal: " << C->info.tanggal
             << " | Kategori: " << C->info.kategori << endl;
        C = C->next;
    }
}

void deleteFirstChild(ListChild &L, adrChild &C) {
    C = L.first;
    if (C != nullptr) {
        L.first = C->next;
        C->next = nullptr;
    }
}