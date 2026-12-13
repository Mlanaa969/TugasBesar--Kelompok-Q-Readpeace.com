#include "interface.h"
#include "dummy.h"


/* Mengubah string angka menjadi int; mengembalikan -1 jika tidak valid */
int stringKeAngka(string s) {
    int hasil = 0;
    bool valid = (s.length() > 0);
    int i = 0;
    while (i < (int)s.length() && valid) {
        if (s[i] >= '0' && s[i] <= '9') {
            hasil = hasil * 10 + (s[i] - '0');
        } else {
            valid = false;
        }
        i++;
    }
    if (!valid) {
        hasil = -1;
    }
    return hasil;
}

/* Membaca satu baris teks setelah menampilkan label */
string bacaTeks(string label) {
    string s;
    cout << label << ": ";
    getline(cin, s);
    return s;
}

/* Membaca angka; -1 jika input tidak valid */
int bacaAngka(string label) {
    return stringKeAngka(bacaTeks(label));
}

/* I.S. : x sembarang   F.S. : x terisi data relawan dari keyboard */
void inputRelawan(Relawan &x) {
    x.idRelawan = bacaTeks("ID Relawan");
    x.nama = bacaTeks("Nama");
    x.alamat = bacaTeks("Alamat");
    x.telepon = bacaTeks("Nomor Telepon");
    x.keahlian = bacaTeks("Bidang Keahlian");
}

/* I.S. : x sembarang   F.S. : x terisi data kegiatan dari keyboard */
void inputKegiatan(Kegiatan &x) {
    x.idKegiatan = bacaTeks("ID Kegiatan");
    x.namaKegiatan = bacaTeks("Nama Kegiatan");
    x.lokasi = bacaTeks("Lokasi");
    x.tanggal = bacaTeks("Tanggal Kegiatan (YYYY-MM-DD)");
    x.kategori = bacaTeks("Kategori Kegiatan");
}

/* I.S. : x sembarang   F.S. : x terisi data penugasan dari keyboard */
void inputPenugasan(Penugasan &x) {
    x.idPenugasan = bacaTeks("ID Penugasan");
    x.tanggalBergabung = bacaTeks("Tanggal Bergabung (YYYY-MM-DD)");
    x.posisi = bacaTeks("Posisi/Tugas");
    x.jamKontribusi = bacaAngka("Jumlah Jam Kontribusi");
    x.statusKeikutsertaan = bacaTeks("Status Keikutsertaan");
}

/*  LAPORAN AKTIVITAS (MLL -> BST) */

/* I.S. : LP dan T terdefinisi
   F.S. : jika relawan & penugasan valid, laporan baru dengan ID unik-acak tersimpan di T */
void buatLaporan(ListParent LP, bst &T) {
    cout << "--- Daftar Relawan, Penugasan & Status Keikutsertaan ---" << endl;
    showParent(LP);
    string idR = bacaTeks("Masukkan ID Relawan yang melapor");
    adrParent P = findParent(LP, idR);
    if (P == nullptr) {
        cout << "Relawan tidak ditemukan." << endl;
    } else {
        cout << "Penugasan milik " << P->info.nama << ":" << endl;
        showRelasi(P->listRelasi);
        string idPen = bacaTeks("Masukkan ID Penugasan yang dilaporkan");
        adrRelasi R = findRelasi(P->listRelasi, idPen);
        if (R == nullptr) {
            cout << "Penugasan tidak ditemukan pada relawan tersebut." << endl;
        } else {
            Laporan x;
            x.idLaporan = generateIdLaporan(T);
            x.idPenugasan = idPen;
            x.tanggalLaporan = bacaTeks("Tanggal Laporan (YYYY-MM-DD)");
            x.deskripsiAktivitas = bacaTeks("Deskripsi Aktivitas");
            x.jamAktual = bacaAngka("Jumlah Jam Aktual");
            x.hasilKegiatan = bacaTeks("Hasil Kegiatan");
            x.statusLaporan = bacaTeks("Status Laporan");
            insertBST(T, x);
            cout << "Laporan tersimpan dengan ID Laporan: " << x.idLaporan << endl;
        }
    }
}

/*  MENU POSISI  */

