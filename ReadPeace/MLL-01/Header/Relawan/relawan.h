#ifndef RELAWAN_H
#define RELAWAN_H

#include <iostream>
#include <string>
using namespace std;



struct Relawan {
    string idRelawan, nama, alamat, telepon, keahlian;
};

typedef struct ElmParent *adrParent;
typedef struct ElmRelasi *adrRelasi;     

struct ListRelasi {
    adrRelasi first;
};

struct ElmParent {
    Relawan info;
    ListRelasi listRelasi;
    adrParent prev;
    adrParent next;
};

struct ListParent {
    adrParent first;
    adrParent last;
};


void createListParent(ListParent &L);
/* I.S. L sembarang
   F.S. terbentuk list parent kosong (first = last = NULL) */

adrParent createElmParent(Relawan x);
/* I.S. info x terdefinisi
   F.S. mengembalikan alamat elemen parent berisi x dengan list relasi kosong,
        prev = next = NULL */


void insertFirstParent(ListParent &L, adrParent P);
/* I.S. L mungkin kosong, P sudah teralokasi
   F.S. P menjadi elemen pertama L */


void insertLastParent(ListParent &L, adrParent P);
/* I.S. L mungkin kosong, P sudah teralokasi
   F.S. P menjadi elemen terakhir L */


void insertAfterParent(ListParent &L, adrParent Prec, adrParent P);
/* I.S. L tidak kosong, Prec adalah elemen L, P sudah teralokasi
   F.S. P menjadi elemen setelah Prec */



void deleteFirstParent(ListParent &L, adrParent &P);
/* I.S. L mungkin kosong
   F.S. elemen pertama dilepas dan disimpan di P (relasinya dihapus);
        P = NULL jika L kosong */


void deleteLastParent(ListParent &L, adrParent &P);
/* I.S. L mungkin kosong
   F.S. elemen terakhir dilepas dan disimpan di P (relasinya dihapus);
        P = NULL jika L kosong */


void deleteAfterParent(ListParent &L, adrParent Prec, adrParent &P);
/* I.S. Prec adalah elemen L
   F.S. elemen setelah Prec dilepas dan disimpan di P (relasinya dihapus);
        P = NULL jika tidak ada */



adrParent findParent(ListParent L, string idRelawan);
/* I.S. L mungkin kosong
   F.S. mengembalikan alamat parent dengan idRelawan tersebut, NULL jika tidak ada */


void showParent(ListParent LP);
/* I.S. LP mungkin kosong
   F.S. seluruh data relawan dan penugasan masing-masing tertampil di layar */

#endif
