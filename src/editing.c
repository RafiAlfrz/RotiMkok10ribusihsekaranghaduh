#include "proyek.h"

void tampilAntreanEditing(struct Proyek daftarProyek[], int jumlahProyek, int tanggalHariIni) {
    struct Proyek antrean[100];
    int jumlahAntrean = 0;

    for (int i = 0; i < jumlahProyek; i++) {
        if (daftarProyek[i].statusEditing != 4 && jumlahAntrean < 100) {
            antrean[jumlahAntrean] = daftarProyek[i];
            jumlahAntrean++;
        }
    }

    if (jumlahAntrean == 0) {
        printf("INFO: Tidak ada antrean editing. Semua proyek sudah selesai.\n");
        return;
    }

    for (int i = 0; i < jumlahAntrean - 1; i++) {
        int indeksMin = i;
        for (int j = i + 1; j < jumlahAntrean; j++) {
            if (antrean[j].deadline < antrean[indeksMin].deadline ||
                (antrean[j].deadline == antrean[indeksMin].deadline &&
                 antrean[j].idProyek < antrean[indeksMin].idProyek)) {
                indeksMin = j;
            }
        }
        if (indeksMin != i) {
            struct Proyek temp = antrean[i];
            antrean[i] = antrean[indeksMin];
            antrean[indeksMin] = temp;
        }
    }

    printf("\n[ANTREAN EDITING & PRIORITAS DEADLINE]\n");
    printf("ID | Nama Klien | Jenis Job | Deadline | Sisa Hari | Indikator | Tahap Editing | Revisi | Status Bayar\n");
    printf("--------------------------------------------------------------------------------\n");
    for (int i = 0; i < jumlahAntrean; i++) {
        char kodeId[20];
        char indikator[20];
        char teksTahap[30];
        char teksBayar[30];
        int sisaHari = selisihHari(tanggalHariIni, antrean[i].deadline);
        int statusBayar = hitungStatusBayar(antrean[i]);

        formatIdProyek(antrean[i].idProyek, kodeId);
        labelDeadline(sisaHari, indikator);
        namaStatusEditing(antrean[i].statusEditing, teksTahap);
        namaStatusBayar(statusBayar, teksBayar);

        printf(
            "%s | %s | %s | %d | %d | %s | %s | %d/%d | %s\n",
            kodeId,
            antrean[i].namaKlien,
            antrean[i].jenisJob,
            antrean[i].deadline,
            sisaHari,
            indikator,
            teksTahap,
            antrean[i].jumlahRevisi,
            antrean[i].batasRevisi,
            teksBayar
        );
    }
}

void updateProgresEditing(struct Proyek daftarProyek[], int jumlahProyek) {
    int idTarget = 0;
    printf("Masukkan ID Proyek (angka): ");
    int statusId = bacaInt(&idTarget);
    if (statusId == -1) {
        return;
    }
    if (statusId == 0) {
        printf("ERROR: ID Proyek tidak valid.\n");
        return;
    }

    int idx = cariProyekById(daftarProyek, jumlahProyek, idTarget);
    if (idx == -1) {
        printf("ERROR: Proyek tidak ditemukan.\n");
        return;
    }

    char kodeId[20];
    char teksTahapLama[30];
    char teksBayar[30];
    int statusBayar = hitungStatusBayar(daftarProyek[idx]);
    int sisaTagihan = hitungSisaTagihan(daftarProyek[idx]);

    formatIdProyek(daftarProyek[idx].idProyek, kodeId);
    namaStatusEditing(daftarProyek[idx].statusEditing, teksTahapLama);
    namaStatusBayar(statusBayar, teksBayar);

    printf(
        "Proyek: %s (%s) | Tahap Saat Ini: %s | Status Bayar: %s | Sisa Tagihan: Rp %d\n",
        kodeId,
        daftarProyek[idx].namaKlien,
        teksTahapLama,
        teksBayar,
        sisaTagihan
    );

    int tahapBaru = -1;
    printf("Tahap Baru (0=Belum Diedit, 1=Proses Editing, 2=Preview Klien, 3=Revisi, 4=Selesai): ");
    int statusTahap = bacaInt(&tahapBaru);
    if (statusTahap == -1) {
        return;
    }
    if (statusTahap == 0 || tahapBaru < 0 || tahapBaru > 4) {
        printf("ERROR: Pilihan tahap tidak valid.\n");
        return;
    }

    if (tahapBaru == 4 && statusBayar != 2) {
        printf(
            "ERROR BELUM LUNAS: Proyek %s masih memiliki sisa tagihan Rp %d. Lunasi di Menu 5 sebelum menandai Selesai.\n",
            kodeId,
            sisaTagihan
        );
        return;
    }

    if (tahapBaru == 2 || tahapBaru == 4) {
        char linkBaru[100];
        printf("Link Preview/Hasil Akhir (kosongkan jika tetap): ");
        if (bacaTeks(linkBaru, 100) == 0) {
            return;
        }
        int posAwal = 0;
        while (linkBaru[posAwal] == ' ' || linkBaru[posAwal] == '\t') {
            posAwal++;
        }
        if (linkBaru[posAwal] != '\0') {
            bersihkanPemisah(linkBaru);
            strcpy(daftarProyek[idx].linkHasil, linkBaru);
        }
    }

    daftarProyek[idx].statusEditing = tahapBaru;
    simpanProyek(daftarProyek, jumlahProyek);

    char teksTahapBaru[30];
    namaStatusEditing(tahapBaru, teksTahapBaru);
    printf("STATUS: BERHASIL - Tahap editing %s diperbarui menjadi %s.\n", kodeId, teksTahapBaru);
}