/* Menampilkan pilihan posisi dan mengembalikan pilihan (1=First, 2=Last, 3=After) */
int pilihPosisi(string aksi) {
    cout << aksi << " pada posisi: 1. First  2. Last  3. After" << endl;
    return bacaAngka("Pilih posisi");
}

/* MENU PARENT  */

/* I.S. : LP terdefinisi   F.S. : operasi parent dijalankan sesuai pilihan sampai user keluar */
void menuParent(ListParent &LP) {
    int pilih = -1;
    while (pilih != 0) {
        cout << endl << "=== MENU RELAWAN (PARENT) ===" << endl;
        cout << "1. Insert  2. Delete  3. Cari  4. Tampilkan  0. Kembali" << endl;
        pilih = bacaAngka("Pilih");
        if (pilih == 1) {
            Relawan x;
            inputRelawan(x);
            if (findParent(LP, x.idRelawan) != nullptr) {
                cout << "ID Relawan sudah dipakai." << endl;
            } else {
                adrParent P = createElmParent(x);
                int pos = pilihPosisi("Insert");
                if (pos == 1) {
                    insertFirstParent(LP, P);
                    cout << "Berhasil insert first." << endl;
                } else if (pos == 2) {
                    insertLastParent(LP, P);
                    cout << "Berhasil insert last." << endl;
                } else if (pos == 3) {
                    adrParent Q = findParent(LP, bacaTeks("Insert setelah ID Relawan"));
                    if (Q != nullptr) {
                        insertAfterParent(LP, Q, P);
                        cout << "Berhasil insert after." << endl;
                    } else {
                        cout << "ID relawan acuan tidak ditemukan." << endl;
                        delete P;
                    }
                } else {
                    cout << "Posisi tidak valid." << endl;
                    delete P;
                }
            }
        } else if (pilih == 2) {
            adrParent P = nullptr;
            int pos = pilihPosisi("Delete");
            if (pos == 1) {
                deleteFirstParent(LP, P);
            } else if (pos == 2) {
                deleteLastParent(LP, P);
            } else if (pos == 3) {
                adrParent Q = findParent(LP, bacaTeks("Delete setelah ID Relawan"));
                if (Q != nullptr) {
                    deleteAfterParent(LP, Q, P);
                } else {
                    cout << "ID relawan acuan tidak ditemukan." << endl;
                }
            } else {
                cout << "Posisi tidak valid." << endl;
            }
            if (P != nullptr) {
                cout << "Relawan " << P->info.nama << " (beserta penugasannya) dihapus." << endl;
                delete P;
            }
        } else if (pilih == 3) {
            adrParent P = findParent(LP, bacaTeks("ID Relawan"));
            if (P != nullptr) {
                cout << "Ditemukan: [" << P->info.idRelawan << "] " << P->info.nama
                     << " | " << P->info.alamat << " | " << P->info.telepon
                     << " | " << P->info.keahlian << endl;
                showRelasi(P->listRelasi);
            } else {
                cout << "Relawan tidak ditemukan." << endl;
            }
        } else if (pilih == 4) {
            showParent(LP);
        }
    }
}

/*  MENU CHILD  */

