#include "proyek.h"

int bacaTeks(char tujuan[], int ukuran) {
    if (fgets(tujuan, ukuran, stdin) == NULL) {
        tujuan[0] = '\0';
        return 0;
    }

    int panjang = 0;
    int adaNewline = 0;
    while (tujuan[panjang] != '\0') {
        if (tujuan[panjang] == '\n') {
            tujuan[panjang] = '\0';
            adaNewline = 1;
            break;
        }
        panjang++;
    }

    if (panjang > 0 && tujuan[panjang - 1] == '\r') {
        tujuan[panjang - 1] = '\0';
    }

    if (adaNewline == 0) {
        int ch = getc(stdin);
        while (ch != '\n' && ch != EOF) {
            ch = getc(stdin);
        }
    }

    return 1;
}

void bersihkanPemisah(char teks[]) {
    int i = 0;
    while (teks[i] != '\0') {
        if (teks[i] == '|') {
            teks[i] = '/';
        }
        i++;
    }
}

int teksKeInt(char teks[], int *hasil) {
    int i = 0;
    while (teks[i] == ' ' || teks[i] == '\t') {
        i++;
    }
    if (teks[i] == '\0') {
        return 0;
    }

    int tanda = 1;
    if (teks[i] == '-') {
        tanda = -1;
        i++;
    } else if (teks[i] == '+') {
        i++;
    }

    if (teks[i] < '0' || teks[i] > '9') {
        return 0;
    }

    long long int nilai = 0;
    while (teks[i] >= '0' && teks[i] <= '9') {
        nilai = nilai * 10 + (teks[i] - '0');
        if (nilai > 2147483647LL) {
            return 0;
        }
        i++;
    }

    while (teks[i] == ' ' || teks[i] == '\t') {
        i++;
    }

    if (teks[i] != '\0') {
        return 0;
    }

    *hasil = (int)(nilai * tanda);
    return 1;
}

int bacaInt(int *hasil) {
    char baris[64];
    if (bacaTeks(baris, 64) == 0) {
        return -1;
    }
    return teksKeInt(baris, hasil);
}

int bacaKonfirmasi() {
    char baris[32];
    if (bacaTeks(baris, 32) == 0) {
        return -1;
    }
    int i = 0;
    while (baris[i] == ' ' || baris[i] == '\t') {
        i++;
    }
    if (baris[i] == 'Y' || baris[i] == 'y') {
        return 1;
    }
    if (baris[i] == 'T' || baris[i] == 't' || baris[i] == 'N' || baris[i] == 'n') {
        return 0;
    }
    return -2;
}

void ubahKeHurufBesar(char teks[]) {
    int i = 0;
    while (teks[i] != '\0') {
        if (teks[i] >= 'a' && teks[i] <= 'z') {
            teks[i] = teks[i] - 'a' + 'A';
        }
        i++;
    }
}

void normalisasiPath(char path[]) {
    int mulai = 0;
    while (path[mulai] == ' ' || path[mulai] == '\t') {
        mulai++;
    }

    int akhir = (int)strlen(path);
    while (akhir > mulai && (path[akhir - 1] == ' ' || path[akhir - 1] == '\t')) {
        akhir--;
    }

    int pos = 0;
    for (int i = mulai; i < akhir; i++) {
        char c = path[i];
        if (c == '\\') {
            c = '/';
        }
        path[pos] = c;
        pos++;
    }
    path[pos] = '\0';

    while (pos > 1 && path[pos - 1] == '/') {
        if (pos == 3 && path[1] == ':') {
            break;
        }
        pos--;
        path[pos] = '\0';
    }
}

