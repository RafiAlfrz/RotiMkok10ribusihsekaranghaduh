#include "proyek.h"

int teksKosongJadwal(char teks[]) {
    int i = 0;
    while (teks[i] != '\0') {
        if (teks[i] != ' ' && teks[i] != '\t') {
            return 0;
        }
        i++;
    }
    return 1;
}

int cekBentrokTanggal(struct Proyek daftarProyek[], int jumlahProyek, int tanggalFoto, int abaikanId) {
    for (int i = 0; i < jumlahProyek; i++) {
        if (daftarProyek[i].tanggalFoto == tanggalFoto && daftarProyek[i].idProyek != abaikanId) {
            return i;
        }
    }
    return -1;
}

void tambahJadwal(struct Proyek daftarProyek[], int *jumlahProyek) {
    if (*jumlahProyek >= 100) {
        printf("ERROR: Kapasitas proyek sudah penuh (maksimal 100).\n");
        return;
    }

    char namaKlien[60];
    printf("Nama Klien: ");
    if (bacaTeks(namaKlien, 60) == 0) {
        return;
    }
    bersihkanPemisah(namaKlien);
    if (teksKosongJadwal(namaKlien) == 1) {
        printf("ERROR: Nama klien tidak boleh kosong.\n");
        return;
    }

    char jenisJob[40];
    printf("Jenis Job (Wedding/Wisuda/Prewed/Event/Lainnya): ");
    if (bacaTeks(jenisJob, 40) == 0) {
        return;
    }
    bersihkanPemisah(jenisJob);
    if (teksKosongJadwal(jenisJob) == 1) {
        printf("ERROR: Jenis job tidak boleh kosong.\n");
        return;
    }

    int tanggalFoto = 0;
    int tanggalSiap = 0;
    while (tanggalSiap == 0) {
        printf("Tanggal Foto (YYYYMMDD): ");
        int statusTanggal = bacaInt(&tanggalFoto);
        if (statusTanggal == -1) {
            return;
        }
        if (statusTanggal == 0 || validasiTanggal(tanggalFoto) == 0) {
            printf("ERROR: Tanggal foto tidak valid.\n");
            return;
        }

        int idxBentrok = cekBentrokTanggal(daftarProyek, *jumlahProyek, tanggalFoto, -1);
        if (idxBentrok != -1) {
            char kodeBentrok[20];
            formatIdProyek(daftarProyek[idxBentrok].idProyek, kodeBentrok);
            printf(
                "PERINGATAN BENTROK: Tanggal %d sudah terisi oleh %s (%s).\n",
                tanggalFoto,
                kodeBentrok,
                daftarProyek[idxBentrok].namaKlien
            );
            printf("Pilih tanggal lain? (Y/T): ");
            int konfirmasiBentrok = bacaKonfirmasi();
            if (konfirmasiBentrok == -1) {
                return;
            }
            if (konfirmasiBentrok != 1) {
                printf("STATUS: DIBATALKAN - Jadwal tidak disimpan.\n");
                return;
            }
        } else {
            tanggalSiap = 1;
        }
    }

    int deadline = 0;
    printf("Deadline Editing (YYYYMMDD): ");
    int statusDeadline = bacaInt(&deadline);
    if (statusDeadline == -1) {
        return;
    }
    if (statusDeadline == 0 || validasiTanggal(deadline) == 0 || deadline < tanggalFoto) {
        printf("ERROR: Deadline harus valid dan tidak boleh sebelum tanggal foto.\n");
        return;
    }

    int kuotaFoto = 0;
    printf("Kuota Foto Editing: ");
    int statusKuota = bacaInt(&kuotaFoto);
    if (statusKuota == -1) {
        return;
    }
    if (statusKuota == 0 || kuotaFoto <= 0) {
        printf("ERROR: Kuota foto harus lebih dari 0.\n");
        return;
    }

    int batasRevisi = 0;
    printf("Batas Revisi Gratis: ");
    int statusRevisi = bacaInt(&batasRevisi);
    if (statusRevisi == -1) {
        return;
    }
    if (statusRevisi == 0 || batasRevisi < 0) {
        printf("ERROR: Batas revisi tidak boleh negatif.\n");
        return;
    }

    int biayaDasar = 0;
    printf("Biaya Dasar (Rp): ");
    int statusBiaya = bacaInt(&biayaDasar);
    if (statusBiaya == -1) {
        return;
    }
    if (statusBiaya == 0 || biayaDasar < 0) {
        printf("ERROR: Biaya dasar tidak boleh negatif.\n");
        return;
    }

    int aktif = hitungProyekAktif(daftarProyek, *jumlahProyek);
    if (aktif >= 3) {
        printf("PERINGATAN OVERLOAD: Saat ini terdapat %d proyek editing belum selesai.\n", aktif);
        printf("Tetap simpan proyek baru? (Y/T): ");
        int konfirmasiOverload = bacaKonfirmasi();
        if (konfirmasiOverload == -1) {
            return;
        }
        if (konfirmasiOverload != 1) {
            printf("STATUS: DIBATALKAN - Penambahan dibatalkan karena overload.\n");
            return;
        }
    }

    struct Proyek baru;
    baru.idProyek = cariIdBerikutnyaProyek(daftarProyek, *jumlahProyek);
    strcpy(baru.namaKlien, namaKlien);
    strcpy(baru.jenisJob, jenisJob);
    baru.tanggalFoto = tanggalFoto;
    baru.deadline = deadline;
    buatNamaFolder(baru.idProyek, baru.namaKlien, baru.namaFolder);
    baru.kuotaFoto = kuotaFoto;
    baru.batasRevisi = batasRevisi;
    baru.jumlahRevisi = 0;
    baru.statusEditing = 0;
    baru.biayaDasar = biayaDasar;
    baru.biayaTambahan = 0;
    baru.totalDibayar = 0;
    strcpy(baru.linkHasil, "-");
    strcpy(baru.folderSumber, "-");

    daftarProyek[*jumlahProyek] = baru;
    (*jumlahProyek)++;
    simpanProyek(daftarProyek, *jumlahProyek);

    char kodeId[20];
    formatIdProyek(baru.idProyek, kodeId);
    printf(
        "STATUS: BERHASIL - Proyek %s (%s) berhasil disimpan (Folder: %s).\n",
        kodeId,
        baru.namaKlien,
        baru.namaFolder
    );
}