/* I.S. : LP dan LC terdefinisi   F.S. : operasi child dijalankan sampai user keluar */
void menuChild(ListParent &LP, ListChild &LC) {
    int pilih = -1;
    while (pilih != 0) {
        cout << endl << "=== MENU KEGIATAN (CHILD) ===" << endl;
        cout << "1. Insert  2. Delete  3. Cari  4. Tampilkan  0. Kembali" << endl;
        pilih = bacaAngka("Pilih");
        if (pilih == 1) {
            Kegiatan x;
            inputKegiatan(x);
            if (findChild(LC, x.idKegiatan) != nullptr) {
                cout << "ID Kegiatan sudah dipakai." << endl;
            } else {
                adrChild C = createElmChild(x);
                int pos = pilihPosisi("Insert");
                if (pos == 1) {
                    insertFirstChild(LC, C);
                    cout << "Berhasil insert first." << endl;
                } else if (pos == 2) {
                    insertLastChild(LC, C);
                    cout << "Berhasil insert last." << endl;
                } else if (pos == 3) {
                    adrChild Q = findChild(LC, bacaTeks("Insert setelah ID Kegiatan"));
                    if (Q != nullptr) {
                        insertAfterChild(LC, Q, C);
                        cout << "Berhasil insert after." << endl;
                    } else {
                        cout << "ID kegiatan acuan tidak ditemukan." << endl;
                        delete C;
                    }
                } else {
                    cout << "Posisi tidak valid." << endl;
                    delete C;
                }
            }
        } else if (pilih == 2) {
            adrChild C = nullptr;
            int pos = pilihPosisi("Delete");
            if (pos == 1) {
                deleteFirstChild(LC, C);
            } else if (pos == 2) {
                deleteLastChild(LC, C);
            } else if (pos == 3) {
                adrChild Q = findChild(LC, bacaTeks("Delete setelah ID Kegiatan"));
                if (Q != nullptr) {
                    deleteAfterChild(LC, Q, C);
                } else {
                    cout << "ID kegiatan acuan tidak ditemukan." << endl;
                }
            } else {
                cout << "Posisi tidak valid." << endl;
            }
            if (C != nullptr) {
                hapusRelasiKeChild(LP, C);
                cout << "Kegiatan " << C->info.namaKegiatan << " (beserta penugasan terkait) dihapus." << endl;
                delete C;
            }
        } else if (pilih == 3) {
            adrChild C = findChild(LC, bacaTeks("ID Kegiatan"));
            if (C != nullptr) {
                cout << "Ditemukan: [" << C->info.idKegiatan << "] " << C->info.namaKegiatan
                     << " | " << C->info.lokasi << " | " << C->info.tanggal
                     << " | " << C->info.kategori << endl;
                cout << "Jumlah relawan: " << hitungJumlahRelawanKegiatan(LP, C) << endl;
            } else {
                cout << "Kegiatan tidak ditemukan." << endl;
            }
        } else if (pilih == 4) {
            showChild(LC);
        }
    }
}

/*  MENU RELASI  */

/* I.S. : LP dan LC terdefinisi   F.S. : operasi relasi (penugasan) dijalankan sampai user keluar */
void menuRelasi(ListParent &LP, ListChild &LC) {
    int pilih = -1;
    while (pilih != 0) {
        cout << endl << "=== MENU PENUGASAN (RELASI) ===" << endl;
        cout << "1. Insert  2. Delete  3. Cari  4. Tampilkan  0. Kembali" << endl;
        pilih = bacaAngka("Pilih");
        if (pilih == 1) {
            adrParent P = findParent(LP, bacaTeks("ID Relawan"));
            adrChild C = findChild(LC, bacaTeks("ID Kegiatan"));
            if (P == nullptr || C == nullptr) {
                cout << "Relawan atau kegiatan tidak ditemukan." << endl;
            } else {
                Penugasan x;
                inputPenugasan(x);
                adrParent pemilik = nullptr;
                if (findRelasiGlobal(LP, x.idPenugasan, pemilik) != nullptr) {
                    cout << "ID Penugasan sudah dipakai." << endl;
                } else {
                    adrRelasi R = createElmRelasi(x, C);
                    int pos = pilihPosisi("Insert");
                    if (pos == 1) {
                        insertFirstRelasi(P->listRelasi, R);
                        cout << "Berhasil insert first." << endl;
                    } else if (pos == 2) {
                        insertLastRelasi(P->listRelasi, R);
                        cout << "Berhasil insert last." << endl;
                    } else if (pos == 3) {
                        adrRelasi Q = findRelasi(P->listRelasi, bacaTeks("Insert setelah ID Penugasan"));
                        if (Q != nullptr) {
                            insertAfterRelasi(P->listRelasi, Q, R);
                            cout << "Berhasil insert after." << endl;
                        } else {
                            cout << "ID penugasan acuan tidak ditemukan." << endl;
                            delete R;
                        }
                    } else {
                        cout << "Posisi tidak valid." << endl;
                        delete R;
                    }
                }
            }
        } else if (pilih == 2) {
            adrParent P = findParent(LP, bacaTeks("ID Relawan"));
            if (P == nullptr) {
                cout << "Relawan tidak ditemukan." << endl;
            } else {
                adrRelasi R = nullptr;
                int pos = pilihPosisi("Delete");
                if (pos == 1) {
                    deleteFirstRelasi(P->listRelasi, R);
                } else if (pos == 2) {
                    deleteLastRelasi(P->listRelasi, R);
                } else if (pos == 3) {
                    adrRelasi Q = findRelasi(P->listRelasi, bacaTeks("Delete setelah ID Penugasan"));
                    if (Q != nullptr) {
                        deleteAfterRelasi(P->listRelasi, Q, R);
                    } else {
                        cout << "ID penugasan acuan tidak ditemukan." << endl;
                    }
                } else {
                    cout << "Posisi tidak valid." << endl;
                }
                if (R != nullptr) {
                    cout << "Penugasan " << R->info.idPenugasan << " dihapus." << endl;
                    delete R;
                }
            }
        } else if (pilih == 3) {
            adrParent pemilik = nullptr;
            adrRelasi R = findRelasiGlobal(LP, bacaTeks("ID Penugasan"), pemilik);
            if (R != nullptr) {
                cout << "Ditemukan: [" << R->info.idPenugasan << "] Relawan: " << pemilik->info.nama
                     << " | Kegiatan: " << R->valChild->info.namaKegiatan
                     << " | Posisi: " << R->info.posisi
                     << " | Jam: " << R->info.jamKontribusi
                     << " | Status: " << R->info.statusKeikutsertaan << endl;
            } else {
                cout << "Penugasan tidak ditemukan." << endl;
            }
        } else if (pilih == 4) {
            showParent(LP);
        }
    }
}

