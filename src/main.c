#include "proyek.h"

void tampilDashboard(struct Proyek daftarProyek[], int jumlahProyek, int tanggalHariIni) {
    int proyekAktif = 0;
    int proyekRevisi = 0;
    int terlambat = 0;
    int mepet = 0;
    int aman = 0;
    int klienBelumLunas = 0;
    long long int totalPiutang = 0;
    long long int totalMasuk = 0;

    for (int i = 0; i < jumlahProyek; i++) {
        totalMasuk += daftarProyek[i].totalDibayar;
        int sisa = hitungSisaTagihan(daftarProyek[i]);
        if (sisa > 0) {
            klienBelumLunas++;
            totalPiutang += sisa;
        }
        if (daftarProyek[i].statusEditing != 4) {
            proyekAktif++;
            int selisih = selisihHari(tanggalHariIni, daftarProyek[i].deadline);
            if (selisih < 0) {
                terlambat++;
            } else if (selisih <= 3) {
                mepet++;
            } else {
                aman++;
            }
        }
        if (daftarProyek[i].statusEditing == 3) {
            proyekRevisi++;
        }
    }

    printf("\n================================================================================\n");
    printf("                      DASHBOARD / RINGKASAN PEKERJAAN\n");
    printf("================================================================================\n");
    printf("Tanggal Hari Ini       : %d\n", tanggalHariIni);
    printf("Total Proyek           : %d\n", jumlahProyek);
    printf("Proyek Editing Aktif   : %d\n", proyekAktif);
    if (proyekAktif >= 3) {
        printf("Status Beban Kerja     : OVERLOAD (>= 3 proyek belum selesai)\n");
    } else {
        printf("Status Beban Kerja     : NORMAL\n");
    }
    printf("Deadline Terlambat     : %d\n", terlambat);
    printf("Deadline Mepet         : %d\n", mepet);
    printf("Deadline Aman          : %d\n", aman);
    printf("Proyek Tahap Revisi    : %d\n", proyekRevisi);
    printf("Klien Belum Lunas      : %d\n", klienBelumLunas);
    printf("Total Piutang          : Rp %lld\n", totalPiutang);
    printf("Total Pendapatan Masuk : Rp %lld\n", totalMasuk);

    struct Proyek urutJadwal[100];
    int jumlahJadwal = 0;
    for (int i = 0; i < jumlahProyek; i++) {
        if (daftarProyek[i].tanggalFoto >= tanggalHariIni) {
            urutJadwal[jumlahJadwal] = daftarProyek[i];
            jumlahJadwal++;
        }
    }
    for (int i = 0; i < jumlahJadwal - 1; i++) {
        for (int j = 0; j < jumlahJadwal - i - 1; j++) {
            if (urutJadwal[j].tanggalFoto > urutJadwal[j + 1].tanggalFoto) {
                struct Proyek temp = urutJadwal[j];
                urutJadwal[j] = urutJadwal[j + 1];
                urutJadwal[j + 1] = temp;
            }
        }
    }

    printf("\n[JADWAL PEMOTRETAN TERDEKAT]\n");
    if (jumlahJadwal == 0) {
        printf("INFO: Belum ada jadwal pemotretan mendatang.\n");
    } else {
        printf("ID | Nama Klien | Jenis Job | Tgl Foto | Deadline | Status Editing\n");
        printf("--------------------------------------------------------------------------------\n");
        int batas = jumlahJadwal < 5 ? jumlahJadwal : 5;
        for (int i = 0; i < batas; i++) {
            char kodeId[20];
            char teksStatus[30];
            formatIdProyek(urutJadwal[i].idProyek, kodeId);
            namaStatusEditing(urutJadwal[i].statusEditing, teksStatus);
            printf(
                "%s | %s | %s | %d | %d | %s\n",
                kodeId,
                urutJadwal[i].namaKlien,
                urutJadwal[i].jenisJob,
                urutJadwal[i].tanggalFoto,
                urutJadwal[i].deadline,
                teksStatus
            );
        }
    }

    struct Proyek urutDeadline[100];
    int jumlahPeringatan = 0;
    for (int i = 0; i < jumlahProyek; i++) {
        if (daftarProyek[i].statusEditing != 4) {
            int selisih = selisihHari(tanggalHariIni, daftarProyek[i].deadline);
            if (selisih <= 3) {
                urutDeadline[jumlahPeringatan] = daftarProyek[i];
                jumlahPeringatan++;
            }
        }
    }
    for (int i = 0; i < jumlahPeringatan - 1; i++) {
        for (int j = 0; j < jumlahPeringatan - i - 1; j++) {
            if (urutDeadline[j].deadline > urutDeadline[j + 1].deadline) {
                struct Proyek temp = urutDeadline[j];
                urutDeadline[j] = urutDeadline[j + 1];
                urutDeadline[j + 1] = temp;
            }
        }
    }

    printf("\n[PERINGATAN DEADLINE]\n");
    if (jumlahPeringatan == 0) {
        printf("INFO: Tidak ada proyek dengan deadline mepet atau terlambat.\n");
    } else {
        printf("ID | Nama Klien | Deadline | Sisa Hari | Indikator | Status Editing\n");
        printf("--------------------------------------------------------------------------------\n");
        for (int i = 0; i < jumlahPeringatan; i++) {
            char kodeId[20];
            char teksIndikator[20];
            char teksStatus[30];
            int selisih = selisihHari(tanggalHariIni, urutDeadline[i].deadline);
            formatIdProyek(urutDeadline[i].idProyek, kodeId);
            labelDeadline(selisih, teksIndikator);
            namaStatusEditing(urutDeadline[i].statusEditing, teksStatus);
            printf(
                "%s | %s | %d | %d | %s | %s\n",
                kodeId,
                urutDeadline[i].namaKlien,
                urutDeadline[i].deadline,
                selisih,
                teksIndikator,
                teksStatus
            );
        }
    }

    printf("\n[PROYEK DALAM TAHAP REVISI]\n");
    if (proyekRevisi == 0) {
        printf("INFO: Tidak ada proyek yang sedang dalam tahap revisi.\n");
    } else {
        printf("ID | Nama Klien | Revisi | Deadline | Sisa Tagihan\n");
        printf("--------------------------------------------------------------------------------\n");
        for (int i = 0; i < jumlahProyek; i++) {
            if (daftarProyek[i].statusEditing == 3) {
                char kodeId[20];
                formatIdProyek(daftarProyek[i].idProyek, kodeId);
                printf(
                    "%s | %s | %d/%d | %d | %d\n",
                    kodeId,
                    daftarProyek[i].namaKlien,
                    daftarProyek[i].jumlahRevisi,
                    daftarProyek[i].batasRevisi,
                    daftarProyek[i].deadline,
                    hitungSisaTagihan(daftarProyek[i])
                );
            }
        }
    }
    printf("================================================================================\n");
}