void lihatDaftarJadwal(struct Proyek daftarProyek[], int jumlahProyek) {
    if (jumlahProyek == 0) {
        printf("INFO: Belum ada jadwal proyek tersimpan.\n");
        return;
    }

    struct Proyek salinan[100];
    int jumlahSalinan = jumlahProyek;
    if (jumlahSalinan > 100) {
        jumlahSalinan = 100;
    }
    for (int i = 0; i < jumlahSalinan; i++) {
        salinan[i] = daftarProyek[i];
    }

    for (int i = 0; i < jumlahSalinan - 1; i++) {
        for (int j = 0; j < jumlahSalinan - i - 1; j++) {
            int perluTukar = 0;
            if (salinan[j].tanggalFoto > salinan[j + 1].tanggalFoto) {
                perluTukar = 1;
            } else if (salinan[j].tanggalFoto == salinan[j + 1].tanggalFoto &&
                       salinan[j].idProyek > salinan[j + 1].idProyek) {
                perluTukar = 1;
            }
            if (perluTukar == 1) {
                struct Proyek temp = salinan[j];
                salinan[j] = salinan[j + 1];
                salinan[j + 1] = temp;
            }
        }
    }

    printf("\n[DAFTAR JADWAL PROYEK]\n");
    printf("ID | Nama Klien | Jenis Job | Tgl Foto | Deadline | Kuota | Revisi | Biaya Total | Status | Folder | Folder Sumber\n");
    printf("--------------------------------------------------------------------------------\n");
    for (int i = 0; i < jumlahSalinan; i++) {
        char kodeId[20];
        char teksStatus[30];
        formatIdProyek(salinan[i].idProyek, kodeId);
        namaStatusEditing(salinan[i].statusEditing, teksStatus);
        printf(
            "%s | %s | %s | %d | %d | %d | %d/%d | %d | %s | %s | %s\n",
            kodeId,
            salinan[i].namaKlien,
            salinan[i].jenisJob,
            salinan[i].tanggalFoto,
            salinan[i].deadline,
            salinan[i].kuotaFoto,
            salinan[i].jumlahRevisi,
            salinan[i].batasRevisi,
            hitungTotalTagihan(salinan[i]),
            teksStatus,
            salinan[i].namaFolder,
            salinan[i].folderSumber
        );
    }
}