void catatRevisiKlien(
    struct Proyek daftarProyek[], int jumlahProyek,
    struct Foto daftarFoto[], int jumlahFoto,
    struct Revisi daftarRevisi[], int *jumlahRevisi,
    struct Transaksi daftarTransaksi[], int jumlahTransaksi,
    int tanggalHariIni
) {
    if (*jumlahRevisi >= 200) {
        printf("ERROR: Kapasitas riwayat revisi penuh.\n");
        return;
    }

    int idTarget = 0;
    printf("Masukkan ID Proyek (angka): ");
    int statusId = bacaInt(&idTarget);
    if (statusId == -1) {
        return;
    }
    if (statusId == 0) {
        printf("ERROR: ID Proyek tidak valid.\n");
        return;
    }

    int idx = cariProyekById(daftarProyek, jumlahProyek, idTarget);
    if (idx == -1) {
        printf("ERROR: Proyek tidak ditemukan.\n");
        return;
    }

    int biayaRevisi = 0;
    if (daftarProyek[idx].jumlahRevisi >= daftarProyek[idx].batasRevisi) {
        printf(
            "PERINGATAN KUOTA REVISI: Kuota revisi gratis (%d/%d) sudah habis.\n",
            daftarProyek[idx].jumlahRevisi,
            daftarProyek[idx].batasRevisi
        );
        printf("Lanjut sebagai revisi berbayar? (Y/T): ");
        int konfirmasi = bacaKonfirmasi();
        if (konfirmasi == -1) {
            return;
        }
        if (konfirmasi != 1) {
            printf("STATUS: DIBATALKAN - Pencatatan revisi dibatalkan.\n");
            return;
        }

        printf("Biaya Tambahan Revisi (Rp): ");
        int statusBiaya = bacaInt(&biayaRevisi);
        if (statusBiaya == -1) {
            return;
        }
        if (statusBiaya == 0 || biayaRevisi < 0) {
            printf("ERROR: Biaya revisi tidak valid.\n");
            return;
        }
    }

    char inputKode[80];
    printf("Daftar Kode Foto Revisi (pisah koma/spasi, misal 0142, 0155): ");
    if (bacaTeks(inputKode, 80) == 0) {
        return;
    }
    bersihkanPemisah(inputKode);

    char daftarKode[50][20];
    int duplikat = 0;
    int jumlahKodeUnik = parsDaftarKode(inputKode, daftarKode, 50, &duplikat);
    if (jumlahKodeUnik == 0) {
        printf("ERROR: Kode foto revisi tidak boleh kosong.\n");
        return;
    }

    char catatan[120];
    printf("Catatan Revisi Klien: ");
    if (bacaTeks(catatan, 120) == 0) {
        return;
    }
    bersihkanPemisah(catatan);
    int posCatatan = 0;
    while (catatan[posCatatan] == ' ' || catatan[posCatatan] == '\t') {
        posCatatan++;
    }
    if (catatan[posCatatan] == '\0') {
        printf("ERROR: Catatan revisi tidak boleh kosong.\n");
        return;
    }

    int deadlineBaru = 0;
    printf("Deadline Revisi Baru (YYYYMMDD): ");
    int statusDeadline = bacaInt(&deadlineBaru);
    if (statusDeadline == -1) {
        return;
    }
    if (statusDeadline == 0 || validasiTanggal(deadlineBaru) == 0) {
        printf("ERROR: Tanggal deadline revisi tidak valid.\n");
        return;
    }

    int fotoCocok = 0;
    int tersalinFisik = 0;
    char tidakDitemukanCsv[512];
    tidakDitemukanCsv[0] = '\0';

    char folderSumber[260];
    ambilFolderSumberProyek(daftarProyek[idx], folderSumber, 260);
    int pakaiSubfolderEksternal = 0;
    if (daftarProyek[idx].folderSumber[0] != '\0' &&
        strcmp(daftarProyek[idx].folderSumber, "-") != 0 &&
        strcmp(daftarProyek[idx].folderSumber, "foto_master") != 0) {
        pakaiSubfolderEksternal = 1;
    }

    for (int k = 0; k < jumlahKodeUnik; k++) {
        int ketemu = 0;
        for (int j = 0; j < jumlahFoto; j++) {
            if (daftarFoto[j].idProyek == idTarget) {
                char kodeFotoBesar[20];
                strcpy(kodeFotoBesar, daftarFoto[j].kodeFoto);
                ubahKeHurufBesar(kodeFotoBesar);
                if (strcmp(kodeFotoBesar, daftarKode[k]) == 0) {
                    ketemu = 1;
                    daftarFoto[j].statusFoto = 2;
                    fotoCocok++;

                    char pathSumber[400];
                    char pathTujuan[400];
                    char folderRevisi[320];
                    int resSalin = 0;

                    gabungPath(folderSumber, daftarFoto[j].namaFile, pathSumber, 400);
                    if (pakaiSubfolderEksternal == 1) {
                        gabungPath(folderSumber, "Revisi", folderRevisi, 320);
                        gabungPath(folderRevisi, daftarFoto[j].namaFile, pathTujuan, 400);
                        resSalin = salinFileBiner(pathSumber, pathTujuan);
                        if (resSalin == -1) {
                            gabungPath("revisi_foto", daftarFoto[j].namaFile, pathTujuan, 400);
                            resSalin = salinFileBiner(pathSumber, pathTujuan);
                        }
                    } else {
                        gabungPath("revisi_foto", daftarFoto[j].namaFile, pathTujuan, 400);
                        resSalin = salinFileBiner(pathSumber, pathTujuan);
                    }

                    if (resSalin == 1) {
                        tersalinFisik++;
                    }
                }
            }
        }

        if (ketemu == 0) {
            int panjangSekarang = (int)strlen(tidakDitemukanCsv);
            int panjangTambah = (int)strlen(daftarKode[k]);
            if (panjangSekarang == 0) {
                if (panjangTambah < 511) {
                    strcat(tidakDitemukanCsv, daftarKode[k]);
                }
            } else {
                if (panjangSekarang + 2 + panjangTambah < 511) {
                    strcat(tidakDitemukanCsv, ", ");
                    strcat(tidakDitemukanCsv, daftarKode[k]);
                }
            }
        }
    }

    daftarProyek[idx].jumlahRevisi++;
    daftarProyek[idx].biayaTambahan += biayaRevisi;
    daftarProyek[idx].deadline = deadlineBaru;
    daftarProyek[idx].statusEditing = 3;

    struct Revisi r;
    r.idRevisi = cariIdBerikutnyaRevisi(daftarRevisi, *jumlahRevisi);
    r.idProyek = daftarProyek[idx].idProyek;
    r.revisiKe = daftarProyek[idx].jumlahRevisi;
    r.tanggalRevisi = tanggalHariIni;
    strcpy(r.kodeFotoRevisi, inputKode);
    strcpy(r.catatan, catatan);
    r.biayaRevisi = biayaRevisi;

    daftarRevisi[*jumlahRevisi] = r;
    (*jumlahRevisi)++;

    simpanSemuaData(
        daftarProyek, jumlahProyek,
        daftarFoto, jumlahFoto,
        daftarRevisi, *jumlahRevisi,
        daftarTransaksi, jumlahTransaksi
    );

    char kodeId[20];
    formatIdProyek(daftarProyek[idx].idProyek, kodeId);

    printf("\n[RINGKASAN REVISI TERCATAT]\n");
    printf("Proyek               : %s (%s)\n", kodeId, daftarProyek[idx].namaKlien);
    printf("Revisi Ke            : %d\n", r.revisiKe);
    printf("Deadline Baru        : %d\n", daftarProyek[idx].deadline);
    printf("Biaya Tambahan       : Rp %d\n", biayaRevisi);
    printf("Foto Ditandai Revisi : %d\n", fotoCocok);
    printf("File Fisik Tersalin  : %d\n", tersalinFisik);
    if (tidakDitemukanCsv[0] == '\0') {
        printf("Kode Tidak Ditemukan : -\n");
    } else {
        printf("Kode Tidak Ditemukan : %s\n", tidakDitemukanCsv);
    }
    printf("STATUS: BERHASIL - Revisi berhasil dicatat dan tagihan diperbarui.\n");
}