void ubahTanggalHariIni(int *tanggalHariIni) {
    int tanggalBaru = 0;
    printf("\n--- UBAH TANGGAL HARI INI ---\n");
    printf("Tanggal saat ini : %d\n", *tanggalHariIni);
    printf("Masukkan tanggal baru (YYYYMMDD): ");
    int status = bacaInt(&tanggalBaru);
    if (status == -1) {
        return;
    }
    if (status == 0 || validasiTanggal(tanggalBaru) == 0) {
        printf("ERROR: Format tanggal tidak valid. Gunakan YYYYMMDD yang benar.\n");
        return;
    }
    *tanggalHariIni = tanggalBaru;
    simpanTanggal(*tanggalHariIni);
    printf("STATUS: BERHASIL - Tanggal hari ini diubah menjadi %d.\n", *tanggalHariIni);
}

int main() {
    struct Proyek daftarProyek[100];
    struct Foto daftarFoto[500];
    struct Revisi daftarRevisi[200];
    struct Transaksi daftarTransaksi[200];

    int tanggalHariIni = muatTanggal();
    int jumlahProyek = muatProyek(daftarProyek, 100);
    int jumlahFoto = muatFoto(daftarFoto, 500);
    int jumlahRevisi = muatRevisi(daftarRevisi, 200);
    int jumlahTransaksi = muatTransaksi(daftarTransaksi, 200);

    int pilihan = -1;
    do {
        printf("\n================================================================================\n");
        printf("        PLATFORM MANAJEMEN PROYEK FOTOGRAFER FREELANCE (GROUP 9)\n");
        printf("================================================================================\n");
        printf("Tanggal Hari Ini : %d | Total Proyek : %d | Editing Aktif : %d\n",
            tanggalHariIni,
            jumlahProyek,
            hitungProyekAktif(daftarProyek, jumlahProyek)
        );
        printf("--------------------------------------------------------------------------------\n");
        printf("1. Dashboard / Ringkasan Pekerjaan\n");
        printf("2. Jadwal & Booking Job\n");
        printf("3. Manajemen & Sortir File Foto\n");
        printf("4. Progres Editing, Deadline & Revisi\n");
        printf("5. Pembayaran & Keuangan Klien\n");
        printf("6. Ubah Tanggal Hari Ini\n");
        printf("0. Keluar\n");
        printf("Pilih menu (0-6): ");

        int statusBaca = bacaInt(&pilihan);
        if (statusBaca == -1) {
            break;
        }
        if (statusBaca == 0) {
            printf("ERROR: Input harus berupa angka 0 sampai 6.\n");
            pilihan = -1;
            continue;
        }

        switch (pilihan) {
            case 1:
                tampilDashboard(daftarProyek, jumlahProyek, tanggalHariIni);
                break;
            case 2:
                menuJadwal(
                    daftarProyek, &jumlahProyek,
                    daftarFoto, &jumlahFoto,
                    daftarRevisi, &jumlahRevisi,
                    daftarTransaksi, &jumlahTransaksi
                );
                break;
            case 3:
                menuFoto(daftarProyek, jumlahProyek, daftarFoto, &jumlahFoto, tanggalHariIni);
                break;
            case 4:
                menuEditing(
                    daftarProyek, jumlahProyek,
                    daftarFoto, jumlahFoto,
                    daftarRevisi, &jumlahRevisi,
                    daftarTransaksi, jumlahTransaksi,
                    tanggalHariIni
                );
                break;
            case 5:
                menuKeuangan(
                    daftarProyek, jumlahProyek,
                    daftarFoto, jumlahFoto,
                    daftarRevisi, jumlahRevisi,
                    daftarTransaksi, &jumlahTransaksi,
                    tanggalHariIni
                );
                break;
            case 6:
                ubahTanggalHariIni(&tanggalHariIni);
                break;
            case 0:
                simpanSemuaData(
                    daftarProyek, jumlahProyek,
                    daftarFoto, jumlahFoto,
                    daftarRevisi, jumlahRevisi,
                    daftarTransaksi, jumlahTransaksi
                );
                printf("Terima kasih. Semua data telah disimpan.\n");
                break;
            default:
                printf("ERROR: Pilihan tidak valid. Pilih angka 0 sampai 6.\n");
                break;
        }
    } while (pilihan != 0);

    return 0;
}
