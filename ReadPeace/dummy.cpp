#include "dummy.h"

/* DUMMY MLL */

/* I.S. : LP & LC sudah dibuat (kosong)
   F.S. : LP berisi 5 relawan, LC berisi 5 kegiatan, dan total 10 penugasan */
static void tambahRelawanDummy(ListParent &LP, string id, string nama, string alamat,
                               string telp, string keahlian) {
    Relawan x;
    x.idRelawan = id;
    x.nama = nama;
    x.alamat = alamat;
    x.telepon = telp;
    x.keahlian = keahlian;
    insertLastParent(LP, createElmParent(x));
}

static void tambahKegiatanDummy(ListChild &LC, string id, string nama, string lokasi,
                                string tgl, string kategori) {
    Kegiatan x;
    x.idKegiatan = id;
    x.namaKegiatan = nama;
    x.lokasi = lokasi;
    x.tanggal = tgl;
    x.kategori = kategori;
    insertLastChild(LC, createElmChild(x));
}

static void tambahPenugasanDummy(ListParent &LP, ListChild &LC, string idRelawan,
                                 string idKegiatan, string idPen, string tgl,
                                 string posisi, int jam, string status) {
    adrParent P = findParent(LP, idRelawan);
    adrChild C = findChild(LC, idKegiatan);
    if (P != nullptr && C != nullptr) {
        Penugasan x;
        x.idPenugasan = idPen;
        x.tanggalBergabung = tgl;
        x.posisi = posisi;
        x.jamKontribusi = jam;
        x.statusKeikutsertaan = status;
        insertLastRelasi(P->listRelasi, createElmRelasi(x, C));
    }
}

void isiDummyMLL(ListParent &LP, ListChild &LC) {
    tambahRelawanDummy(LP, "R001", "Andi Saputra", "Bandung", "081111111111", "Medis");
    tambahRelawanDummy(LP, "R002", "Budi Santoso", "Cimahi", "082222222222", "Pendidikan");
    tambahRelawanDummy(LP, "R003", "Citra Lestari", "Bandung", "083333333333", "Logistik");
    tambahRelawanDummy(LP, "R004", "Dinda Putri", "Lembang", "084444444444", "Medis");
    tambahRelawanDummy(LP, "R005", "Eko Pratama", "Cimahi", "085555555555", "IT");

    tambahKegiatanDummy(LC, "K001", "Bakti Sosial Banjir", "Dayeuhkolot", "2026-03-10", "Bencana");
    tambahKegiatanDummy(LC, "K002", "Mengajar Anak Jalanan", "Alun-alun Bandung", "2026-04-02", "Pendidikan");
    tambahKegiatanDummy(LC, "K003", "Donor Darah", "PMI Bandung", "2026-05-15", "Kesehatan");
    tambahKegiatanDummy(LC, "K004", "Bersih Sungai Citarum", "Citarum", "2026-06-21", "Lingkungan");
    tambahKegiatanDummy(LC, "K005", "Pelatihan Literasi Digital", "Balai Desa", "2026-07-08", "Pendidikan");

    tambahPenugasanDummy(LP, LC, "R001", "K001", "PGS001", "2026-03-01", "Tenaga Medis", 12, "Aktif");
    tambahPenugasanDummy(LP, LC, "R001", "K003", "PGS002", "2026-05-01", "Koordinator", 8, "Selesai");
    tambahPenugasanDummy(LP, LC, "R002", "K001", "PGS003", "2026-03-02", "Dapur Umum", 10, "Selesai");
    tambahPenugasanDummy(LP, LC, "R002", "K002", "PGS004", "2026-03-25", "Pengajar", 15, "Aktif");
    tambahPenugasanDummy(LP, LC, "R003", "K002", "PGS005", "2026-03-26", "Logistik", 6, "Aktif");
    tambahPenugasanDummy(LP, LC, "R003", "K004", "PGS006", "2026-06-01", "Koordinator Lapangan", 9, "Selesai");
    tambahPenugasanDummy(LP, LC, "R003", "K005", "PGS007", "2026-06-30", "Panitia", 5, "Aktif");
    tambahPenugasanDummy(LP, LC, "R004", "K003", "PGS008", "2026-05-02", "Tenaga Medis", 7, "Selesai");
    tambahPenugasanDummy(LP, LC, "R005", "K004", "PGS009", "2026-06-02", "Dokumentasi", 4, "Selesai");
    tambahPenugasanDummy(LP, LC, "R005", "K001", "PGS010", "2026-03-03", "Dokumentasi", 11, "Mengundurkan Diri");
}

/*  DUMMY BST  */

/* I.S. : T sudah dibuat
   F.S. : T berisi 10 laporan dummy dengan ID acak unik
          (idPenugasan PGS001 - PGS010 sesuai data dummy MLL) */
static void tambahLaporanDummy(bst &T, string idPen, string tgl, string desk,
                               int jam, string hasil, string status) {
    Laporan x;
    x.idLaporan = generateIdLaporan(T);
    x.idPenugasan = idPen;
    x.tanggalLaporan = tgl;
    x.deskripsiAktivitas = desk;
    x.jamAktual = jam;
    x.hasilKegiatan = hasil;
    x.statusLaporan = status;
    insertBST(T, x);
}

void isiDummyBST(bst &T) {
    tambahLaporanDummy(T, "PGS001", "2026-03-11", "Pemeriksaan kesehatan pengungsi", 12, "120 warga terlayani", "Final");
    tambahLaporanDummy(T, "PGS002", "2026-05-16", "Koordinasi donor darah", 8, "85 kantong terkumpul", "Final");
    tambahLaporanDummy(T, "PGS003", "2026-03-11", "Memasak di dapur umum", 10, "500 porsi dibagikan", "Final");
    tambahLaporanDummy(T, "PGS004", "2026-04-03", "Mengajar membaca dan berhitung", 14, "30 anak mengikuti", "Draft");
    tambahLaporanDummy(T, "PGS005", "2026-04-03", "Distribusi alat tulis", 6, "Alat tulis terbagi merata", "Final");
    tambahLaporanDummy(T, "PGS006", "2026-06-22", "Mengatur pembagian zona bersih sungai", 9, "2 ton sampah terangkut", "Final");
    tambahLaporanDummy(T, "PGS007", "2026-07-09", "Menyiapkan materi literasi digital", 5, "Materi siap dipakai", "Draft");
    tambahLaporanDummy(T, "PGS008", "2026-05-16", "Pendampingan donor", 7, "Seluruh donor aman", "Final");
    tambahLaporanDummy(T, "PGS009", "2026-06-22", "Dokumentasi kegiatan", 4, "300 foto terdokumentasi", "Final");
    tambahLaporanDummy(T, "PGS010", "2026-03-11", "Dokumentasi bakti sosial", 11, "Video dokumentasi selesai", "Ditinjau");
}#include "dummy.h"



