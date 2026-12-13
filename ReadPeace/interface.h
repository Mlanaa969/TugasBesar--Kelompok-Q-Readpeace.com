#ifndef INTERFACE_H
#define INTERFACE_H

#include <iostream>
#include <string>
#include "relawan.h"
#include "kegiatan.h"
#include "penugasan.h"
#include "khusus.h"
#include "bonus.h"
#include "laporanBST.h"
using namespace std;

/*  INPUT HELPER  */
int stringKeAngka(string s);
/* I.S. s terdefinisi
   F.S. mengembalikan nilai angka dari s, atau -1 jika s bukan angka */

string bacaTeks(string label);
/* I.S. label terdefinisi
   F.S. label tertampil dan mengembalikan satu baris teks dari keyboard */

int bacaAngka(string label);
/* I.S. label terdefinisi
   F.S. mengembalikan angka dari keyboard, -1 jika input tidak valid */

void inputRelawan(Relawan &x);
/* I.S. x sembarang
   F.S. x terisi data relawan dari keyboard */

void inputKegiatan(Kegiatan &x);
/* I.S. x sembarang
   F.S. x terisi data kegiatan dari keyboard */

void inputPenugasan(Penugasan &x);
/* I.S. x sembarang
   F.S. x terisi data penugasan dari keyboard */

/*  LAPORAN AKTIVITAS (MLL -> BST)  */
void buatLaporan(ListParent LP, bst &T);
/* I.S. LP dan T terdefinisi
   F.S. jika relawan dan penugasan valid, laporan baru dengan ID unik-acak tersimpan di T */

int pilihPosisi(string aksi);
/* I.S. aksi terdefinisi
   F.S. mengembalikan pilihan posisi (1=First, 2=Last, 3=After) */

/*  MENU  */
void menuParent(ListParent &LP);
/* I.S. LP terdefinisi
   F.S. operasi relawan dijalankan sampai user memilih kembali */

void menuChild(ListParent &LP, ListChild &LC);
/* I.S. LP dan LC terdefinisi
   F.S. operasi kegiatan dijalankan sampai user memilih kembali */

void menuRelasi(ListParent &LP, ListChild &LC);
/* I.S. LP dan LC terdefinisi
   F.S. operasi penugasan dijalankan sampai user memilih kembali */

void menuKhusus(ListParent &LP, ListChild &LC, bst &T);
/* I.S. LP, LC, T terdefinisi
   F.S. fungsional khusus dan bonus dijalankan sampai user memilih kembali */

void menuMLL(ListParent &LP, ListChild &LC, bst &T);
/* I.S. LP, LC, T terdefinisi
   F.S. menu Multi-Linked List dijalankan sampai user memilih kembali */

void menuBST(bst &T, ListParent &LP);
/* I.S. T dan LP terdefinisi
   F.S. menu Binary Search Tree dijalankan sampai user memilih kembali */

void menuUtama(ListParent &LP, ListChild &LC, bst &T);
/* I.S. LP, LC, T terdefinisi
   F.S. menu utama dijalankan sampai user memilih keluar */

#endif