void lihatRiwayatRevisi(
    struct Proyek daftarProyek[], int jumlahProyek,
    struct Revisi daftarRevisi[], int jumlahRevisi
) {
    int idTarget = 0;
    printf("Masukkan ID Proyek (0 untuk semua): ");
    int statusId = bacaInt(&idTarget);
    if (statusId == -1) {
        return;
    }
    if (statusId == 0 || idTarget < 0) {
        printf("ERROR: ID Proyek tidak valid.\n");
        return;
    }

    if (idTarget > 0 && cariProyekById(daftarProyek, jumlahProyek, idTarget) == -1) {
        printf("ERROR: Proyek tidak ditemukan.\n");
        return;
    }

    int ditemukan = 0;
    for (int i = 0; i < jumlahRevisi; i++) {
        if (idTarget == 0 || daftarRevisi[i].idProyek == idTarget) {
            if (ditemukan == 0) {
                printf("\n[RIWAYAT REVISI PROYEK]\n");
                printf("ID Rev | ID Proyek | Revisi Ke | Tanggal | Kode Foto | Biaya (Rp) | Catatan\n");
                printf("--------------------------------------------------------------------------------\n");
            }
            char kodeId[20];
            formatIdProyek(daftarRevisi[i].idProyek, kodeId);
            printf(
                "%d | %s | %d | %d | %s | %d | %s\n",
                daftarRevisi[i].idRevisi,
                kodeId,
                daftarRevisi[i].revisiKe,
                daftarRevisi[i].tanggalRevisi,
                daftarRevisi[i].kodeFotoRevisi,
                daftarRevisi[i].biayaRevisi,
                daftarRevisi[i].catatan
            );
            ditemukan++;
        }
    }

    if (ditemukan == 0) {
        printf("INFO: Belum ada riwayat revisi.\n");
    }
}

