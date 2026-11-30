#ifndef PENUGASAN_H
#define PENUGASAN_H

#include <iostream>
#include <string>
#include "relawan.h"
#include "kegiatan.h"
using namespace std;


struct Penugasan {
    string idPenugasan, tanggalBergabung, posisi;
    int jamKontribusi;
    string statusKeikutsertaan;
};

struct ElmRelasi {
    Penugasan info;
    adrChild valChild;   
    adrRelasi next;
};



void createListRelasi(ListRelasi &L);
/* I.S. L sembarang
   F.S. terbentuk list relasi kosong (first = NULL) */


adrRelasi createElmRelasi(Penugasan x, adrChild C);
/* I.S. info x terdefinisi, C adalah alamat child
   F.S. mengembalikan alamat elemen relasi berisi x dengan valChild = C, next = NULL */




void insertFirstRelasi(ListRelasi &L, adrRelasi R);
/* I.S. L mungkin kosong, R sudah teralokasi
   F.S. R menjadi elemen pertama L */


void insertLastRelasi(ListRelasi &L, adrRelasi R);
/* I.S. L mungkin kosong, R sudah teralokasi
   F.S. R menjadi elemen terakhir L */


void insertAfterRelasi(ListRelasi &L, adrRelasi Prec, adrRelasi R);
/* I.S. Prec adalah elemen L, R sudah teralokasi
   F.S. R menjadi elemen setelah Prec */




void deleteFirstRelasi(ListRelasi &L, adrRelasi &R);
/* I.S. L mungkin kosong
   F.S. elemen pertama dilepas dan disimpan di R; R = NULL jika L kosong */


void deleteLastRelasi(ListRelasi &L, adrRelasi &R);
/* I.S. L mungkin kosong
   F.S. elemen terakhir dilepas dan disimpan di R; R = NULL jika L kosong */


void deleteAfterRelasi(ListRelasi &L, adrRelasi Prec, adrRelasi &R);
/* I.S. Prec adalah elemen L
   F.S. elemen setelah Prec dilepas dan disimpan di R; R = NULL jika tidak ada */


void hapusSemuaRelasi(ListRelasi &L);
/* I.S. L sembarang
   F.S. seluruh elemen L di-dealokasi, L menjadi kosong */


void hapusRelasiKeChild(ListParent &LP, adrChild C);
/* I.S. LP sembarang, C adalah alamat child yang akan dihapus
   F.S. semua relasi pada semua parent yang valChild-nya = C dihapus */

   i
adrRelasi findRelasi(ListRelasi L, string idPenugasan);
/* I.S. L mungkin kosong
   F.S. mengembalikan alamat relasi dengan idPenugasan tersebut, NULL jika tidak ada */


adrRelasi findRelasiGlobal(ListParent LP, string idPenugasan, adrParent &pemilik);
/* I.S. LP mungkin kosong
   F.S. mengembalikan alamat relasi dengan idPenugasan tersebut dan
        pemilik berisi parent pemiliknya; NULL dan pemilik = NULL jika tidak ada */


void showRelasi(ListRelasi LR);
/* I.S. LR mungkin kosong
   F.S. seluruh penugasan beserta kegiatannya tertampil di layar */


void showAllMLL(ListParent LP, ListChild LC);
/* I.S. LP dan LC mungkin kosong
   F.S. seluruh data parent, relasi, dan child tertampil di layar */

#endif