int mengandungSubstringTeks(char teks[], char kataKunci[]) {
    if (kataKunci[0] == '\0') {
        return 1;
    }

    int lenTeks = (int)strlen(teks);
    int lenKunci = (int)strlen(kataKunci);
    if (lenKunci > lenTeks) {
        return 0;
    }

    for (int i = 0; i <= lenTeks - lenKunci; i++) {
        int cocok = 1;
        for (int j = 0; j < lenKunci; j++) {
            char a = teks[i + j];
            char b = kataKunci[j];
            if (a >= 'a' && a <= 'z') {
                a = (char)(a - 'a' + 'A');
            }
            if (b >= 'a' && b <= 'z') {
                b = (char)(b - 'a' + 'A');
            }
            if (a != b) {
                cocok = 0;
                break;
            }
        }
        if (cocok == 1) {
            return 1;
        }
    }

    return 0;
}

void gabungPath(char dasar[], char bagian[], char hasil[], int ukuranHasil) {
    if (ukuranHasil <= 0) {
        return;
    }

    int pos = 0;
    int i = 0;
    while (dasar[i] != '\0' && pos < ukuranHasil - 1) {
        hasil[pos] = dasar[i];
        pos++;
        i++;
    }

    if (pos > 0 && hasil[pos - 1] != '/' && pos < ukuranHasil - 1) {
        hasil[pos] = '/';
        pos++;
    }

    i = 0;
    while (bagian[i] != '\0' && pos < ukuranHasil - 1) {
        hasil[pos] = bagian[i];
        pos++;
        i++;
    }

    hasil[pos] = '\0';
}

void ambilFolderSumberProyek(struct Proyek p, char hasil[], int ukuranHasil) {
    if (ukuranHasil <= 0) {
        return;
    }

    char sumber[260];
    if (p.folderSumber[0] != '\0' && strcmp(p.folderSumber, "-") != 0) {
        strncpy(sumber, p.folderSumber, 259);
        sumber[259] = '\0';
    } else {
        strcpy(sumber, "foto_master");
    }

    int pos = 0;
    while (sumber[pos] != '\0' && pos < ukuranHasil - 1) {
        hasil[pos] = sumber[pos];
        pos++;
    }
    hasil[pos] = '\0';
}

int ambilField(char baris[], int indeksField, char hasil[], int ukuranHasil) {
    int i = 0;
    int fieldSekarang = 0;

    while (baris[i] != '\0' && fieldSekarang < indeksField) {
        if (baris[i] == '|') {
            fieldSekarang++;
        }
        i++;
    }

    if (fieldSekarang < indeksField) {
        hasil[0] = '\0';
        return 0;
    }

    int pos = 0;
    while (baris[i] != '\0' && baris[i] != '|' && baris[i] != '\n' && baris[i] != '\r') {
        if (pos < ukuranHasil - 1) {
            hasil[pos] = baris[i];
            pos++;
        }
        i++;
    }
    hasil[pos] = '\0';
    return 1;
}

int parsDaftarKode(char input[], char daftarKode[][20], int maksKode, int *jumlahDuplikat) {
    int jumlahUnik = 0;
    *jumlahDuplikat = 0;
    int i = 0;

    while (input[i] != '\0') {
        while (input[i] == ' ' || input[i] == ',' || input[i] == ';' || input[i] == '\t') {
            i++;
        }
        if (input[i] == '\0') {
            break;
        }

        char token[20];
        int pos = 0;
        while (input[i] != '\0' && input[i] != ' ' && input[i] != ',' && input[i] != ';' && input[i] != '\t') {
            if (pos < 19) {
                token[pos] = input[i];
                pos++;
            }
            i++;
        }
        token[pos] = '\0';
        ubahKeHurufBesar(token);

        if (pos > 0) {
            int sudahAda = 0;
            for (int j = 0; j < jumlahUnik; j++) {
                if (strcmp(daftarKode[j], token) == 0) {
                    sudahAda = 1;
                    break;
                }
            }
            if (sudahAda == 1) {
                (*jumlahDuplikat)++;
            } else if (jumlahUnik < maksKode) {
                strcpy(daftarKode[jumlahUnik], token);
                jumlahUnik++;
            }
        }
    }

    return jumlahUnik;
}

