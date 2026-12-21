#include "proyek.h"

void lihatStatusPembayaran(struct Proyek daftarProyek[], int jumlahProyek) {
    int filter = -1;
    printf("Filter Status (0=Semua, 1=Belum Bayar, 2=DP/Sebagian, 3=Lunas): ");
    int statusFilter = bacaInt(&filter);
    if (statusFilter == -1) {
        return;
    }
    if (statusFilter == 0 || filter < 0 || filter > 3) {
        printf("ERROR: Pilihan filter tidak valid.\n");
        return;
    }

    int ditemukan = 0;
    for (int i = 0; i < jumlahProyek; i++) {
        int statusBayar = hitungStatusBayar(daftarProyek[i]);
        if (filter == 0 || statusBayar == filter - 1) {
            if (ditemukan == 0) {
                printf("\n[STATUS PEMBAYARAN KLIEN]\n");
                printf("ID | Nama Klien | Jenis Job | Biaya Dasar | Biaya Revisi | Total Tagihan | Sudah Dibayar | Sisa Tagihan | Status Bayar\n");
                printf("--------------------------------------------------------------------------------\n");
            }
            char kodeId[20];
            char teksBayar[30];
            formatIdProyek(daftarProyek[i].idProyek, kodeId);
            namaStatusBayar(statusBayar, teksBayar);
            printf(
                "%s | %s | %s | %d | %d | %d | %d | %d | %s\n",
                kodeId,
                daftarProyek[i].namaKlien,
                daftarProyek[i].jenisJob,
                daftarProyek[i].biayaDasar,
                daftarProyek[i].biayaTambahan,
                hitungTotalTagihan(daftarProyek[i]),
                daftarProyek[i].totalDibayar,
                hitungSisaTagihan(daftarProyek[i]),
                teksBayar
            );
            ditemukan++;
        }
    }

    if (ditemukan == 0) {
        printf("INFO: Tidak ada data pembayaran sesuai filter.\n");
    }
}