/*  MENU FUNGSIONAL KHUSUS & BONUS  */

/* I.S. : LP, LC, T terdefinisi   F.S. : fitur khusus & bonus dijalankan sampai user keluar */
void menuKhusus(ListParent &LP, ListChild &LC, bst &T) {
    int pilih = -1;
    while (pilih != 0) {
        cout << endl << "=== FUNGSIONAL KHUSUS ===" << endl;
        cout << "1. Buat laporan aktivitas relawan (simpan ke BST)" << endl;
        cout << "2. Relawan dengan total jam kontribusi terbanyak" << endl;
        cout << "3. Kegiatan dengan jumlah relawan terbanyak" << endl;
        cout << "--- Bonus ---" << endl;
        cout << "4. Kegiatan dengan total jam kontribusi terbanyak" << endl;
        cout << "5. Tampilkan relawan berdasarkan bidang keahlian" << endl;
        cout << "6. Riwayat kegiatan seorang relawan" << endl;
        cout << "0. Kembali" << endl;
        pilih = bacaAngka("Pilih");
        if (pilih == 1) {
            buatLaporan(LP, T);
        } else if (pilih == 2) {
            showRelawanJamTerbanyak(LP);
        } else if (pilih == 3) {
            showKegiatanRelawanTerbanyak(LP, LC);
        } else if (pilih == 4) {
            showKegiatanJamTerbanyak(LP, LC);
        } else if (pilih == 5) {
            showRelawanByKeahlian(LP, bacaTeks("Bidang keahlian (persis, mis. Medis)"));
        } else if (pilih == 6) {
            showRiwayatKegiatanRelawan(LP, bacaTeks("ID Relawan"));
        }
    }
}

/*  MENU MLL  */

/* I.S. : LP, LC, T terdefinisi   F.S. : menu MLL dijalankan sampai user keluar */
void menuMLL(ListParent &LP, ListChild &LC, bst &T) {
    int pilih = -1;
    while (pilih != 0) {
        cout << endl << "=== MULTI-LINKED LIST (MLL-01) ===" << endl;
        cout << "1. Kelola Relawan (Parent)" << endl;
        cout << "2. Kelola Kegiatan (Child)" << endl;
        cout << "3. Kelola Penugasan (Relasi)" << endl;
        cout << "4. Tampilkan seluruh data" << endl;
        cout << "5. Isi data dummy (5 parent, 5 child, 10 relasi)" << endl;
        cout << "6. Fungsional khusus & bonus" << endl;
        cout << "0. Kembali" << endl;
        pilih = bacaAngka("Pilih");
        if (pilih == 1) {
            menuParent(LP);
        } else if (pilih == 2) {
            menuChild(LP, LC);
        } else if (pilih == 3) {
            menuRelasi(LP, LC);
        } else if (pilih == 4) {
            showAllMLL(LP, LC);
        } else if (pilih == 5) {
            if (LP.first == nullptr && LC.first == nullptr) {
                isiDummyMLL(LP, LC);
                cout << "Data dummy MLL berhasil dibuat." << endl;
            } else {
                cout << "Data dummy hanya dapat diisi saat list masih kosong." << endl;
            }
        } else if (pilih == 6) {
            menuKhusus(LP, LC, T);
        }
    }
}