int jumlahHariBulan(int tahun, int bulan) {
    if (bulan == 1 || bulan == 3 || bulan == 5 || bulan == 7 || bulan == 8 || bulan == 10 || bulan == 12) {
        return 31;
    }
    if (bulan == 4 || bulan == 6 || bulan == 9 || bulan == 11) {
        return 30;
    }
    if (bulan == 2) {
        if ((tahun % 400 == 0) || (tahun % 4 == 0 && tahun % 100 != 0)) {
            return 29;
        }
        return 28;
    }
    return 0;
}

int validasiTanggal(int tanggal) {
    int tahun = tanggal / 10000;
    int bulan = (tanggal / 100) % 100;
    int hari = tanggal % 100;

    if (tahun < 2000 || tahun > 2099) {
        return 0;
    }
    if (bulan < 1 || bulan > 12) {
        return 0;
    }
    int maksHari = jumlahHariBulan(tahun, bulan);
    if (hari < 1 || hari > maksHari) {
        return 0;
    }
    return 1;
}

int tanggalKeHariAbsolut(int tanggal) {
    int tahun = tanggal / 10000;
    int bulan = (tanggal / 100) % 100;
    int hari = tanggal % 100;
    int totalHari = 0;

    for (int t = 2000; t < tahun; t++) {
        if ((t % 400 == 0) || (t % 4 == 0 && t % 100 != 0)) {
            totalHari += 366;
        } else {
            totalHari += 365;
        }
    }

    for (int b = 1; b < bulan; b++) {
        totalHari += jumlahHariBulan(tahun, b);
    }

    totalHari += hari;
    return totalHari;
}

int selisihHari(int tanggalAwal, int tanggalAkhir) {
    return tanggalKeHariAbsolut(tanggalAkhir) - tanggalKeHariAbsolut(tanggalAwal);
}

void labelDeadline(int sisaHari, char hasil[]) {
    if (sisaHari < 0) {
        strcpy(hasil, "TERLAMBAT");
    } else if (sisaHari <= 3) {
        strcpy(hasil, "MEPET");
    } else {
        strcpy(hasil, "AMAN");
    }
}

void formatIdProyek(int id, char hasil[]) {
    hasil[0] = 'J';
    hasil[1] = 'O';
    hasil[2] = 'B';
    hasil[3] = '-';

    if (id < 0) {
        id = 0;
    }

    if (id < 1000) {
        hasil[4] = (char)('0' + (id / 100) % 10);
        hasil[5] = (char)('0' + (id / 10) % 10);
        hasil[6] = (char)('0' + (id % 10));
        hasil[7] = '\0';
    } else {
        char sementara[16];
        int len = 0;
        int temp = id;
        while (temp > 0 && len < 15) {
            sementara[len] = (char)('0' + (temp % 10));
            temp /= 10;
            len++;
        }
        int pos = 4;
        for (int i = len - 1; i >= 0; i--) {
            hasil[pos] = sementara[i];
            pos++;
        }
        hasil[pos] = '\0';
    }
}

void buatNamaFolder(int id, char namaKlien[], char hasil[]) {
    char kodeId[20];
    formatIdProyek(id, kodeId);
    strcpy(hasil, kodeId);
    strcat(hasil, "_");

    int pos = (int)strlen(hasil);
    int i = 0;
    while (namaKlien[i] != '\0' && pos < 78) {
        char c = namaKlien[i];
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) {
            hasil[pos] = c;
            pos++;
        } else if (c == ' ' || c == '-' || c == '_') {
            if (pos > 0 && hasil[pos - 1] != '_') {
                hasil[pos] = '_';
                pos++;
            }
        }
        i++;
    }
    if (pos > 0 && hasil[pos - 1] == '_') {
        pos--;
    }
    hasil[pos] = '\0';
}