void catatPembayaranMasuk(
    struct Proyek daftarProyek[], int jumlahProyek,
    struct Foto daftarFoto[], int jumlahFoto,
    struct Revisi daftarRevisi[], int jumlahRevisi,
    struct Transaksi daftarTransaksi[], int *jumlahTransaksi,
    int tanggalHariIni
) {
    if (*jumlahTransaksi >= 200) {
        printf("ERROR: Kapasitas riwayat transaksi penuh.\n");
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

    char kodeId[20];
    formatIdProyek(daftarProyek[idx].idProyek, kodeId);

    int total = hitungTotalTagihan(daftarProyek[idx]);
    int sisa = hitungSisaTagihan(daftarProyek[idx]);
    if (sisa <= 0) {
        printf("INFO: Proyek %s sudah Lunas.\n", kodeId);
        return;
    }

    printf("Proyek        : %s (%s)\n", kodeId, daftarProyek[idx].namaKlien);
    printf("Total Tagihan : Rp %d\n", total);
    printf("Sudah Dibayar : Rp %d\n", daftarProyek[idx].totalDibayar);
    printf("Sisa Tagihan  : Rp %d\n", sisa);

    int nominal = 0;
    printf("Nominal Pembayaran Masuk (Rp): ");
    int statusNominal = bacaInt(&nominal);
    if (statusNominal == -1) {
        return;
    }
    if (statusNominal == 0 || nominal <= 0 || nominal > sisa) {
        printf("ERROR: Nominal harus lebih dari 0 dan tidak melebihi sisa tagihan.\n");
        return;
    }

    int tglBayar = 0;
    printf("Tanggal Bayar (YYYYMMDD, isi 0 untuk hari ini): ");
    int statusTgl = bacaInt(&tglBayar);
    if (statusTgl == -1) {
        return;
    }
    if (statusTgl == 0) {
        printf("ERROR: Tanggal bayar tidak valid.\n");
        return;
    }
    if (tglBayar == 0) {
        tglBayar = tanggalHariIni;
    } else if (validasiTanggal(tglBayar) == 0) {
        printf("ERROR: Tanggal bayar tidak valid.\n");
        return;
    }

    int pilMetode = 0;
    printf("Metode Pembayaran (1=Transfer, 2=QRIS, 3=Cash): ");
    int statusMetode = bacaInt(&pilMetode);
    if (statusMetode == -1) {
        return;
    }
    if (statusMetode == 0 || pilMetode < 1 || pilMetode > 3) {
        printf("ERROR: Metode pembayaran tidak valid.\n");
        return;
    }

    char metode[20];
    if (pilMetode == 1) {
        strcpy(metode, "Transfer");
    } else if (pilMetode == 2) {
        strcpy(metode, "QRIS");
    } else {
        strcpy(metode, "Cash");
    }

    daftarProyek[idx].totalDibayar += nominal;

    struct Transaksi t;
    t.idTransaksi = cariIdBerikutnyaTransaksi(daftarTransaksi, *jumlahTransaksi);
    t.idProyek = daftarProyek[idx].idProyek;
    t.tanggalBayar = tglBayar;
    t.nominal = nominal;
    strcpy(t.metode, metode);

    daftarTransaksi[*jumlahTransaksi] = t;
    (*jumlahTransaksi)++;

    simpanSemuaData(
        daftarProyek, jumlahProyek,
        daftarFoto, jumlahFoto,
        daftarRevisi, jumlahRevisi,
        daftarTransaksi, *jumlahTransaksi
    );

    int sisaBaru = hitungSisaTagihan(daftarProyek[idx]);
    char teksStatusBaru[30];
    namaStatusBayar(hitungStatusBayar(daftarProyek[idx]), teksStatusBaru);

    printf("\n[BUKTI PEMBAYARAN TERCATAT]\n");
    printf("ID Transaksi  : %d\n", t.idTransaksi);
    printf("Proyek        : %s (%s)\n", kodeId, daftarProyek[idx].namaKlien);
    printf("Tanggal Bayar : %d\n", t.tanggalBayar);
    printf("Metode        : %s\n", t.metode);
    printf("Nominal Masuk : Rp %d\n", t.nominal);
    printf("Sudah Dibayar : Rp %d\n", daftarProyek[idx].totalDibayar);
    printf("Sisa Tagihan  : Rp %d\n", sisaBaru);
    printf("Status Bayar  : %s\n", teksStatusBaru);
    printf(
        "STATUS: BERHASIL - Pembayaran Rp %d untuk %s berhasil dicatat (Status: %s).\n",
        nominal,
        kodeId,
        teksStatusBaru
    );
}

void tagihanTertunggakDanReminder(struct Proyek daftarProyek[], int jumlahProyek) {
    struct Proyek tertunggak[100];
    int jumlahTertunggak = 0;

    for (int i = 0; i < jumlahProyek; i++) {
        if (hitungSisaTagihan(daftarProyek[i]) > 0 && jumlahTertunggak < 100) {
            tertunggak[jumlahTertunggak] = daftarProyek[i];
            jumlahTertunggak++;
        }
    }

    if (jumlahTertunggak == 0) {
        printf("INFO: Semua klien sudah lunas. Tidak ada tagihan tertunggak.\n");
        return;
    }

    for (int i = 0; i < jumlahTertunggak - 1; i++) {
        for (int j = 0; j < jumlahTertunggak - i - 1; j++) {
            int sisaJ = hitungSisaTagihan(tertunggak[j]);
            int sisaBerikut = hitungSisaTagihan(tertunggak[j + 1]);
            if (sisaJ < sisaBerikut ||
                (sisaJ == sisaBerikut && tertunggak[j].idProyek > tertunggak[j + 1].idProyek)) {
                struct Proyek temp = tertunggak[j];
                tertunggak[j] = tertunggak[j + 1];
                tertunggak[j + 1] = temp;
            }
        }
    }

    printf("\n[DAFTAR TAGIHAN TERTUNGGAK]\n");
    printf("ID | Nama Klien | Jenis Job | Total Tagihan | Sudah Dibayar | Sisa Tagihan | Status Editing\n");
    printf("--------------------------------------------------------------------------------\n");
    for (int i = 0; i < jumlahTertunggak; i++) {
        char kodeId[20];
        char teksEditing[30];
        formatIdProyek(tertunggak[i].idProyek, kodeId);
        namaStatusEditing(tertunggak[i].statusEditing, teksEditing);
        printf(
            "%s | %s | %s | %d | %d | %d | %s\n",
            kodeId,
            tertunggak[i].namaKlien,
            tertunggak[i].jenisJob,
            hitungTotalTagihan(tertunggak[i]),
            tertunggak[i].totalDibayar,
            hitungSisaTagihan(tertunggak[i]),
            teksEditing
        );
    }

    int idTarget = 0;
    printf("Masukkan ID Proyek untuk buat draf reminder WA (0 untuk kembali): ");
    int statusId = bacaInt(&idTarget);
    if (statusId == -1) {
        return;
    }
    if (statusId == 0) {
        printf("ERROR: ID Proyek tidak valid.\n");
        return;
    }
    if (idTarget <= 0) {
        return;
    }

    int idx = cariProyekById(daftarProyek, jumlahProyek, idTarget);
    if (idx == -1) {
        printf("ERROR: Proyek tidak ditemukan.\n");
        return;
    }

    int sisa = hitungSisaTagihan(daftarProyek[idx]);
    if (sisa <= 0) {
        printf("INFO: Proyek tersebut sudah lunas.\n");
        return;
    }

    int total = hitungTotalTagihan(daftarProyek[idx]);
    char kodeId[20];
    formatIdProyek(daftarProyek[idx].idProyek, kodeId);

    printf("\n--- DRAF PESAN WHATSAPP ---\n");
    printf("Halo Kak %s,\n", daftarProyek[idx].namaKlien);
    printf("Berikut rincian tagihan untuk proyek %s (%s):\n", daftarProyek[idx].jenisJob, kodeId);
    printf("- Total Tagihan : Rp %d\n", total);
    printf("- Sudah Dibayar : Rp %d\n", daftarProyek[idx].totalDibayar);
    printf("- Sisa Tagihan  : Rp %d\n", sisa);
    printf("\n");
    printf("Mohon kesediaannya untuk menyelesaikan pembayaran agar file hasil akhir dapat segera kami kirimkan.\n");
    printf("Pembayaran dapat dilakukan melalui Transfer BCA 1234567890 a.n. Studio Fotografi Group 9 atau QRIS.\n");
    printf("Terima kasih banyak atas kepercayaannya!\n");
    printf("--- AKHIR DRAF WHATSAPP ---\n");
}

void rekapKeuanganDanRiwayat(
    struct Proyek daftarProyek[], int jumlahProyek,
    struct Transaksi daftarTransaksi[], int jumlahTransaksi
) {
    int mode = 0;
    printf("Filter Periode (1=Semua Periode, 2=Filter Bulan & Tahun): ");
    int statusMode = bacaInt(&mode);
    if (statusMode == -1) {
        return;
    }
    if (statusMode == 0 || (mode != 1 && mode != 2)) {
        printf("ERROR: Pilihan periode tidak valid.\n");
        return;
    }

    int filterTahun = 0;
    int filterBulan = 0;
    if (mode == 2) {
        printf("Masukkan Tahun (YYYY): ");
        int statusTahun = bacaInt(&filterTahun);
        if (statusTahun == -1) {
            return;
        }
        if (statusTahun == 0 || filterTahun < 2000 || filterTahun > 2099) {
            printf("ERROR: Tahun tidak valid.\n");
            return;
        }

        printf("Masukkan Bulan (1-12): ");
        int statusBulan = bacaInt(&filterBulan);
        if (statusBulan == -1) {
            return;
        }
        if (statusBulan == 0 || filterBulan < 1 || filterBulan > 12) {
            printf("ERROR: Bulan tidak valid.\n");
            return;
        }
    }

    long long int totalOmzet = 0;
    long long int totalUangMasuk = 0;
    long long int totalPiutang = 0;
    int jmlLunas = 0;
    int jmlDp = 0;
    int jmlBelumBayar = 0;
    int jmlProyekPeriode = 0;

    for (int i = 0; i < jumlahProyek; i++) {
        int cocok = 1;
        if (mode == 2) {
            int tahunProyek = daftarProyek[i].tanggalFoto / 10000;
            int bulanProyek = (daftarProyek[i].tanggalFoto / 100) % 100;
            if (tahunProyek != filterTahun || bulanProyek != filterBulan) {
                cocok = 0;
            }
        }
        if (cocok == 1) {
            int totalTagihan = hitungTotalTagihan(daftarProyek[i]);
            int sisaTagihan = hitungSisaTagihan(daftarProyek[i]);
            int statusBayar = hitungStatusBayar(daftarProyek[i]);

            jmlProyekPeriode++;
            totalOmzet += totalTagihan;
            totalUangMasuk += daftarProyek[i].totalDibayar;
            totalPiutang += sisaTagihan;

            if (statusBayar == 2) {
                jmlLunas++;
            } else if (statusBayar == 1) {
                jmlDp++;
            } else {
                jmlBelumBayar++;
            }
        }
    }

    printf("\n[REKAP LAPORAN KEUANGAN]\n");
    if (mode == 1) {
        printf("Periode                : Semua Periode\n");
    } else {
        printf("Periode                : %04d-%02d\n", filterTahun, filterBulan);
    }
    printf("Jumlah Proyek          : %d\n", jmlProyekPeriode);
    printf("Total Omzet            : Rp %lld\n", totalOmzet);
    printf("Total Uang Masuk       : Rp %lld\n", totalUangMasuk);
    printf("Total Piutang          : Rp %lld\n", totalPiutang);
    printf("Proyek Lunas           : %d\n", jmlLunas);
    printf("Proyek DP/Sebagian     : %d\n", jmlDp);
    printf("Proyek Belum Bayar     : %d\n", jmlBelumBayar);

    printf("\n[RIWAYAT TRANSAKSI PEMBAYARAN]\n");
    int jmlTrx = 0;
    for (int i = 0; i < jumlahTransaksi; i++) {
        int cocok = 1;
        if (mode == 2) {
            int tahunTrx = daftarTransaksi[i].tanggalBayar / 10000;
            int bulanTrx = (daftarTransaksi[i].tanggalBayar / 100) % 100;
            if (tahunTrx != filterTahun || bulanTrx != filterBulan) {
                cocok = 0;
            }
        }
        if (cocok == 1) {
            if (jmlTrx == 0) {
                printf("ID Trx | ID Proyek | Nama Klien | Tanggal | Nominal (Rp) | Metode\n");
                printf("--------------------------------------------------------------------------------\n");
            }
            char kodeId[20];
            char namaKlien[60];
            formatIdProyek(daftarTransaksi[i].idProyek, kodeId);
            int idxProyek = cariProyekById(daftarProyek, jumlahProyek, daftarTransaksi[i].idProyek);
            if (idxProyek != -1) {
                strcpy(namaKlien, daftarProyek[idxProyek].namaKlien);
            } else {
                strcpy(namaKlien, "-");
            }
            printf(
                "%d | %s | %s | %d | %d | %s\n",
                daftarTransaksi[i].idTransaksi,
                kodeId,
                namaKlien,
                daftarTransaksi[i].tanggalBayar,
                daftarTransaksi[i].nominal,
                daftarTransaksi[i].metode
            );
            jmlTrx++;
        }
    }

    if (jmlTrx == 0) {
        printf("INFO: Belum ada riwayat transaksi pada periode ini.\n");
    }
}

void menuKeuangan(
    struct Proyek daftarProyek[], int jumlahProyek,
    struct Foto daftarFoto[], int jumlahFoto,
    struct Revisi daftarRevisi[], int jumlahRevisi,
    struct Transaksi daftarTransaksi[], int *jumlahTransaksi,
    int tanggalHariIni
) {
    int pilihan = -1;
    do {
        printf("\n--- MENU 5: PEMBAYARAN & KEUANGAN KLIEN ---\n");
        printf("1. Lihat Status Pembayaran Klien (Filter)\n");
        printf("2. Catat Pembayaran Masuk (DP / Pelunasan)\n");
        printf("3. Tagihan Tertunggak & Draf Pesan Reminder WA\n");
        printf("4. Rekap Laporan Keuangan & Riwayat Transaksi\n");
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
                lihatStatusPembayaran(daftarProyek, jumlahProyek);
                break;
            case 2:
                catatPembayaranMasuk(
                    daftarProyek, jumlahProyek,
                    daftarFoto, jumlahFoto,
                    daftarRevisi, jumlahRevisi,
                    daftarTransaksi, jumlahTransaksi,
                    tanggalHariIni
                );
                break;
            case 3:
                tagihanTertunggakDanReminder(daftarProyek, jumlahProyek);
                break;
            case 4:
                rekapKeuanganDanRiwayat(daftarProyek, jumlahProyek, daftarTransaksi, *jumlahTransaksi);
                break;
            case 0:
                break;
            default:
                printf("ERROR: Pilihan tidak valid. Pilih angka 0 sampai 4.\n");
                break;
        }
    } while (pilihan != 0);
}
