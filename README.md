# Platform Manajemen Proyek Fotografer Freelance (Group 9)

Program manajemen proyek fotografer freelance berbasis **bahasa C murni (ISO C99)** dengan arsitektur **Opsi 2 ("Smart C, Dumb UI")**: seluruh logika bisnis, struktur data, *Sorting*, *Searching*, validasi, CRUD, dan *File Processing* dijalankan 100% oleh program C, sementara antarmuka web dihubungkan melalui Thin Bridge Python tanpa dependensi eksternal.

## Anggota Kelompok (Group 9)

| Nama | NIM | Modul & Tanggung Jawab |
|---|---|---|
| I Putu Agus Nanda Pratama | `3002762624` | `src/proyek.h`, `src/penyimpanan.c`, `src/main.c` (Dashboard & Core), `web/` (Thin Bridge & Web UI) |
| Rafi Achmad Alfarezi | `3002857066` | `src/jadwal.c` (Menu 2 — Jadwal & Booking Job) |
| Rio Fernando | `3002760594` | `src/foto.c` (Menu 3 — Manajemen & Sortir File Foto + Salin File Fisik) |
| Michael Tjondro Suharto | `3002799330` | `src/editing.c` & `src/keuangan.c` (Menu 4 — Editing & Revisi, Menu 5 — Pembayaran & Keuangan) |

## Struktur Folder

```text
manajemen-fotografer/
├── src/
│   ├── proyek.h          # Deklarasi struct (termasuk folderSumber, tanggalFile, ukuranKB) & function prototype
│   ├── main.c            # Menu utama, tanggal hari ini, dan Menu 1 (Dashboard)
│   ├── penyimpanan.c     # Helper input aman, kalender, path normalizer, substring search, Binary Search ID, salin file biner, File Processing .txt
│   ├── jadwal.c          # Menu 2: CRUD jadwal, cek bentrok, cek overload, Bubble Sort tanggal
│   ├── foto.c            # Menu 3: Katalog foto (6 mode sort + filter + substring search), Hubungkan Folder & Batch Import, Sortir Otomatis + salin fisik ke <folderSumber>/Selected_Edit/, Binary Search
│   ├── editing.c         # Menu 4: Selection Sort antrean deadline, proteksi pelunasan, revisi berbayar + salin fisik ke <folderSumber>/Revisi/
│   └── keuangan.c        # Menu 5: Filter pembayaran, catat DP/pelunasan, Bubble Sort tunggakan, draf WA, rekap keuangan
├── data/                 # Penyimpanan persisten .txt (proyek, foto, revisi, transaksi, tanggal, hasil_sortir)
├── foto_master/          # Folder master contoh bawaan (fallback jika proyek belum dihubungkan ke folder luar)
├── selected_edit/        # Folder fallback tujuan salinan hasil sortir otomatis
├── revisi_foto/          # Folder fallback tujuan salinan file foto yang direvisi
└── web/
    ├── server.py         # Thin Bridge Python (stdlib + tkinter folder picker + os.scandir + safe preview) yang memanggil program.exe lewat stdin/stdout
    ├── index.html        # Antarmuka web (HTML Vanilla)
    ├── style.css         # Gaya visual Studio Lightbox & Contact Sheet
    └── app.js            # Interaksi UI & pemanggil endpoint bridge (JS Vanilla, 0 sorting di JS)
```

## Cara Compile Program C

Jalankan dari root folder `manajemen-fotografer`:

**Windows (MinGW / GCC):**
```bash
gcc -std=c99 -Wall -Wextra src/*.c -o program.exe
```

**macOS / Linux:**
```bash
gcc -std=c99 -Wall -Wextra src/*.c -o program
```

## Cara Menjalankan

### 1. Mode Terminal CLI (100% C Murni)
```bash
./program.exe
```
*(di macOS/Linux: `./program`)*

### 2. Mode Web UI Interaktif (Terintegrasi dengan `program.exe`)
Pastikan program C sudah di-compile terlebih dahulu, lalu jalankan Thin Bridge Python:
```bash
python web/server.py
```
Buka browser dan kunjungi: **http://127.0.0.1:8080**

Setiap perubahan yang dilakukan di Web UI diproses langsung oleh `program.exe`, disimpan ke file `data/*.txt`, dan otomatis tersinkronisasi saat program dijalankan lewat terminal CLI.