void namaStatusEditing(int status, char hasil[]) {
    if (status == 0) {
        strcpy(hasil, "Belum Diedit");
    } else if (status == 1) {
        strcpy(hasil, "Proses Editing");
    } else if (status == 2) {
        strcpy(hasil, "Preview Klien");
    } else if (status == 3) {
        strcpy(hasil, "Revisi");
    } else if (status == 4) {
        strcpy(hasil, "Selesai");
    } else {
        strcpy(hasil, "Tidak Diketahui");
    }
}

void namaStatusFoto(int status, char hasil[]) {
    if (status == 0) {
        strcpy(hasil, "Master");
    } else if (status == 1) {
        strcpy(hasil, "Selected_Edit");
    } else if (status == 2) {
        strcpy(hasil, "Revisi");
    } else {
        strcpy(hasil, "Master");
    }
}

int hitungTotalTagihan(struct Proyek p) {
    return p.biayaDasar + p.biayaTambahan;
}

int hitungSisaTagihan(struct Proyek p) {
    int sisa = hitungTotalTagihan(p) - p.totalDibayar;
    if (sisa < 0) {
        return 0;
    }
    return sisa;
}

int hitungStatusBayar(struct Proyek p) {
    int total = hitungTotalTagihan(p);
    if (p.totalDibayar >= total) {
        return 2;
    }
    if (p.totalDibayar > 0) {
        return 1;
    }
    return 0;
}

void namaStatusBayar(int status, char hasil[]) {
    if (status == 0) {
        strcpy(hasil, "Belum Bayar");
    } else if (status == 1) {
        strcpy(hasil, "DP/Sebagian");
    } else {
        strcpy(hasil, "Lunas");
    }
}

int hitungProyekAktif(struct Proyek daftarProyek[], int jumlahProyek) {
    int aktif = 0;
    for (int i = 0; i < jumlahProyek; i++) {
        if (daftarProyek[i].statusEditing != 4) {
            aktif++;
        }
    }
    return aktif;
}

int cariProyekById(struct Proyek daftarProyek[], int jumlahProyek, int idTarget) {
    int low = 0;
    int high = jumlahProyek - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (daftarProyek[mid].idProyek == idTarget) {
            return mid;
        } else if (daftarProyek[mid].idProyek < idTarget) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }

    return -1;
}

int cariIdBerikutnyaProyek(struct Proyek daftarProyek[], int jumlahProyek) {
    int maks = 0;
    for (int i = 0; i < jumlahProyek; i++) {
        if (daftarProyek[i].idProyek > maks) {
            maks = daftarProyek[i].idProyek;
        }
    }
    return maks + 1;
}

int cariIdBerikutnyaFoto(struct Foto daftarFoto[], int jumlahFoto) {
    int maks = 0;
    for (int i = 0; i < jumlahFoto; i++) {
        if (daftarFoto[i].idFoto > maks) {
            maks = daftarFoto[i].idFoto;
        }
    }
    return maks + 1;
}

int cariIdBerikutnyaRevisi(struct Revisi daftarRevisi[], int jumlahRevisi) {
    int maks = 0;
    for (int i = 0; i < jumlahRevisi; i++) {
        if (daftarRevisi[i].idRevisi > maks) {
            maks = daftarRevisi[i].idRevisi;
        }
    }
    return maks + 1;
}

int cariIdBerikutnyaTransaksi(struct Transaksi daftarTransaksi[], int jumlahTransaksi) {
    int maks = 0;
    for (int i = 0; i < jumlahTransaksi; i++) {
        if (daftarTransaksi[i].idTransaksi > maks) {
            maks = daftarTransaksi[i].idTransaksi;
        }
    }
    return maks + 1;
}

