#ifndef DUMMY_H
#define DUMMY_H

#include "relawan.h"
#include "kegiatan.h"
#include "penugasan.h"
#include "laporanBST.h"

// pembuatan data dummy MLL
void isiDummyMLL(ListParent &LP, ListChild &LC);
/* I.S. LP dan LC sudah dibuat dan kosong
   F.S. LP berisi 5 relawan, LC berisi 5 kegiatan, dan terbentuk 10 penugasan */

// pembuatan data dummy BST
void isiDummyBST(bst &T);
/* I.S. T terdefinisi dan kosong
   F.S. T berisi 10 node laporan dummy dengan key acak unik
        (idPenugasan PGS001 - PGS010 sesuai data dummy MLL) */

#endif
