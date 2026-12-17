#include "../../Header/Kegiatan/kegiatan.h"
#include "../../Header/Penugasan/penugasan.h"
/* Alfito Maulana_103012530032 */

void createListParent(ListParent &L){
    L.first = nullptr;
    L.last = nullptr;
} 

adrParent createElmParent(Relawan x) {
    adrParent P = new ElmParent;
    P->info = x;
    P->listRelasi.first = nullptr;
    P->prev = nullptr;
    P->next = nullptr;
    return P;
}

void insertFirstParent(ListParent &L, adrParent P) {
    if (L.first == nullptr) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first; 
        L.first->prev = P; 
        L.first = P;
    } 
}

void insertLastParent(ListParent &L, adrParent P) {
    if (L.first == nullptr) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last; 
        L.last->next = P; 
        L.last = P;
    }
}

void insertAfterParent(ListParent &L, adrParent Prec, adrParent P) {
    if (Prec == L.last) {
        insertLastParent(L, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }

}

void deleteFirstParent(ListParent &L, adrParent &P) {
    P = L.first;
    if (P != nullptr) {
        if (L.first == L.last) {
            L.first = nullptr;
            L.last = nullptr;
        } else {
            L.first = L.first->next;
            L.first->prev = nullptr;
            P->next = nullptr;
        }
        hapusSemuaRelasi(P->listRelasi);
    }
}

void deleteLastParent(ListParent &L, adrParent &P) {
    P = L.last;
    if (P != nullptr) {
        if (L.first == L.last) {
            L.first = nullptr;
            L.last = nullptr;
        } else {
            L.last = L.last->prev;
            L.last->next = nullptr;
            P->prev = nullptr;
        }
        hapusSemuaRelasi(P->listRelasi);
    }
}

void deleteAfterParent(ListParent &L, adrParent Prec, adrParent &P) {
    P = Prec->next;
    if (P != nullptr) {
        if (P == L.last) {
            L.last = Prec;
            Prec->next = nullptr;
        } else {                
            Prec->next = P->next;
            P->next->prev = Prec;       
        }
        P->next = nullptr;
        P->prev = nullptr;
        hapusSemuaRelasi(P->listRelasi);
    }
}

adrParent findParent(ListParent L, string idRelawan) {
    adrParent P = L.first;
    while (P != nullptr && P->info.idRelawan != idRelawan) {
        P = P->next;
    }
    return P;
}

void showParent(ListParent L) {
    adrParent P = L.first;
    if (P == nullptr) {
        cout << "List relawan kosong." << endl;
    }
    while (P != nullptr) {
        cout << "- [" << P->info.idRelawan << "] " << P->info.nama
             << " | Alamat: " << P->info.alamat
             << " | Telp: " << P->info.telepon
             << " | Keahlian: " << P->info.keahlian << endl;
        showRelasi(P->listRelasi);
        P = P->next;
    }
}


     
        
    