int salinFileBiner(char sumber[], char tujuan[]) {
    FILE *fpSumber = fopen(sumber, "rb");
    if (fpSumber == NULL) {
        return 0;
    }

    FILE *fpTujuan = fopen(tujuan, "wb");
    if (fpTujuan == NULL) {
        fclose(fpSumber);
        return -1;
    }

    int byteData = getc(fpSumber);
    while (byteData != EOF) {
        putc(byteData, fpTujuan);
        byteData = getc(fpSumber);
    }

    fclose(fpSumber);
    fclose(fpTujuan);
    return 1;
}

int muatTanggal() {
    FILE *fp = fopen("data/tanggal.txt", "r");
    if (fp == NULL) {
        return 20261220;
    }

    int tanggal = 20261220;
    if (fscanf(fp, "%d", &tanggal) != 1 || validasiTanggal(tanggal) == 0) {
        tanggal = 20261220;
    }
    fclose(fp);
    return tanggal;
}

void simpanTanggal(int tanggalHariIni) {
    FILE *fp = fopen("data/tanggal.txt", "w");
    if (fp == NULL) {
        printf("ERROR: Gagal membuka data/tanggal.txt untuk menyimpan.\n");
        return;
    }
    fprintf(fp, "%d\n", tanggalHariIni);
    fclose(fp);
}

int muatProyek(struct Proyek daftarProyek[], int kapasitas) {
    FILE *fp = fopen("data/proyek.txt", "r");
    if (fp == NULL) {
        return 0;
    }

    int jumlah = 0;
    char baris[1024];
    char field[260];

    while (fgets(baris, 1024, fp) != NULL && jumlah < kapasitas) {
        if (baris[0] == '\n' || baris[0] == '\r' || baris[0] == '\0') {
            continue;
        }

        struct Proyek p;
        int ok = 1;

        if (ambilField(baris, 0, field, 260) == 0 || teksKeInt(field, &p.idProyek) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 1, p.namaKlien, 60) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 2, p.jenisJob, 40) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 3, field, 260) == 0 || teksKeInt(field, &p.tanggalFoto) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 4, field, 260) == 0 || teksKeInt(field, &p.deadline) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 5, p.namaFolder, 80) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 6, field, 260) == 0 || teksKeInt(field, &p.kuotaFoto) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 7, field, 260) == 0 || teksKeInt(field, &p.batasRevisi) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 8, field, 260) == 0 || teksKeInt(field, &p.jumlahRevisi) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 9, field, 260) == 0 || teksKeInt(field, &p.statusEditing) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 10, field, 260) == 0 || teksKeInt(field, &p.biayaDasar) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 11, field, 260) == 0 || teksKeInt(field, &p.biayaTambahan) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 12, field, 260) == 0 || teksKeInt(field, &p.totalDibayar) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 13, p.linkHasil, 100) == 0 || p.linkHasil[0] == '\0') {
            strcpy(p.linkHasil, "-");
        }
        if (ambilField(baris, 14, p.folderSumber, 260) == 0 || p.folderSumber[0] == '\0') {
            strcpy(p.folderSumber, "-");
        } else {
            normalisasiPath(p.folderSumber);
        }

        if (ok == 1) {
            daftarProyek[jumlah] = p;
            jumlah++;
        }
    }

    fclose(fp);

    for (int i = 0; i < jumlah - 1; i++) {
        for (int j = 0; j < jumlah - i - 1; j++) {
            if (daftarProyek[j].idProyek > daftarProyek[j + 1].idProyek) {
                struct Proyek temp = daftarProyek[j];
                daftarProyek[j] = daftarProyek[j + 1];
                daftarProyek[j + 1] = temp;
            }
        }
    }

    return jumlah;
}

