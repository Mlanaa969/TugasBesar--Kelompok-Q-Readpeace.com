#ifndef KHUSUS_H
#define KHUSUS_H

#include <iostream>
#include <string>
#include "relawan.h"
#include "kegiatan.h"
#include "penugasan.h"
using namespace std;


int hitungTotalJamRelawan(adrParent P);
/* I.S. P terdefinisi
   F.S. mengembalikan jumlah jamKontribusi seluruh penugasan milik P */


int hitungJumlahRelawanKegiatan(ListParent LP, adrChild C);
/* I.S. LP mungkin kosong, C terdefinisi
   F.S. mengembalikan banyaknya penugasan yang menunjuk C */


void showRelawanJamTerbanyak(ListParent LP);
/* I.S. LP mungkin kosong
   F.S. relawan dengan total jam kontribusi terbanyak tertampil di layar;
        pesan "Data relawan kosong." jika LP kosong */


void showKegiatanRelawanTerbanyak(ListParent LP, ListChild LC);
/* I.S. LP dan LC mungkin kosong
   F.S. kegiatan dengan jumlah relawan terbanyak tertampil di layar;
        pesan "Data kegiatan kosong." jika LC kosong */

#endif