/*  MENU BST  */

/* I.S. : T dan LP terdefinisi   F.S. : menu BST (laporan aktivitas) dijalankan sampai user keluar */
void menuBST(bst &T, ListParent &LP) {
    int pilih = -1;
    while (pilih != 0) {
        cout << endl << "=== BINARY SEARCH TREE (LAPORAN AKTIVITAS) ===" << endl;
        cout << "1. Insert laporan baru (ID unik & acak)" << endl;
        cout << "2. Delete laporan berdasarkan ID" << endl;
        cout << "3. Cari laporan berdasarkan ID" << endl;
        cout << "4. Traversal (in-order, pre-order, post-order)" << endl;
        cout << "5. Min, Max, Tinggi pohon, Jumlah node" << endl;
        cout << "6. Isi data dummy (10 node)" << endl;
        cout << "0. Kembali" << endl;
        pilih = bacaAngka("Pilih");
        if (pilih == 1) {
            buatLaporan(LP, T);
        } else if (pilih == 2) {
            int key = bacaAngka("ID Laporan yang dihapus");
            if (findNode(T.root, key) != nullptr) {
                deleteNode(T.root, key);
                cout << "Laporan " << key << " dihapus." << endl;
            } else {
                cout << "Laporan tidak ditemukan." << endl;
            }
        } else if (pilih == 3) {
            address p = findNode(T.root, bacaAngka("ID Laporan"));
            if (p != nullptr) {
                printLaporan(p->info);
            } else {
                cout << "Laporan tidak ditemukan." << endl;
            }
        } else if (pilih == 4) {
            if (T.root == nullptr) {
                cout << "Tree kosong." << endl;
            } else {
                cout << "--- In-order ---" << endl;
                inOrder(T.root);
                cout << "--- Pre-order ---" << endl;
                preOrder(T.root);
                cout << "--- Post-order ---" << endl;
                postOrder(T.root);
            }
        } else if (pilih == 5) {
            if (T.root == nullptr) {
                cout << "Tree kosong." << endl;
            } else {
                cout << "Minimum (ID terkecil): "; printLaporan(minNode(T.root)->info);
                cout << "Maksimum (ID terbesar): "; printLaporan(maxNode(T.root)->info);
                cout << "Tinggi pohon : " << heightTree(T.root) << " level" << endl;
                cout << "Jumlah node  : " << countNode(T.root) << endl;
            }
        } else if (pilih == 6) {
            if (T.root == nullptr) {
                isiDummyBST(T);
                cout << "Data dummy BST (10 node) berhasil dibuat." << endl;
            } else {
                cout << "Data dummy hanya dapat diisi saat tree masih kosong." << endl;
            }
        }
    }
}

/*  MENU UTAMA  */

/* I.S. : LP, LC, T terdefinisi (kosong atau berisi)
   F.S. : menu utama dijalankan sampai user memilih keluar */
void menuUtama(ListParent &LP, ListChild &LC, bst &T) {
    int pilih = -1;
    while (pilih != 0) {
        cout << endl << "==============================================" << endl;
        cout << " RedPeace.com - Manajemen Kegiatan Relawan" << endl;
        cout << "==============================================" << endl;
        cout << "1. Multi-Linked List (Relawan - Penugasan - Kegiatan)" << endl;
        cout << "2. Binary Search Tree (Laporan Aktivitas)" << endl;
        cout << "0. Keluar" << endl;
        pilih = bacaAngka("Pilih");
        if (pilih == 1) {
            menuMLL(LP, LC, T);
        } else if (pilih == 2) {
            menuBST(T, LP);
        }
    }
    cout << "Terima kasih." << endl;
}