void simpanProyek(struct Proyek daftarProyek[], int jumlahProyek) {
    FILE *fp = fopen("data/proyek.txt", "w");
    if (fp == NULL) {
        printf("ERROR: Gagal membuka data/proyek.txt untuk menyimpan.\n");
        return;
    }

    for (int i = 0; i < jumlahProyek; i++) {
        char folderSimpan[260];
        if (daftarProyek[i].folderSumber[0] == '\0') {
            strcpy(folderSimpan, "-");
        } else {
            strncpy(folderSimpan, daftarProyek[i].folderSumber, 259);
            folderSimpan[259] = '\0';
        }
        fprintf(
            fp,
            "%d|%s|%s|%d|%d|%s|%d|%d|%d|%d|%d|%d|%d|%s|%s\n",
            daftarProyek[i].idProyek,
            daftarProyek[i].namaKlien,
            daftarProyek[i].jenisJob,
            daftarProyek[i].tanggalFoto,
            daftarProyek[i].deadline,
            daftarProyek[i].namaFolder,
            daftarProyek[i].kuotaFoto,
            daftarProyek[i].batasRevisi,
            daftarProyek[i].jumlahRevisi,
            daftarProyek[i].statusEditing,
            daftarProyek[i].biayaDasar,
            daftarProyek[i].biayaTambahan,
            daftarProyek[i].totalDibayar,
            daftarProyek[i].linkHasil,
            folderSimpan
        );
    }

    fclose(fp);
}

int muatFoto(struct Foto daftarFoto[], int kapasitas) {
    FILE *fp = fopen("data/foto.txt", "r");
    if (fp == NULL) {
        return 0;
    }

    int jumlah = 0;
    char baris[320];
    char field[100];

    while (fgets(baris, 320, fp) != NULL && jumlah < kapasitas) {
        if (baris[0] == '\n' || baris[0] == '\r' || baris[0] == '\0') {
            continue;
        }

        struct Foto f;
        int ok = 1;

        if (ambilField(baris, 0, field, 100) == 0 || teksKeInt(field, &f.idFoto) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 1, field, 100) == 0 || teksKeInt(field, &f.idProyek) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 2, f.kodeFoto, 20) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 3, f.namaFile, 80) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 4, f.format, 10) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 5, field, 100) == 0 || teksKeInt(field, &f.statusFoto) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 6, field, 100) == 0 || teksKeInt(field, &f.tanggalFile) == 0) {
            f.tanggalFile = 0;
        }
        if (ambilField(baris, 7, field, 100) == 0 || teksKeInt(field, &f.ukuranKB) == 0) {
            f.ukuranKB = 0;
        }

        if (ok == 1) {
            daftarFoto[jumlah] = f;
            jumlah++;
        }
    }

    fclose(fp);
    return jumlah;
}

void simpanFoto(struct Foto daftarFoto[], int jumlahFoto) {
    FILE *fp = fopen("data/foto.txt", "w");
    if (fp == NULL) {
        printf("ERROR: Gagal membuka data/foto.txt untuk menyimpan.\n");
        return;
    }

    for (int i = 0; i < jumlahFoto; i++) {
        fprintf(
            fp,
            "%d|%d|%s|%s|%s|%d|%d|%d\n",
            daftarFoto[i].idFoto,
            daftarFoto[i].idProyek,
            daftarFoto[i].kodeFoto,
            daftarFoto[i].namaFile,
            daftarFoto[i].format,
            daftarFoto[i].statusFoto,
            daftarFoto[i].tanggalFile,
            daftarFoto[i].ukuranKB
        );
    }

    fclose(fp);
}

int muatRevisi(struct Revisi daftarRevisi[], int kapasitas) {
    FILE *fp = fopen("data/revisi.txt", "r");
    if (fp == NULL) {
        return 0;
    }

    int jumlah = 0;
    char baris[400];
    char field[140];

    while (fgets(baris, 400, fp) != NULL && jumlah < kapasitas) {
        if (baris[0] == '\n' || baris[0] == '\r' || baris[0] == '\0') {
            continue;
        }

        struct Revisi r;
        int ok = 1;

        if (ambilField(baris, 0, field, 140) == 0 || teksKeInt(field, &r.idRevisi) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 1, field, 140) == 0 || teksKeInt(field, &r.idProyek) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 2, field, 140) == 0 || teksKeInt(field, &r.revisiKe) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 3, field, 140) == 0 || teksKeInt(field, &r.tanggalRevisi) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 4, r.kodeFotoRevisi, 80) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 5, r.catatan, 120) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 6, field, 140) == 0 || teksKeInt(field, &r.biayaRevisi) == 0) {
            ok = 0;
        }

        if (ok == 1) {
            daftarRevisi[jumlah] = r;
            jumlah++;
        }
    }

    fclose(fp);
    return jumlah;
}

