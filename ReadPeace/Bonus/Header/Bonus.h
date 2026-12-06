#ifndef BONUS_H
#define BONUS_H

#include <iostream>
#include <string>
#include "relawan.h"
#include "kegiatan.h"
#include "penugasan.h"
using namespace std;
/* Alfito Maulana_103012530032 */


// menghitung total jam kontribusi seluruh relawan pada satu kegiatan
int hitungTotalJamKegiatan(ListParent LP, adrChild C);
/* I.S. LP mungkin kosong, C terdefinisi
   F.S. mengembalikan jumlah jamKontribusi seluruh penugasan yang menunjuk C */


void showKegiatanJamTerbanyak(ListParent LP, ListChild LC);
/* I.S. LP dan LC mungkin kosong
   F.S. kegiatan dengan total jam kontribusi relawan terbanyak tertampil di layar;
        pesan "Data kegiatan kosong." jika LC kosong */


void showRelawanByKeahlian(ListParent LP, string keahlian);
/* I.S. LP mungkin kosong
   F.S. seluruh relawan dengan keahlian tersebut tertampil di layar,
        atau pesan jika tidak ada */


void showRiwayatKegiatanRelawan(ListParent LP, string idRelawan);
/* I.S. LP mungkin kosong
   F.S. seluruh penugasan/kegiatan milik relawan tersebut tertampil di layar,
        atau pesan jika relawan tidak ditemukan */

#endif
