#ifndef PROYEK_H
#define PROYEK_H

#include <stdio.h>
#include <string.h>

struct Proyek {
    int idProyek;
    char namaKlien[60];
    char jenisJob[40];
    int tanggalFoto;
    int deadline;
    char namaFolder[80];
    int kuotaFoto;
    int batasRevisi;
    int jumlahRevisi;
    int statusEditing;
    int biayaDasar;
    int biayaTambahan;
    int totalDibayar;
    char linkHasil[100];
    char folderSumber[260];
};

struct Foto {
    int idFoto;
    int idProyek;
    char kodeFoto[20];
    char namaFile[80];
    char format[10];
    int statusFoto;
    int tanggalFile;
    int ukuranKB;
};

struct Revisi {
    int idRevisi;
    int idProyek;
    int revisiKe;
    int tanggalRevisi;
    char kodeFotoRevisi[80];
    char catatan[120];
    int biayaRevisi;
};

struct Transaksi {
    int idTransaksi;
    int idProyek;
    int tanggalBayar;
    int nominal;
    char metode[20];
};

int bacaTeks(char tujuan[], int ukuran);
void bersihkanPemisah(char teks[]);
int teksKeInt(char teks[], int *hasil);
int bacaInt(int *hasil);
int bacaKonfirmasi();
void ubahKeHurufBesar(char teks[]);
void normalisasiPath(char path[]);
int mengandungSubstringTeks(char teks[], char kataKunci[]);
void gabungPath(char dasar[], char bagian[], char hasil[], int ukuranHasil);
void ambilFolderSumberProyek(struct Proyek p, char hasil[], int ukuranHasil);
int ambilField(char baris[], int indeksField, char hasil[], int ukuranHasil);
int parsDaftarKode(char input[], char daftarKode[][20], int maksKode, int *jumlahDuplikat);

int jumlahHariBulan(int tahun, int bulan);
int validasiTanggal(int tanggal);
int tanggalKeHariAbsolut(int tanggal);
int selisihHari(int tanggalAwal, int tanggalAkhir);
void labelDeadline(int sisaHari, char hasil[]);

void formatIdProyek(int id, char hasil[]);
void buatNamaFolder(int id, char namaKlien[], char hasil[]);
void namaStatusEditing(int status, char hasil[]);
void namaStatusFoto(int status, char hasil[]);
int hitungTotalTagihan(struct Proyek p);
int hitungSisaTagihan(struct Proyek p);
int hitungStatusBayar(struct Proyek p);
void namaStatusBayar(int status, char hasil[]);
int hitungProyekAktif(struct Proyek daftarProyek[], int jumlahProyek);

int cariProyekById(struct Proyek daftarProyek[], int jumlahProyek, int idTarget);
int cariIdBerikutnyaProyek(struct Proyek daftarProyek[], int jumlahProyek);
int cariIdBerikutnyaFoto(struct Foto daftarFoto[], int jumlahFoto);
int cariIdBerikutnyaRevisi(struct Revisi daftarRevisi[], int jumlahRevisi);
int cariIdBerikutnyaTransaksi(struct Transaksi daftarTransaksi[], int jumlahTransaksi);
int salinFileBiner(char sumber[], char tujuan[]);

int muatTanggal();
void simpanTanggal(int tanggalHariIni);
int muatProyek(struct Proyek daftarProyek[], int kapasitas);
void simpanProyek(struct Proyek daftarProyek[], int jumlahProyek);
int muatFoto(struct Foto daftarFoto[], int kapasitas);
void simpanFoto(struct Foto daftarFoto[], int jumlahFoto);
int muatRevisi(struct Revisi daftarRevisi[], int kapasitas);
void simpanRevisi(struct Revisi daftarRevisi[], int jumlahRevisi);
int muatTransaksi(struct Transaksi daftarTransaksi[], int kapasitas);
void simpanTransaksi(struct Transaksi daftarTransaksi[], int jumlahTransaksi);
void simpanSemuaData(
    struct Proyek daftarProyek[], int jumlahProyek,
    struct Foto daftarFoto[], int jumlahFoto,
    struct Revisi daftarRevisi[], int jumlahRevisi,
    struct Transaksi daftarTransaksi[], int jumlahTransaksi
);

void tampilDashboard(
    struct Proyek daftarProyek[], int jumlahProyek,
    int tanggalHariIni
);

void menuJadwal(
    struct Proyek daftarProyek[], int *jumlahProyek,
    struct Foto daftarFoto[], int *jumlahFoto,
    struct Revisi daftarRevisi[], int *jumlahRevisi,
    struct Transaksi daftarTransaksi[], int *jumlahTransaksi
);

void menuFoto(
    struct Proyek daftarProyek[], int jumlahProyek,
    struct Foto daftarFoto[], int *jumlahFoto,
    int tanggalHariIni
);

void menuEditing(
    struct Proyek daftarProyek[], int jumlahProyek,
    struct Foto daftarFoto[], int jumlahFoto,
    struct Revisi daftarRevisi[], int *jumlahRevisi,
    struct Transaksi daftarTransaksi[], int jumlahTransaksi,
    int tanggalHariIni
);

void menuKeuangan(
    struct Proyek daftarProyek[], int jumlahProyek,
    struct Foto daftarFoto[], int jumlahFoto,
    struct Revisi daftarRevisi[], int jumlahRevisi,
    struct Transaksi daftarTransaksi[], int *jumlahTransaksi,
    int tanggalHariIni
);

#endif