void ubahJadwal(struct Proyek daftarProyek[], int jumlahProyek) {
    if (jumlahProyek == 0) {
        printf("INFO: Belum ada jadwal proyek untuk diubah.\n");
        return;
    }

    int idTarget = 0;
    printf("Masukkan ID Proyek (angka, misal 1 untuk JOB-001): ");
    int statusId = bacaInt(&idTarget);
    if (statusId == -1) {
        return;
    }
    if (statusId == 0) {
        printf("ERROR: ID proyek harus berupa angka.\n");
        return;
    }

    int idx = cariProyekById(daftarProyek, jumlahProyek, idTarget);
    if (idx == -1) {
        printf("ERROR: Proyek tidak ditemukan.\n");
        return;
    }

    char kodeId[20];
    formatIdProyek(daftarProyek[idx].idProyek, kodeId);
    printf("\n[DATA PROYEK SAAT INI]\n");
    printf("ID           : %s\n", kodeId);
    printf("Nama Klien   : %s\n", daftarProyek[idx].namaKlien);
    printf("Jenis Job    : %s\n", daftarProyek[idx].jenisJob);
    printf("Tanggal Foto : %d\n", daftarProyek[idx].tanggalFoto);
    printf("Deadline     : %d\n", daftarProyek[idx].deadline);

    int inputTanggal = 0;
    printf("Tanggal Foto Baru (YYYYMMDD, isi 0 untuk tetap): ");
    int statusTanggal = bacaInt(&inputTanggal);
    if (statusTanggal == -1) {
        return;
    }
    if (statusTanggal == 0) {
        printf("ERROR: Tanggal foto baru tidak valid.\n");
        return;
    }

    int tanggalBaru = daftarProyek[idx].tanggalFoto;
    if (inputTanggal != 0) {
        if (validasiTanggal(inputTanggal) == 0) {
            printf("ERROR: Tanggal foto baru tidak valid.\n");
            return;
        }
        if (cekBentrokTanggal(daftarProyek, jumlahProyek, inputTanggal, idTarget) != -1) {
            printf("ERROR: Tanggal baru bentrok dengan proyek lain.\n");
            return;
        }
        tanggalBaru = inputTanggal;
    }

    int inputDeadline = 0;
    printf("Deadline Baru (YYYYMMDD, isi 0 untuk tetap): ");
    int statusDeadline = bacaInt(&inputDeadline);
    if (statusDeadline == -1) {
        return;
    }
    if (statusDeadline == 0) {
        printf("ERROR: Deadline baru tidak valid.\n");
        return;
    }

    int deadlineBaru = daftarProyek[idx].deadline;
    if (inputDeadline != 0) {
        if (validasiTanggal(inputDeadline) == 0) {
            printf("ERROR: Deadline baru tidak valid.\n");
            return;
        }
        deadlineBaru = inputDeadline;
    }

    if (deadlineBaru < tanggalBaru) {
        printf("ERROR: Deadline baru tidak boleh sebelum tanggal foto.\n");
        return;
    }

    char namaBaru[60];
    printf("Nama Klien Baru (kosongkan untuk tetap): ");
    if (bacaTeks(namaBaru, 60) == 0) {
        return;
    }

    char jenisBaru[40];
    printf("Jenis Job Baru (kosongkan untuk tetap): ");
    if (bacaTeks(jenisBaru, 40) == 0) {
        return;
    }

    daftarProyek[idx].tanggalFoto = tanggalBaru;
    daftarProyek[idx].deadline = deadlineBaru;

    if (teksKosongJadwal(namaBaru) == 0) {
        bersihkanPemisah(namaBaru);
        strcpy(daftarProyek[idx].namaKlien, namaBaru);
    }
    if (teksKosongJadwal(jenisBaru) == 0) {
        bersihkanPemisah(jenisBaru);
        strcpy(daftarProyek[idx].jenisJob, jenisBaru);
    }

    buatNamaFolder(daftarProyek[idx].idProyek, daftarProyek[idx].namaKlien, daftarProyek[idx].namaFolder);
    simpanProyek(daftarProyek, jumlahProyek);
    printf("STATUS: BERHASIL - Jadwal %s berhasil diperbarui.\n", kodeId);
}