void menuEditing(
    struct Proyek daftarProyek[], int jumlahProyek,
    struct Foto daftarFoto[], int jumlahFoto,
    struct Revisi daftarRevisi[], int *jumlahRevisi,
    struct Transaksi daftarTransaksi[], int jumlahTransaksi,
    int tanggalHariIni
) {
    int pilihan = -1;
    do {
        printf("\n--- MENU 4: PROGRES EDITING, DEADLINE & REVISI ---\n");
        printf("1. Antrean Editing & Peringatan Deadline\n");
        printf("2. Update Progres / Tahap Editing (Cek Pelunasan)\n");
        printf("3. Catat & Kelola Revisi Mendadak Klien\n");
        printf("4. Lihat Riwayat Revisi Proyek\n");
        printf("0. Kembali ke Menu Utama\n");
        printf("Pilih sub-menu (0-4): ");

        int statusBaca = bacaInt(&pilihan);
        if (statusBaca == -1) {
            break;
        }
        if (statusBaca == 0) {
            printf("ERROR: Input harus berupa angka 0 sampai 4.\n");
            pilihan = -1;
            continue;
        }

        switch (pilihan) {
            case 1:
                tampilAntreanEditing(daftarProyek, jumlahProyek, tanggalHariIni);
                break;
            case 2:
                updateProgresEditing(daftarProyek, jumlahProyek);
                break;
            case 3:
                catatRevisiKlien(
                    daftarProyek, jumlahProyek,
                    daftarFoto, jumlahFoto,
                    daftarRevisi, jumlahRevisi,
                    daftarTransaksi, jumlahTransaksi,
                    tanggalHariIni
                );
                break;
            case 4:
                lihatRiwayatRevisi(daftarProyek, jumlahProyek, daftarRevisi, *jumlahRevisi);
                break;
            case 0:
                break;
            default:
                printf("ERROR: Pilihan tidak valid. Pilih angka 0 sampai 4.\n");
                break;
        }
    } while (pilihan != 0);
}
