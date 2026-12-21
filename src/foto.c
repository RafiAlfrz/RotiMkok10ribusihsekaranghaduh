#include "proyek.h"

void rapikanSpasiFoto(char teks[]) {
    int mulai = 0;
    while (teks[mulai] == ' ' || teks[mulai] == '\t') {
        mulai++;
    }

    int panjang = (int)strlen(teks);
    while (panjang > mulai && (teks[panjang - 1] == ' ' || teks[panjang - 1] == '\t')) {
        panjang--;
    }

    int pos = 0;
    for (int i = mulai; i < panjang; i++) {
        teks[pos] = teks[i];
        pos++;
    }
    teks[pos] = '\0';
}

void urutkanFotoByKode(struct Foto arr[], int jumlah) {
    for (int i = 1; i < jumlah; i++) {
        struct Foto key = arr[i];
        int j = i - 1;
        while (j >= 0 && strcmp(arr[j].kodeFoto, key.kodeFoto) > 0) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void urutkanKatalogFoto(struct Foto arr[], int jumlah, int modeUrut) {
    if (jumlah <= 1) {
        return;
    }

    if (modeUrut == 1) {
        for (int i = 1; i < jumlah; i++) {
            struct Foto key = arr[i];
            int j = i - 1;
            while (j >= 0) {
                int cmpKode = strcmp(arr[j].kodeFoto, key.kodeFoto);
                if (cmpKode > 0 || (cmpKode == 0 && strcmp(arr[j].namaFile, key.namaFile) > 0)) {
                    arr[j + 1] = arr[j];
                    j--;
                } else {
                    break;
                }
            }
            arr[j + 1] = key;
        }
    } else if (modeUrut == 2) {
        for (int i = 1; i < jumlah; i++) {
            struct Foto key = arr[i];
            int j = i - 1;
            while (j >= 0) {
                int cmpKode = strcmp(arr[j].kodeFoto, key.kodeFoto);
                if (cmpKode < 0 || (cmpKode == 0 && strcmp(arr[j].namaFile, key.namaFile) > 0)) {
                    arr[j + 1] = arr[j];
                    j--;
                } else {
                    break;
                }
            }
            arr[j + 1] = key;
        }
    } else if (modeUrut == 3) {
        for (int i = 0; i < jumlah - 1; i++) {
            int idxTerbaik = i;
            for (int j = i + 1; j < jumlah; j++) {
                if (arr[j].tanggalFile > arr[idxTerbaik].tanggalFile ||
                    (arr[j].tanggalFile == arr[idxTerbaik].tanggalFile &&
                     strcmp(arr[j].kodeFoto, arr[idxTerbaik].kodeFoto) < 0)) {
                    idxTerbaik = j;
                }
            }
            if (idxTerbaik != i) {
                struct Foto temp = arr[i];
                arr[i] = arr[idxTerbaik];
                arr[idxTerbaik] = temp;
            }
        }
    } else if (modeUrut == 4) {
        for (int i = 0; i < jumlah - 1; i++) {
            int idxTerbaik = i;
            for (int j = i + 1; j < jumlah; j++) {
                if (arr[j].tanggalFile < arr[idxTerbaik].tanggalFile ||
                    (arr[j].tanggalFile == arr[idxTerbaik].tanggalFile &&
                     strcmp(arr[j].kodeFoto, arr[idxTerbaik].kodeFoto) < 0)) {
                    idxTerbaik = j;
                }
            }
            if (idxTerbaik != i) {
                struct Foto temp = arr[i];
                arr[i] = arr[idxTerbaik];
                arr[idxTerbaik] = temp;
            }
        }
    } else if (modeUrut == 5) {
        for (int i = 0; i < jumlah - 1; i++) {
            int idxTerbaik = i;
            for (int j = i + 1; j < jumlah; j++) {
                if (arr[j].ukuranKB > arr[idxTerbaik].ukuranKB ||
                    (arr[j].ukuranKB == arr[idxTerbaik].ukuranKB &&
                     strcmp(arr[j].kodeFoto, arr[idxTerbaik].kodeFoto) < 0)) {
                    idxTerbaik = j;
                }
            }
            if (idxTerbaik != i) {
                struct Foto temp = arr[i];
                arr[i] = arr[idxTerbaik];
                arr[idxTerbaik] = temp;
            }
        }
    } else if (modeUrut == 6) {
        for (int i = 1; i < jumlah; i++) {
            struct Foto key = arr[i];
            int j = i - 1;
            while (j >= 0 && strcmp(arr[j].namaFile, key.namaFile) > 0) {
                arr[j + 1] = arr[j];
                j--;
            }
            arr[j + 1] = key;
        }
    }
}

int cariFotoBinary(struct Foto arr[], int jumlah, char kodeTarget[]) {
    int low = 0;
    int high = jumlah - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        int cmp = strcmp(arr[mid].kodeFoto, kodeTarget);
        if (cmp == 0) {
            return mid;
        } else if (cmp < 0) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return -1;
}

int cariIndexFotoAsli(struct Foto daftarFoto[], int jumlahFoto, int idFoto) {
    for (int i = 0; i < jumlahFoto; i++) {
        if (daftarFoto[i].idFoto == idFoto) {
            return i;
        }
    }
    return -1;
}

int tentukanPathTujuanEdit(
    struct Proyek p, char namaFile[],
    char pathUtama[], int ukUtama,
    char pathFallback[], int ukFallback
) {
    gabungPath("selected_edit", namaFile, pathFallback, ukFallback);

    if (p.folderSumber[0] != '\0' &&
        strcmp(p.folderSumber, "-") != 0 &&
        strcmp(p.folderSumber, "foto_master") != 0) {
        char folderEdit[320];
        gabungPath(p.folderSumber, "Selected_Edit", folderEdit, 320);
        gabungPath(folderEdit, namaFile, pathUtama, ukUtama);
        return 1;
    }

    if (ukUtama > 0) {
        int i = 0;
        while (pathFallback[i] != '\0' && i < ukUtama - 1) {
            pathUtama[i] = pathFallback[i];
            i++;
        }
        pathUtama[i] = '\0';
    }
    return 0;
}

void lihatKatalogFoto(
    struct Proyek daftarProyek[], int jumlahProyek,
    struct Foto daftarFoto[], int jumlahFoto
) {
    int idTarget = 0;
    printf("Masukkan ID Proyek (0 untuk semua): ");
    int statusBaca = bacaInt(&idTarget);
    if (statusBaca == -1) {
        return;
    }
    if (statusBaca == 0 || idTarget < 0) {
        printf("ERROR: ID Proyek harus berupa angka 0 atau positif.\n");
        return;
    }

    int idxProyek = -1;
    if (idTarget > 0) {
        idxProyek = cariProyekById(daftarProyek, jumlahProyek, idTarget);
        if (idxProyek == -1) {
            printf("ERROR: Proyek tidak ditemukan.\n");
            return;
        }
    }

    int modeUrut = 1;
    printf("Urutkan (1=Kode A-Z, 2=Kode Z-A, 3=Tanggal Terbaru, 4=Tanggal Terlama, 5=Ukuran Terbesar, 6=Nama A-Z): ");
    int statusUrut = bacaInt(&modeUrut);
    if (statusUrut == -1) {
        return;
    }
    if (statusUrut == 0 || modeUrut < 1 || modeUrut > 6) {
        printf("ERROR: Pilihan urutan tidak valid. Pilih angka 1 sampai 6.\n");
        return;
    }

    int filterFormat = 0;
    printf("Filter Format (0=Semua, 1=RAW, 2=JPG): ");
    int statusFormat = bacaInt(&filterFormat);
    if (statusFormat == -1) {
        return;
    }
    if (statusFormat == 0 || filterFormat < 0 || filterFormat > 2) {
        printf("ERROR: Pilihan filter format tidak valid. Pilih angka 0 sampai 2.\n");
        return;
    }

    int filterStatus = 0;
    printf("Filter Status (0=Semua, 1=Master, 2=Selected_Edit, 3=Revisi): ");
    int statusFilterStatus = bacaInt(&filterStatus);
    if (statusFilterStatus == -1) {
        return;
    }
    if (statusFilterStatus == 0 || filterStatus < 0 || filterStatus > 3) {
        printf("ERROR: Pilihan filter status tidak valid. Pilih angka 0 sampai 3.\n");
        return;
    }

    char kataKunci[60];
    printf("Kata Kunci Cari Kode/Nama (kosongkan untuk semua): ");
    if (bacaTeks(kataKunci, 60) == 0) {
        return;
    }
    rapikanSpasiFoto(kataKunci);

    if (idTarget > 0 && idxProyek != -1) {
        printf("Folder Sumber : %s\n", daftarProyek[idxProyek].folderSumber);
    }

    struct Foto hasil[500];
    int jumlahHasil = 0;
    for (int i = 0; i < jumlahFoto; i++) {
        int cocokProyek = 0;
        if (idTarget == 0 || daftarFoto[i].idProyek == idTarget) {
            cocokProyek = 1;
        }

        int cocokFormat = 0;
        if (filterFormat == 0) {
            cocokFormat = 1;
        } else if (filterFormat == 1 && strcmp(daftarFoto[i].format, "RAW") == 0) {
            cocokFormat = 1;
        } else if (filterFormat == 2 && strcmp(daftarFoto[i].format, "JPG") == 0) {
            cocokFormat = 1;
        }

        int cocokStatus = 0;
        if (filterStatus == 0 || daftarFoto[i].statusFoto == filterStatus - 1) {
            cocokStatus = 1;
        }

        int cocokKata = 0;
        if (kataKunci[0] == '\0' ||
            mengandungSubstringTeks(daftarFoto[i].kodeFoto, kataKunci) == 1 ||
            mengandungSubstringTeks(daftarFoto[i].namaFile, kataKunci) == 1) {
            cocokKata = 1;
        }

        if (cocokProyek == 1 && cocokFormat == 1 && cocokStatus == 1 && cocokKata == 1 && jumlahHasil < 500) {
            hasil[jumlahHasil] = daftarFoto[i];
            jumlahHasil++;
        }
    }

    if (jumlahHasil == 0) {
        printf("INFO: Belum ada file foto yang sesuai filter pada katalog ini.\n");
        return;
    }

    urutkanKatalogFoto(hasil, jumlahHasil, modeUrut);

    printf("\n[KATALOG FILE FOTO]\n");
    printf("ID Foto | ID Proyek | Kode Foto | Nama File | Format | Status | Tanggal | Ukuran (KB)\n");
    printf("--------------------------------------------------------------------------------\n");
    for (int i = 0; i < jumlahHasil; i++) {
        char kodeProyek[20];
        char teksStatus[25];
        formatIdProyek(hasil[i].idProyek, kodeProyek);
        namaStatusFoto(hasil[i].statusFoto, teksStatus);
        printf(
            "%d | %s | %s | %s | %s | %s | %d | %d\n",
            hasil[i].idFoto,
            kodeProyek,
            hasil[i].kodeFoto,
            hasil[i].namaFile,
            hasil[i].format,
            teksStatus,
            hasil[i].tanggalFile,
            hasil[i].ukuranKB
        );
    }
}

void tambahKatalogFoto(
    struct Proyek daftarProyek[], int jumlahProyek,
    struct Foto daftarFoto[], int *jumlahFoto,
    int tanggalHariIni
) {
    if (*jumlahFoto >= 500) {
        printf("ERROR: Kapasitas katalog foto penuh (maksimal 500).\n");
        return;
    }

    int idProyek = 0;
    printf("Masukkan ID Proyek (angka): ");
    int statusBaca = bacaInt(&idProyek);
    if (statusBaca == -1) {
        return;
    }
    if (statusBaca == 0) {
        printf("ERROR: ID Proyek harus berupa angka.\n");
        return;
    }

    if (cariProyekById(daftarProyek, jumlahProyek, idProyek) == -1) {
        printf("ERROR: Proyek tidak ditemukan.\n");
        return;
    }

    char kode[20];
    printf("Kode Foto (misal 0142): ");
    if (bacaTeks(kode, 20) == 0) {
        return;
    }
    bersihkanPemisah(kode);
    rapikanSpasiFoto(kode);
    ubahKeHurufBesar(kode);
    if (kode[0] == '\0') {
        printf("ERROR: Kode foto tidak boleh kosong.\n");
        return;
    }

    char namaFile[80];
    printf("Nama File (misal IMG_0142.JPG): ");
    if (bacaTeks(namaFile, 80) == 0) {
        return;
    }
    bersihkanPemisah(namaFile);
    rapikanSpasiFoto(namaFile);
    if (namaFile[0] == '\0') {
        printf("ERROR: Nama file tidak boleh kosong.\n");
        return;
    }

    char format[10];
    printf("Format File (RAW/JPG): ");
    if (bacaTeks(format, 10) == 0) {
        return;
    }
    bersihkanPemisah(format);
    rapikanSpasiFoto(format);
    ubahKeHurufBesar(format);
    if (strcmp(format, "RAW") != 0 && strcmp(format, "JPG") != 0) {
        printf("ERROR: Format harus RAW atau JPG.\n");
        return;
    }

    for (int i = 0; i < *jumlahFoto; i++) {
        if (daftarFoto[i].idProyek == idProyek &&
            strcmp(daftarFoto[i].kodeFoto, kode) == 0 &&
            strcmp(daftarFoto[i].format, format) == 0) {
            printf("ERROR: Foto dengan kode dan format tersebut sudah ada di proyek ini.\n");
            return;
        }
    }

    int tglFile = 0;
    printf("Tanggal File (YYYYMMDD, isi 0 untuk hari ini): ");
    int statusTgl = bacaInt(&tglFile);
    if (statusTgl == -1) {
        return;
    }
    if (statusTgl == 0) {
        printf("ERROR: Tanggal file harus berupa angka YYYYMMDD atau 0.\n");
        return;
    }
    if (tglFile == 0) {
        tglFile = tanggalHariIni;
    } else if (validasiTanggal(tglFile) == 0) {
        printf("ERROR: Format tanggal file tidak valid (gunakan YYYYMMDD).\n");
        return;
    }

    int ukuranKB = 0;
    printf("Ukuran File dalam KB (isi 0 jika tidak diketahui): ");
    int statusUkuran = bacaInt(&ukuranKB);
    if (statusUkuran == -1) {
        return;
    }
    if (statusUkuran == 0 || ukuranKB < 0) {
        printf("ERROR: Ukuran file harus berupa angka 0 atau positif.\n");
        return;
    }

    struct Foto baru;
    baru.idFoto = cariIdBerikutnyaFoto(daftarFoto, *jumlahFoto);
    baru.idProyek = idProyek;
    strcpy(baru.kodeFoto, kode);
    strcpy(baru.namaFile, namaFile);
    strcpy(baru.format, format);
    baru.statusFoto = 0;
    baru.tanggalFile = tglFile;
    baru.ukuranKB = ukuranKB;

    daftarFoto[*jumlahFoto] = baru;
    (*jumlahFoto)++;
    simpanFoto(daftarFoto, *jumlahFoto);

    char kodeProyek[20];
    formatIdProyek(idProyek, kodeProyek);
    printf(
        "STATUS: BERHASIL - Foto %s (%s, %s) ditambahkan ke %s.\n",
        baru.kodeFoto,
        baru.namaFile,
        baru.format,
        kodeProyek
    );
}

void hapusKatalogFoto(struct Foto daftarFoto[], int *jumlahFoto) {
    int idTarget = 0;
    printf("Masukkan ID Foto yang akan dihapus: ");
    int statusBaca = bacaInt(&idTarget);
    if (statusBaca == -1) {
        return;
    }
    if (statusBaca == 0) {
        printf("ERROR: ID Foto harus berupa angka.\n");
        return;
    }

    int idx = cariIndexFotoAsli(daftarFoto, *jumlahFoto, idTarget);
    if (idx == -1) {
        printf("ERROR: ID Foto tidak ditemukan.\n");
        return;
    }

    printf("Yakin hapus foto %s? (Y/T): ", daftarFoto[idx].namaFile);
    int konfirmasi = bacaKonfirmasi();
    if (konfirmasi == -1) {
        return;
    }
    if (konfirmasi != 1) {
        printf("STATUS: DIBATALKAN - Penghapusan foto dibatalkan.\n");
        return;
    }

    for (int i = idx; i < *jumlahFoto - 1; i++) {
        daftarFoto[i] = daftarFoto[i + 1];
    }
    (*jumlahFoto)--;
    simpanFoto(daftarFoto, *jumlahFoto);
    printf("STATUS: BERHASIL - Foto berhasil dihapus dari katalog.\n");
}

void kelolaKatalogFoto(
    struct Proyek daftarProyek[], int jumlahProyek,
    struct Foto daftarFoto[], int *jumlahFoto,
    int tanggalHariIni
) {
    int aksi = -1;
    do {
        printf("\n--- KELOLA KATALOG FILE FOTO ---\n");
        printf("1. Lihat Katalog Foto\n");
        printf("2. Tambah File Foto ke Katalog\n");
        printf("3. Hapus File Foto dari Katalog\n");
        printf("0. Kembali\n");
        printf("Pilih aksi (0-3): ");

        int statusBaca = bacaInt(&aksi);
        if (statusBaca == -1) {
            break;
        }
        if (statusBaca == 0) {
            printf("ERROR: Input harus berupa angka 0 sampai 3.\n");
            aksi = -1;
            continue;
        }

        switch (aksi) {
            case 1:
                lihatKatalogFoto(daftarProyek, jumlahProyek, daftarFoto, *jumlahFoto);
                break;
            case 2:
                tambahKatalogFoto(daftarProyek, jumlahProyek, daftarFoto, jumlahFoto, tanggalHariIni);
                break;
            case 3:
                hapusKatalogFoto(daftarFoto, jumlahFoto);
                break;
            case 0:
                break;
            default:
                printf("ERROR: Pilihan tidak valid. Pilih angka 0 sampai 3.\n");
                break;
        }
    } while (aksi != 0);
}

void hubungkanFolderDanImpor(
    struct Proyek daftarProyek[], int jumlahProyek,
    struct Foto daftarFoto[], int *jumlahFoto,
    int tanggalHariIni
) {
    int idProyek = 0;
    printf("Masukkan ID Proyek (angka): ");
    int statusBaca = bacaInt(&idProyek);
    if (statusBaca == -1) {
        return;
    }
    if (statusBaca == 0) {
        printf("ERROR: ID Proyek harus berupa angka.\n");
        return;
    }

    int idxProyek = cariProyekById(daftarProyek, jumlahProyek, idProyek);
    if (idxProyek == -1) {
        printf("ERROR: Proyek tidak ditemukan.\n");
        return;
    }

    char folderPath[260];
    printf("Path Folder Sumber Foto (contoh D:/Foto_Wedding): ");
    if (bacaTeks(folderPath, 260) == 0) {
        return;
    }
    bersihkanPemisah(folderPath);
    rapikanSpasiFoto(folderPath);
    normalisasiPath(folderPath);
    rapikanSpasiFoto(folderPath);
    if (folderPath[0] == '\0') {
        printf("ERROR: Path folder sumber tidak boleh kosong.\n");
        return;
    }

    printf("Ganti katalog foto lama pada proyek ini? (Y/T): ");
    int gantiLama = bacaKonfirmasi();
    if (gantiLama == -1) {
        return;
    }
    if (gantiLama == 1) {
        int tulis = 0;
        for (int i = 0; i < *jumlahFoto; i++) {
            if (daftarFoto[i].idProyek != idProyek) {
                daftarFoto[tulis] = daftarFoto[i];
                tulis++;
            }
        }
        *jumlahFoto = tulis;
    }

    printf("Masukkan daftar file (kode|namaFile|format|tanggal|ukuranKB), ketik SELESAI untuk akhiri:\n");

    int berhasilDitambah = 0;
    int duplikatDilewati = 0;
    int terbatasKapasitas = 0;
    char baris[256];

    while (1) {
        if (bacaTeks(baris, 256) == 0) {
            break;
        }
        rapikanSpasiFoto(baris);
        if (baris[0] == '\0') {
            continue;
        }

        char cekSelesai[256];
        strcpy(cekSelesai, baris);
        ubahKeHurufBesar(cekSelesai);
        if (strcmp(cekSelesai, "SELESAI") == 0) {
            break;
        }

        char kode[20];
        char namaFile[80];
        char format[10];
        if (ambilField(baris, 0, kode, 20) == 0 ||
            ambilField(baris, 1, namaFile, 80) == 0 ||
            ambilField(baris, 2, format, 10) == 0) {
            continue;
        }

        bersihkanPemisah(kode);
        rapikanSpasiFoto(kode);
        ubahKeHurufBesar(kode);

        bersihkanPemisah(namaFile);
        rapikanSpasiFoto(namaFile);

        bersihkanPemisah(format);
        rapikanSpasiFoto(format);
        ubahKeHurufBesar(format);

        if (kode[0] == '\0' || namaFile[0] == '\0') {
            continue;
        }
        if (strcmp(format, "RAW") != 0 && strcmp(format, "JPG") != 0) {
            continue;
        }

        int tglFile = tanggalHariIni;
        char tglStr[20];
        if (ambilField(baris, 3, tglStr, 20) == 1) {
            rapikanSpasiFoto(tglStr);
            int tglTemp = 0;
            if (teksKeInt(tglStr, &tglTemp) == 1 && tglTemp > 0 && validasiTanggal(tglTemp) == 1) {
                tglFile = tglTemp;
            }
        }

        int ukuranKB = 0;
        char kbStr[20];
        if (ambilField(baris, 4, kbStr, 20) == 1) {
            rapikanSpasiFoto(kbStr);
            int kbTemp = 0;
            if (teksKeInt(kbStr, &kbTemp) == 1 && kbTemp >= 0) {
                ukuranKB = kbTemp;
            }
        }

        char namaBaruUpper[80];
        strcpy(namaBaruUpper, namaFile);
        ubahKeHurufBesar(namaBaruUpper);

        int duplikat = 0;
        for (int i = 0; i < *jumlahFoto; i++) {
            if (daftarFoto[i].idProyek == idProyek) {
                char namaAdaUpper[80];
                strcpy(namaAdaUpper, daftarFoto[i].namaFile);
                ubahKeHurufBesar(namaAdaUpper);
                if (strcmp(namaAdaUpper, namaBaruUpper) == 0) {
                    duplikat = 1;
                    break;
                }
            }
        }
        if (duplikat == 1) {
            duplikatDilewati++;
            continue;
        }

        if (*jumlahFoto >= 500) {
            terbatasKapasitas++;
            continue;
        }

        struct Foto baru;
        baru.idFoto = cariIdBerikutnyaFoto(daftarFoto, *jumlahFoto);
        baru.idProyek = idProyek;
        strcpy(baru.kodeFoto, kode);
        strcpy(baru.namaFile, namaFile);
        strcpy(baru.format, format);
        baru.statusFoto = 0;
        baru.tanggalFile = tglFile;
        baru.ukuranKB = ukuranKB;

        daftarFoto[*jumlahFoto] = baru;
        (*jumlahFoto)++;
        berhasilDitambah++;
    }

    strcpy(daftarProyek[idxProyek].folderSumber, folderPath);
    simpanProyek(daftarProyek, jumlahProyek);
    simpanFoto(daftarFoto, *jumlahFoto);

    int totalFotoProyek = 0;
    for (int i = 0; i < *jumlahFoto; i++) {
        if (daftarFoto[i].idProyek == idProyek) {
            totalFotoProyek++;
        }
    }

    char kodeProyek[20];
    formatIdProyek(daftarProyek[idxProyek].idProyek, kodeProyek);

    printf("\n[LAPORAN HUBUNGKAN FOLDER & IMPOR FOTO]\n");
    printf("Proyek             : %s (%s)\n", kodeProyek, daftarProyek[idxProyek].namaKlien);
    printf("Folder Sumber      : %s\n", daftarProyek[idxProyek].folderSumber);
    printf("Foto Ditambahkan   : %d\n", berhasilDitambah);
    printf("Duplikat Dilewati  : %d\n", duplikatDilewati);
    printf("Terbatas Kapasitas : %d\n", terbatasKapasitas);
    printf("Total Foto Proyek  : %d\n", totalFotoProyek);
    printf("STATUS: BERHASIL - Folder sumber terhubung dan katalog foto diperbarui.\n");
}

void sortirFotoOtomatis(
    struct Proyek daftarProyek[], int jumlahProyek,
    struct Foto daftarFoto[], int jumlahFoto,
    int tanggalHariIni
) {
    int idProyek = 0;
    printf("Masukkan ID Proyek (angka): ");
    int statusBaca = bacaInt(&idProyek);
    if (statusBaca == -1) {
        return;
    }
    if (statusBaca == 0) {
        printf("ERROR: ID Proyek harus berupa angka.\n");
        return;
    }

    int idxProyek = cariProyekById(daftarProyek, jumlahProyek, idProyek);
    if (idxProyek == -1) {
        printf("ERROR: Proyek tidak ditemukan.\n");
        return;
    }

    char inputKode[512];
    printf("Daftar Kode Foto Pilihan Klien (pisah koma/spasi, misal 0142, 0155): ");
    if (bacaTeks(inputKode, 512) == 0) {
        return;
    }
    bersihkanPemisah(inputKode);

    char daftarKode[50][20];
    int jumlahDuplikat = 0;
    int jumlahUnik = parsDaftarKode(inputKode, daftarKode, 50, &jumlahDuplikat);
    if (jumlahUnik == 0) {
        printf("ERROR: Daftar kode foto kosong.\n");
        return;
    }

    int pilihanFilter = 0;
    printf("Filter Format (1=RAW, 2=JPG, 3=Semua): ");
    int statusFilter = bacaInt(&pilihanFilter);
    if (statusFilter == -1) {
        return;
    }
    if (statusFilter == 0 || pilihanFilter < 1 || pilihanFilter > 3) {
        printf("ERROR: Pilihan filter tidak valid.\n");
        return;
    }

    char teksFilter[10];
    if (pilihanFilter == 1) {
        strcpy(teksFilter, "RAW");
    } else if (pilihanFilter == 2) {
        strcpy(teksFilter, "JPG");
    } else {
        strcpy(teksFilter, "SEMUA");
    }

    char kodeProyek[20];
    formatIdProyek(daftarProyek[idxProyek].idProyek, kodeProyek);

    if (jumlahUnik > daftarProyek[idxProyek].kuotaFoto) {
        printf(
            "PERINGATAN KUOTA: Diminta %d kode unik, kuota paket %s hanya %d foto.\n",
            jumlahUnik,
            kodeProyek,
            daftarProyek[idxProyek].kuotaFoto
        );
        printf("Tetap lanjutkan sortir? (Y/T): ");
        int konfirmasi = bacaKonfirmasi();
        if (konfirmasi == -1) {
            return;
        }
        if (konfirmasi != 1) {
            printf("STATUS: DIBATALKAN - Sortir dibatalkan karena melebihi kuota.\n");
            return;
        }
    }

    char folderSumber[260];
    ambilFolderSumberProyek(daftarProyek[idxProyek], folderSumber, 260);

    struct Foto fotoProyek[500];
    int jumlahFotoProyek = 0;
    for (int i = 0; i < jumlahFoto; i++) {
        if (daftarFoto[i].idProyek == idProyek && jumlahFotoProyek < 500) {
            fotoProyek[jumlahFotoProyek] = daftarFoto[i];
            jumlahFotoProyek++;
        }
    }

    urutkanFotoByKode(fotoProyek, jumlahFotoProyek);

    char tidakDitemukan[50][20];
    int jumlahTidakDitemukan = 0;
    struct Foto hasilCocok[100];
    int statusSalin[100];
    char tujuanAktual[100][400];
    int jumlahCocok = 0;
    int berhasilSalinFisik = 0;
    int masterBelumAda = 0;
    int gagalTulis = 0;

    for (int k = 0; k < jumlahUnik; k++) {
        int pos = cariFotoBinary(fotoProyek, jumlahFotoProyek, daftarKode[k]);
        if (pos == -1) {
            if (jumlahTidakDitemukan < 50) {
                strcpy(tidakDitemukan[jumlahTidakDitemukan], daftarKode[k]);
                jumlahTidakDitemukan++;
            }
            continue;
        }

        int awal = pos;
        while (awal > 0 && strcmp(fotoProyek[awal - 1].kodeFoto, daftarKode[k]) == 0) {
            awal--;
        }

        int adaCocokKode = 0;
        int p = awal;
        while (p < jumlahFotoProyek && strcmp(fotoProyek[p].kodeFoto, daftarKode[k]) == 0) {
            int sesuaiFormat = 0;
            if (pilihanFilter == 3) {
                sesuaiFormat = 1;
            } else if (pilihanFilter == 1 && strcmp(fotoProyek[p].format, "RAW") == 0) {
                sesuaiFormat = 1;
            } else if (pilihanFilter == 2 && strcmp(fotoProyek[p].format, "JPG") == 0) {
                sesuaiFormat = 1;
            }

            if (sesuaiFormat == 1) {
                adaCocokKode = 1;
                int idxAsli = cariIndexFotoAsli(daftarFoto, jumlahFoto, fotoProyek[p].idFoto);
                if (idxAsli != -1) {
                    daftarFoto[idxAsli].statusFoto = 1;
                }
                fotoProyek[p].statusFoto = 1;

                char pathSumber[400];
                char pathUtama[400];
                char pathFallback[400];
                char pathTujuanAkhir[400];
                gabungPath(folderSumber, fotoProyek[p].namaFile, pathSumber, 400);
                int isExternal = tentukanPathTujuanEdit(
                    daftarProyek[idxProyek],
                    fotoProyek[p].namaFile,
                    pathUtama,
                    400,
                    pathFallback,
                    400
                );

                int resSalin = salinFileBiner(pathSumber, pathUtama);
                if (resSalin == -1 && isExternal == 1) {
                    strcpy(pathTujuanAkhir, pathFallback);
                    resSalin = salinFileBiner(pathSumber, pathTujuanAkhir);
                } else {
                    strcpy(pathTujuanAkhir, pathUtama);
                }

                if (resSalin == 1) {
                    berhasilSalinFisik++;
                } else if (resSalin == 0) {
                    masterBelumAda++;
                } else {
                    gagalTulis++;
                }

                if (jumlahCocok < 100) {
                    hasilCocok[jumlahCocok] = fotoProyek[p];
                    statusSalin[jumlahCocok] = resSalin;
                    strcpy(tujuanAktual[jumlahCocok], pathTujuanAkhir);
                    jumlahCocok++;
                }
            }
            p++;
        }

        if (adaCocokKode == 0 && jumlahTidakDitemukan < 50) {
            strcpy(tidakDitemukan[jumlahTidakDitemukan], daftarKode[k]);
            jumlahTidakDitemukan++;
        }
    }

    simpanFoto(daftarFoto, jumlahFoto);

    char daftarTidakDitemukanCsv[1024];
    if (jumlahTidakDitemukan == 0) {
        strcpy(daftarTidakDitemukanCsv, "-");
    } else {
        daftarTidakDitemukanCsv[0] = '\0';
        for (int i = 0; i < jumlahTidakDitemukan; i++) {
            int panjangSekarang = (int)strlen(daftarTidakDitemukanCsv);
            int panjangTambah = (int)strlen(tidakDitemukan[i]);
            int butuhKoma = (i > 0) ? 1 : 0;
            if (panjangSekarang + butuhKoma + panjangTambah < 1023) {
                if (butuhKoma == 1) {
                    strcat(daftarTidakDitemukanCsv, ",");
                }
                strcat(daftarTidakDitemukanCsv, tidakDitemukan[i]);
            }
        }
    }

    FILE *fp = fopen("data/hasil_sortir.txt", "a");
    if (fp != NULL) {
        fprintf(
            fp,
            "%d|%d|%s|%d|%d|%d|%d|%s\n",
            idProyek,
            tanggalHariIni,
            teksFilter,
            jumlahUnik,
            jumlahDuplikat,
            jumlahCocok,
            berhasilSalinFisik,
            daftarTidakDitemukanCsv
        );
        fclose(fp);
    } else {
        printf("ERROR: Gagal membuka data/hasil_sortir.txt untuk menyimpan riwayat.\n");
    }

    printf("\n[LAPORAN HASIL SORTIR FOTO]\n");
    printf("Proyek               : %s (%s)\n", kodeProyek, daftarProyek[idxProyek].namaKlien);
    printf("Folder Sumber        : %s\n", folderSumber);
    printf("Filter Format        : %s\n", teksFilter);
    printf("Kode Unik Diproses   : %d\n", jumlahUnik);
    printf("Duplikat Dihapus     : %d\n", jumlahDuplikat);
    printf("Kuota Paket          : %d\n", daftarProyek[idxProyek].kuotaFoto);
    printf("Foto Cocok           : %d\n", jumlahCocok);
    printf("File Fisik Tersalin  : %d\n", berhasilSalinFisik);
    printf("Master Belum Ada     : %d\n", masterBelumAda);
    if (gagalTulis > 0) {
        printf("Gagal Tulis          : %d\n", gagalTulis);
    }
    printf("Kode Tidak Ditemukan : %s\n", daftarTidakDitemukanCsv);

    if (jumlahCocok > 0) {
        printf("\n[DAFTAR FOTO TERPILIH]\n");
        printf("ID Foto | Kode Foto | Nama File | Format | Status Salin | Tujuan\n");
        printf("--------------------------------------------------------------------------------\n");
        for (int i = 0; i < jumlahCocok; i++) {
            char teksSalin[40];
            if (statusSalin[i] == 1) {
                strcpy(teksSalin, "Tersalin Fisik");
            } else if (statusSalin[i] == 0) {
                strcpy(teksSalin, "Katalog Saja (Master Belum Ada)");
            } else {
                strcpy(teksSalin, "Gagal Tulis");
            }
            printf(
                "%d | %s | %s | %s | %s | %s\n",
                hasilCocok[i].idFoto,
                hasilCocok[i].kodeFoto,
                hasilCocok[i].namaFile,
                hasilCocok[i].format,
                teksSalin,
                tujuanAktual[i]
            );
        }
    }

    printf("STATUS: BERHASIL - Penyortiran selesai dan riwayat tersimpan di data/hasil_sortir.txt.\n");
}

void cariCepatFoto(
    struct Proyek daftarProyek[], int jumlahProyek,
    struct Foto daftarFoto[], int jumlahFoto
) {
    int idProyek = 0;
    printf("Masukkan ID Proyek (angka): ");
    int statusBaca = bacaInt(&idProyek);
    if (statusBaca == -1) {
        return;
    }
    if (statusBaca == 0) {
        printf("ERROR: ID Proyek harus berupa angka.\n");
        return;
    }

    int idxProyek = cariProyekById(daftarProyek, jumlahProyek, idProyek);
    if (idxProyek == -1) {
        printf("ERROR: Proyek tidak ditemukan.\n");
        return;
    }

    char kodeCari[20];
    printf("Masukkan Kode Foto yang dicari: ");
    if (bacaTeks(kodeCari, 20) == 0) {
        return;
    }
    bersihkanPemisah(kodeCari);
    rapikanSpasiFoto(kodeCari);
    ubahKeHurufBesar(kodeCari);
    if (kodeCari[0] == '\0') {
        printf("ERROR: Kode foto tidak boleh kosong.\n");
        return;
    }

    char folderSumber[260];
    ambilFolderSumberProyek(daftarProyek[idxProyek], folderSumber, 260);

    int isExternal = 0;
    if (daftarProyek[idxProyek].folderSumber[0] != '\0' &&
        strcmp(daftarProyek[idxProyek].folderSumber, "-") != 0 &&
        strcmp(daftarProyek[idxProyek].folderSumber, "foto_master") != 0) {
        isExternal = 1;
    }

    struct Foto fotoProyek[500];
    int jumlahFotoProyek = 0;
    for (int i = 0; i < jumlahFoto; i++) {
        if (daftarFoto[i].idProyek == idProyek && jumlahFotoProyek < 500) {
            fotoProyek[jumlahFotoProyek] = daftarFoto[i];
            jumlahFotoProyek++;
        }
    }

    urutkanFotoByKode(fotoProyek, jumlahFotoProyek);

    char kodeProyek[20];
    formatIdProyek(daftarProyek[idxProyek].idProyek, kodeProyek);

    int pos = cariFotoBinary(fotoProyek, jumlahFotoProyek, kodeCari);
    if (pos == -1) {
        printf("STATUS: TIDAK DITEMUKAN - Kode foto %s tidak terdaftar pada %s.\n", kodeCari, kodeProyek);
        return;
    }

    int awal = pos;
    while (awal > 0 && strcmp(fotoProyek[awal - 1].kodeFoto, kodeCari) == 0) {
        awal--;
    }

    printf("\n[HASIL PENCARIAN FOTO]\n");
    printf("ID Foto | Kode Foto | Nama File | Format | Status | Path Master | Path Tujuan\n");
    printf("--------------------------------------------------------------------------------\n");
    int p = awal;
    while (p < jumlahFotoProyek && strcmp(fotoProyek[p].kodeFoto, kodeCari) == 0) {
        char teksStatus[25];
        char pathMaster[400];
        char pathTujuan[400];
        namaStatusFoto(fotoProyek[p].statusFoto, teksStatus);
        gabungPath(folderSumber, fotoProyek[p].namaFile, pathMaster, 400);
        if (fotoProyek[p].statusFoto == 1) {
            char pathFallback[400];
            tentukanPathTujuanEdit(
                daftarProyek[idxProyek],
                fotoProyek[p].namaFile,
                pathTujuan,
                400,
                pathFallback,
                400
            );
        } else if (fotoProyek[p].statusFoto == 2) {
            if (isExternal == 1) {
                char folderRevisi[320];
                gabungPath(folderSumber, "Revisi", folderRevisi, 320);
                gabungPath(folderRevisi, fotoProyek[p].namaFile, pathTujuan, 400);
            } else {
                gabungPath("revisi_foto", fotoProyek[p].namaFile, pathTujuan, 400);
            }
        } else {
            strcpy(pathTujuan, "-");
        }
        printf(
            "%d | %s | %s | %s | %s | %s | %s\n",
            fotoProyek[p].idFoto,
            fotoProyek[p].kodeFoto,
            fotoProyek[p].namaFile,
            fotoProyek[p].format,
            teksStatus,
            pathMaster,
            pathTujuan
        );
        p++;
    }
}

void ringkasanFotoProyek(
    struct Proyek daftarProyek[], int jumlahProyek,
    struct Foto daftarFoto[], int jumlahFoto
) {
    int idProyek = 0;
    printf("Masukkan ID Proyek (angka): ");
    int statusBaca = bacaInt(&idProyek);
    if (statusBaca == -1) {
        return;
    }
    if (statusBaca == 0) {
        printf("ERROR: ID Proyek harus berupa angka.\n");
        return;
    }

    int idxProyek = cariProyekById(daftarProyek, jumlahProyek, idProyek);
    if (idxProyek == -1) {
        printf("ERROR: Proyek tidak ditemukan.\n");
        return;
    }

    int total = 0;
    int master = 0;
    int selected = 0;
    int revisi = 0;
    int rawCount = 0;
    int jpgCount = 0;

    for (int i = 0; i < jumlahFoto; i++) {
        if (daftarFoto[i].idProyek == idProyek) {
            total++;
            if (daftarFoto[i].statusFoto == 0) {
                master++;
            } else if (daftarFoto[i].statusFoto == 1) {
                selected++;
            } else if (daftarFoto[i].statusFoto == 2) {
                revisi++;
            }

            if (strcmp(daftarFoto[i].format, "RAW") == 0) {
                rawCount++;
            } else if (strcmp(daftarFoto[i].format, "JPG") == 0) {
                jpgCount++;
            }
        }
    }

    char kodeProyek[20];
    formatIdProyek(daftarProyek[idxProyek].idProyek, kodeProyek);

    char folderSumber[260];
    ambilFolderSumberProyek(daftarProyek[idxProyek], folderSumber, 260);

    printf("\n[RINGKASAN FILE FOTO PROYEK]\n");
    printf("Proyek          : %s (%s)\n", kodeProyek, daftarProyek[idxProyek].namaKlien);
    printf("Nama Folder     : %s\n", daftarProyek[idxProyek].namaFolder);
    printf("Folder Sumber   : %s\n", folderSumber);
    printf("Total File Foto : %d\n", total);
    printf("Format RAW      : %d\n", rawCount);
    printf("Format JPG      : %d\n", jpgCount);
    printf("Status Master   : %d\n", master);
    printf("Selected_Edit   : %d / Kuota %d\n", selected, daftarProyek[idxProyek].kuotaFoto);
    printf("Status Revisi   : %d\n", revisi);

    printf("\n[RIWAYAT SORTIR PROYEK]\n");
    FILE *fp = fopen("data/hasil_sortir.txt", "r");
    if (fp == NULL) {
        printf("INFO: Belum ada riwayat penyortiran untuk proyek ini.\n");
        return;
    }

    char baris[1200];
    int jumlahRiwayat = 0;
    while (fgets(baris, 1200, fp) != NULL) {
        if (baris[0] == '\n' || baris[0] == '\r' || baris[0] == '\0') {
            continue;
        }

        char fieldId[32];
        int idBaris = 0;
        if (ambilField(baris, 0, fieldId, 32) == 0 || teksKeInt(fieldId, &idBaris) == 0) {
            continue;
        }

        if (idBaris == idProyek) {
            char fieldTanggal[20];
            char fieldFilter[20];
            char fieldUnik[20];
            char fieldDuplikat[20];
            char fieldCocok[20];
            char fieldTersalin[20];
            char fieldTidakDitemukan[1024];

            int ok = 1;
            if (ambilField(baris, 1, fieldTanggal, 20) == 0) {
                ok = 0;
            }
            if (ambilField(baris, 2, fieldFilter, 20) == 0) {
                ok = 0;
            }
            if (ambilField(baris, 3, fieldUnik, 20) == 0) {
                ok = 0;
            }
            if (ambilField(baris, 4, fieldDuplikat, 20) == 0) {
                ok = 0;
            }
            if (ambilField(baris, 5, fieldCocok, 20) == 0) {
                ok = 0;
            }
            if (ambilField(baris, 6, fieldTersalin, 20) == 0) {
                ok = 0;
            }
            if (ambilField(baris, 7, fieldTidakDitemukan, 1024) == 0) {
                strcpy(fieldTidakDitemukan, "-");
            }

            if (ok == 1) {
                if (jumlahRiwayat == 0) {
                    printf("Tanggal | Filter | Kode Unik | Duplikat | Cocok | Tersalin Fisik | Tidak Ditemukan\n");
                    printf("--------------------------------------------------------------------------------\n");
                }
                printf(
                    "%s | %s | %s | %s | %s | %s | %s\n",
                    fieldTanggal,
                    fieldFilter,
                    fieldUnik,
                    fieldDuplikat,
                    fieldCocok,
                    fieldTersalin,
                    fieldTidakDitemukan
                );
                jumlahRiwayat++;
            }
        }
    }

    fclose(fp);
    if (jumlahRiwayat == 0) {
        printf("INFO: Belum ada riwayat penyortiran untuk proyek ini.\n");
    }
}

void menuFoto(
    struct Proyek daftarProyek[], int jumlahProyek,
    struct Foto daftarFoto[], int *jumlahFoto,
    int tanggalHariIni
) {
    int pilihan = -1;
    do {
        printf("\n--- MENU 3: MANAJEMEN & SORTIR FILE FOTO ---\n");
        printf("1. Kelola Katalog File Foto (Lihat / Tambah / Hapus)\n");
        printf("2. Sortir Otomatis Berdasarkan Daftar Kode Klien (+ Salin File Fisik)\n");
        printf("3. Cari Cepat File Foto (Binary Search)\n");
        printf("4. Ringkasan & Riwayat Sortir Proyek\n");
        printf("5. Hubungkan Folder Sumber & Impor Batch Foto\n");
        printf("0. Kembali ke Menu Utama\n");
        printf("Pilih sub-menu (0-5): ");

        int statusBaca = bacaInt(&pilihan);
        if (statusBaca == -1) {
            break;
        }
        if (statusBaca == 0) {
            printf("ERROR: Input harus berupa angka 0 sampai 5.\n");
            pilihan = -1;
            continue;
        }

        switch (pilihan) {
            case 1:
                kelolaKatalogFoto(daftarProyek, jumlahProyek, daftarFoto, jumlahFoto, tanggalHariIni);
                break;
            case 2:
                sortirFotoOtomatis(daftarProyek, jumlahProyek, daftarFoto, *jumlahFoto, tanggalHariIni);
                break;
            case 3:
                cariCepatFoto(daftarProyek, jumlahProyek, daftarFoto, *jumlahFoto);
                break;
            case 4:
                ringkasanFotoProyek(daftarProyek, jumlahProyek, daftarFoto, *jumlahFoto);
                break;
            case 5:
                hubungkanFolderDanImpor(daftarProyek, jumlahProyek, daftarFoto, jumlahFoto, tanggalHariIni);
                break;
            case 0:
                break;
            default:
                printf("ERROR: Pilihan tidak valid. Pilih angka 0 sampai 5.\n");
                break;
        }
    } while (pilihan != 0);
}