void simpanRevisi(struct Revisi daftarRevisi[], int jumlahRevisi) {
    FILE *fp = fopen("data/revisi.txt", "w");
    if (fp == NULL) {
        printf("ERROR: Gagal membuka data/revisi.txt untuk menyimpan.\n");
        return;
    }

    for (int i = 0; i < jumlahRevisi; i++) {
        fprintf(
            fp,
            "%d|%d|%d|%d|%s|%s|%d\n",
            daftarRevisi[i].idRevisi,
            daftarRevisi[i].idProyek,
            daftarRevisi[i].revisiKe,
            daftarRevisi[i].tanggalRevisi,
            daftarRevisi[i].kodeFotoRevisi,
            daftarRevisi[i].catatan,
            daftarRevisi[i].biayaRevisi
        );
    }

    fclose(fp);
}

int muatTransaksi(struct Transaksi daftarTransaksi[], int kapasitas) {
    FILE *fp = fopen("data/transaksi.txt", "r");
    if (fp == NULL) {
        return 0;
    }

    int jumlah = 0;
    char baris[256];
    char field[80];

    while (fgets(baris, 256, fp) != NULL && jumlah < kapasitas) {
        if (baris[0] == '\n' || baris[0] == '\r' || baris[0] == '\0') {
            continue;
        }

        struct Transaksi t;
        int ok = 1;

        if (ambilField(baris, 0, field, 80) == 0 || teksKeInt(field, &t.idTransaksi) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 1, field, 80) == 0 || teksKeInt(field, &t.idProyek) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 2, field, 80) == 0 || teksKeInt(field, &t.tanggalBayar) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 3, field, 80) == 0 || teksKeInt(field, &t.nominal) == 0) {
            ok = 0;
        }
        if (ambilField(baris, 4, t.metode, 20) == 0) {
            ok = 0;
        }

        if (ok == 1) {
            daftarTransaksi[jumlah] = t;
            jumlah++;
        }
    }

    fclose(fp);
    return jumlah;
}

void simpanTransaksi(struct Transaksi daftarTransaksi[], int jumlahTransaksi) {
    FILE *fp = fopen("data/transaksi.txt", "w");
    if (fp == NULL) {
        printf("ERROR: Gagal membuka data/transaksi.txt untuk menyimpan.\n");
        return;
    }

    for (int i = 0; i < jumlahTransaksi; i++) {
        fprintf(
            fp,
            "%d|%d|%d|%d|%s\n",
            daftarTransaksi[i].idTransaksi,
            daftarTransaksi[i].idProyek,
            daftarTransaksi[i].tanggalBayar,
            daftarTransaksi[i].nominal,
            daftarTransaksi[i].metode
        );
    }

    fclose(fp);
}

void simpanSemuaData(
    struct Proyek daftarProyek[], int jumlahProyek,
    struct Foto daftarFoto[], int jumlahFoto,
    struct Revisi daftarRevisi[], int jumlahRevisi,
    struct Transaksi daftarTransaksi[], int jumlahTransaksi
) {
    simpanProyek(daftarProyek, jumlahProyek);
    simpanFoto(daftarFoto, jumlahFoto);
    simpanRevisi(daftarRevisi, jumlahRevisi);
    simpanTransaksi(daftarTransaksi, jumlahTransaksi);
}
