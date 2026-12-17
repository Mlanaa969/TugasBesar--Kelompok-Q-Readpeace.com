#include "../../Header/Penugasan/penugasan.h"
/* Alfito Maulana_103012530032 */

/* I.S. : L sembarang
   F.S. : list relasi kosong */
void createListRelasi(ListRelasi &L) {
    L.first = nullptr;
}

adrRelasi createElmRelasi(Penugasan x, adrChild C) {
    adrRelasi R = new ElmRelasi;
    R->info = x;
    R->valChild = C;
    R->next = nullptr;
    return R;
}

/* I.S. : L mungkin kosong, R sudah teralokasi
   F.S. : R menjadi elemen pertama L */
void insertFirstRelasi(ListRelasi &L, adrRelasi R) {
    R->next = L.first;
    L.first = R;
}

/* I.S. : L mungkin kosong, R sudah teralokasi
   F.S. : R menjadi elemen terakhir L */
void insertLastRelasi(ListRelasi &L, adrRelasi R) {
    if (L.first == nullptr) {
        L.first = R;
    } else {
        adrRelasi Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = R;
    }
}

/* I.S. : Prec elemen L, R sudah teralokasi
   F.S. : R menjadi elemen setelah Prec */
void insertAfterRelasi(ListRelasi &L, adrRelasi Prec, adrRelasi R) {
    R->next = Prec->next;
    Prec->next = R;
}

/* I.S. : L mungkin kosong
   F.S. : elemen pertama dilepas dan disimpan di R; R = nullptr jika L kosong */
void deleteFirstRelasi(ListRelasi &L, adrRelasi &R) {
    R = L.first;
    if (R != nullptr) {
        L.first = R->next;
        R->next = nullptr;
    }
}

/* I.S. : L mungkin kosong
   F.S. : elemen terakhir dilepas dan disimpan di R; R = nullptr jika L kosong */
void deleteLastRelasi(ListRelasi &L, adrRelasi &R) {
    R = nullptr;
    if (L.first != nullptr) {
        if (L.first->next == nullptr) {
            R = L.first;
            L.first = nullptr;
        } else {
            adrRelasi Q = L.first;
            while (Q->next->next != nullptr) {
                Q = Q->next;
            }
            R = Q->next;
            Q->next = nullptr;
        }
    }
}

/* I.S. : Prec elemen L
   F.S. : elemen setelah Prec dilepas dan disimpan di R; R = nullptr jika tidak ada */
void deleteAfterRelasi(ListRelasi &L, adrRelasi Prec, adrRelasi &R) {
    R = Prec->next;
    if (R != nullptr) {
        Prec->next = R->next;
        R->next = nullptr;
    }
}

/* I.S. : L sembarang
   F.S. : seluruh elemen L di-dealokasi, L kosong */
void hapusSemuaRelasi(ListRelasi &L) {
    adrRelasi R = nullptr;
    while (L.first != nullptr) {
        deleteFirstRelasi(L, R);
        delete R;
    }
}

/* I.S. : LP sembarang, C elemen child
   F.S. : semua relasi pada semua parent yang menunjuk C dihapus */
void hapusRelasiKeChild(ListParent &LP, adrChild C) {
    adrParent P = LP.first;
    while (P != nullptr) {
        adrRelasi R = P->listRelasi.first;
        adrRelasi prev = nullptr;
        adrRelasi nxt = nullptr;
        adrRelasi del = nullptr;
        while (R != nullptr) {
            nxt = R->next;
            if (R->valChild == C) {
                if (prev == nullptr) {
                    deleteFirstRelasi(P->listRelasi, del);
                } else {
                    deleteAfterRelasi(P->listRelasi, prev, del);
                }
                delete del;
            } else {
                prev = R;
            }
            R = nxt;
        }
        P = P->next;
    }
}

/* Mengembalikan alamat relasi dengan idPenugasan pada satu list relasi */
adrRelasi findRelasi(ListRelasi L, string idPenugasan) {
    adrRelasi R = L.first;
    while (R != nullptr && R->info.idPenugasan != idPenugasan) {
        R = R->next;
    }
    return R;
}

/* Mencari relasi dengan idPenugasan di seluruh parent.
   F.S. : pemilik berisi parent pemilik relasi (nullptr jika tidak ketemu) */
adrRelasi findRelasiGlobal(ListParent LP, string idPenugasan, adrParent &pemilik) {
    adrRelasi R = nullptr;
    adrParent P = LP.first;
    pemilik = nullptr;
    while (P != nullptr && R == nullptr) {
        R = findRelasi(P->listRelasi, idPenugasan);
        if (R != nullptr) {
            pemilik = P;
        }
        P = P->next;
    }
    return R;
}

/* I.S. : LR terdefinisi
   F.S. : seluruh penugasan pada LR ditampilkan beserta kegiatannya */
void showRelasi(ListRelasi LR) {
    adrRelasi R = LR.first;
    if (R == nullptr) {
        cout << "      (belum ada penugasan)" << endl;
    }
    while (R != nullptr) {
        cout << "      > [" << R->info.idPenugasan << "] "
             << R->valChild->info.namaKegiatan
             << " (" << R->valChild->info.idKegiatan << ")"
             << " | Posisi: " << R->info.posisi
             << " | Bergabung: " << R->info.tanggalBergabung
             << " | Jam: " << R->info.jamKontribusi
             << " | Status: " << R->info.statusKeikutsertaan << endl;
        R = R->next;
    }
}

/* I.S. : LP dan LC terdefinisi
   F.S. : seluruh data parent, relasi, dan child ditampilkan */
void showAllMLL(ListParent LP, ListChild LC) {
    cout << "=== DATA RELAWAN (PARENT) & PENUGASAN (RELASI) ===" << endl;
    showParent(LP);
    cout << endl << "=== DATA KEGIATAN SOSIAL (CHILD) ===" << endl;
    showChild(LC);
}