void hapusJadwal(
    struct Proyek daftarProyek[], int *jumlahProyek,
    struct Foto daftarFoto[], int *jumlahFoto,
    struct Revisi daftarRevisi[], int *jumlahRevisi,
    struct Transaksi daftarTransaksi[], int *jumlahTransaksi
) {
    if (*jumlahProyek == 0) {
        printf("INFO: Belum ada jadwal proyek untuk dihapus.\n");
        return;
    }

    int idTarget = 0;
    printf("Masukkan ID Proyek yang akan dihapus (angka): ");
    int statusId = bacaInt(&idTarget);
    if (statusId == -1) {
        return;
    }
    if (statusId == 0) {
        printf("ERROR: ID proyek harus berupa angka.\n");
        return;
    }

    int idx = cariProyekById(daftarProyek, *jumlahProyek, idTarget);
    if (idx == -1) {
        printf("ERROR: Proyek tidak ditemukan.\n");
        return;
    }

    char kodeId[20];
    formatIdProyek(daftarProyek[idx].idProyek, kodeId);
    printf(
        "Akan menghapus %s - %s (%s, Tgl Foto: %d).\n",
        kodeId,
        daftarProyek[idx].namaKlien,
        daftarProyek[idx].jenisJob,
        daftarProyek[idx].tanggalFoto
    );

    printf("Yakin hapus proyek ini beserta data terkait? (Y/T): ");
    int konfirmasi = bacaKonfirmasi();
    if (konfirmasi == -1) {
        return;
    }
    if (konfirmasi != 1) {
        printf("STATUS: DIBATALKAN - Penghapusan dibatalkan.\n");
        return;
    }

    for (int i = idx; i < *jumlahProyek - 1; i++) {
        daftarProyek[i] = daftarProyek[i + 1];
    }
    (*jumlahProyek)--;

    int idxFoto = 0;
    while (idxFoto < *jumlahFoto) {
        if (daftarFoto[idxFoto].idProyek == idTarget) {
            for (int j = idxFoto; j < *jumlahFoto - 1; j++) {
                daftarFoto[j] = daftarFoto[j + 1];
            }
            (*jumlahFoto)--;
        } else {
            idxFoto++;
        }
    }

    int idxRevisi = 0;
    while (idxRevisi < *jumlahRevisi) {
        if (daftarRevisi[idxRevisi].idProyek == idTarget) {
            for (int j = idxRevisi; j < *jumlahRevisi - 1; j++) {
                daftarRevisi[j] = daftarRevisi[j + 1];
            }
            (*jumlahRevisi)--;
        } else {
            idxRevisi++;
        }
    }

    int idxTransaksi = 0;
    while (idxTransaksi < *jumlahTransaksi) {
        if (daftarTransaksi[idxTransaksi].idProyek == idTarget) {
            for (int j = idxTransaksi; j < *jumlahTransaksi - 1; j++) {
                daftarTransaksi[j] = daftarTransaksi[j + 1];
            }
            (*jumlahTransaksi)--;
        } else {
            idxTransaksi++;
        }
    }

    simpanSemuaData(
        daftarProyek, *jumlahProyek,
        daftarFoto, *jumlahFoto,
        daftarRevisi, *jumlahRevisi,
        daftarTransaksi, *jumlahTransaksi
    );
    printf("STATUS: BERHASIL - Proyek %s berhasil dihapus.\n", kodeId);
}

void menuJadwal(
    struct Proyek daftarProyek[], int *jumlahProyek,
    struct Foto daftarFoto[], int *jumlahFoto,
    struct Revisi daftarRevisi[], int *jumlahRevisi,
    struct Transaksi daftarTransaksi[], int *jumlahTransaksi
) {
    int pilihan = -1;
    do {
        printf("\n--- MENU 2: JADWAL & BOOKING JOB ---\n");
        printf("1. Tambah Jadwal / Job Baru\n");
        printf("2. Lihat Daftar Jadwal (Urut Tanggal Terdekat)\n");
        printf("3. Ubah / Reschedule Jadwal\n");
        printf("4. Hapus / Batalkan Jadwal\n");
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
                tambahJadwal(daftarProyek, jumlahProyek);
                break;
            case 2:
                lihatDaftarJadwal(daftarProyek, *jumlahProyek);
                break;
            case 3:
                ubahJadwal(daftarProyek, *jumlahProyek);
                break;
            case 4:
                hapusJadwal(
                    daftarProyek, jumlahProyek,
                    daftarFoto, jumlahFoto,
                    daftarRevisi, jumlahRevisi,
                    daftarTransaksi, jumlahTransaksi
                );
                break;
            case 0:
                break;
            default:
                printf("ERROR: Pilihan tidak valid. Pilih angka 0 sampai 4.\n");
                break;
        }
    } while (pilihan != 0);
}
