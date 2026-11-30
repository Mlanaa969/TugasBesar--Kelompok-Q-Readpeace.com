#ifndef KEGIATAN_H
#define KEGIATAN_H

#include <iostream>
#include <string>
using namespace std;


struct Kegiatan {
    string idKegiatan, namaKegiatan, lokasi, tanggal, kategori;
};

typedef struct ElmChild *adrChild;

struct ElmChild {
    Kegiatan info;
    adrChild next;
};

struct ListChild {
    adrChild first;
};


void createListChild(ListChild &L);
/* I.S. L sembarang
   F.S. terbentuk list child kosong (first = NULL) */


adrChild createElmChild(Kegiatan x);
/* I.S. info x terdefinisi
   F.S. mengembalikan alamat elemen child berisi x dengan next = NULL */

void insertFirstChild(ListChild &L, adrChild C);
/* I.S. L mungkin kosong, C sudah teralokasi
   F.S. C menjadi elemen pertama L */

void insertLastChild(ListChild &L, adrChild C);
/* I.S. L mungkin kosong, C sudah teralokasi
   F.S. C menjadi elemen terakhir L */

// insert setelah elemen tertentu
void insertAfterChild(ListChild &L, adrChild Prec, adrChild C);
/* I.S. L tidak kosong, Prec adalah elemen L, C sudah teralokasi
   F.S. C menjadi elemen setelah Prec */

void deleteFirstChild(ListChild &L, adrChild &C);
/* I.S. L mungkin kosong
   F.S. elemen pertama dilepas dan disimpan di C; C = NULL jika L kosong */

void deleteLastChild(ListChild &L, adrChild &C);
/* I.S. L mungkin kosong
   F.S. elemen terakhir dilepas dan disimpan di C; C = NULL jika L kosong */

void deleteAfterChild(ListChild &L, adrChild Prec, adrChild &C);
/* I.S. Prec adalah elemen L
   F.S. elemen setelah Prec dilepas dan disimpan di C; C = NULL jika tidak ada */

adrChild findChild(ListChild L, string idKegiatan);
/* I.S. L mungkin kosong
   F.S. mengembalikan alamat child dengan idKegiatan tersebut, NULL jika tidak ada */

void showChild(ListChild LC);
/* I.S. LC mungkin kosong
   F.S. seluruh data kegiatan tertampil di layar */

#endif
