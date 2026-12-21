<div align="center">

<a href="https://github.com/RafiAlfrz/RotiMkok10ribusihsekaranghaduh">
  <img src="assets/lensadesk-hero.svg" alt="LensaDesk — Platform Manajemen Proyek Fotografer Freelance (Group 9)" width="100%" />
</a>

<br />

<a href="https://github.com/RafiAlfrz/RotiMkok10ribusihsekaranghaduh">
  <img src="https://readme-typing-svg.demolab.com?font=JetBrains+Mono&weight=600&size=16&duration=3200&pause=1100&color=E8A849&center=true&vCenter=true&width=780&height=36&lines=100%25+Logika+Bisnis+di+ISO+C99+(stdio.h+%26+string.h);Bubble+%7C+Selection+%7C+Insertion+Sort+%2B+Binary+Search+Manual;Sinkronisasi+Penuh+Terminal+CLI+%3C-%3E+Studio+Web+UI;Group+9+%7C+COMP6360004+Algorithm+%26+Programming+LEC" alt="LensaDesk Highlights" />
</a>

<!-- Live GitHub Telemetry & Contribution Badges -->
<p>
  <a href="https://github.com/RafiAlfrz/RotiMkok10ribusihsekaranghaduh/graphs/contributors">
    <img src="https://img.shields.io/github/contributors/RafiAlfrz/RotiMkok10ribusihsekaranghaduh?style=for-the-badge&logo=github&logoColor=F8DDA6&labelColor=13252C&color=1B4955" alt="Contributors" />
  </a>
  <a href="https://github.com/RafiAlfrz/RotiMkok10ribusihsekaranghaduh/commits/main">
    <img src="https://img.shields.io/github/commit-activity/t/RafiAlfrz/RotiMkok10ribusihsekaranghaduh?style=for-the-badge&logo=git&logoColor=F8DDA6&label=TOTAL%20COMMITS&labelColor=13252C&color=2F7A5D" alt="Total Commits" />
  </a>
  <a href="https://github.com/RafiAlfrz/RotiMkok10ribusihsekaranghaduh/pulse">
    <img src="https://img.shields.io/github/commit-activity/m/RafiAlfrz/RotiMkok10ribusihsekaranghaduh?style=for-the-badge&logo=github&logoColor=F8DDA6&label=ACTIVITY&labelColor=13252C&color=1B4955" alt="Commit Activity" />
  </a>
  <a href="https://github.com/RafiAlfrz/RotiMkok10ribusihsekaranghaduh/commits/main">
    <img src="https://img.shields.io/github/last-commit/RafiAlfrz/RotiMkok10ribusihsekaranghaduh?style=for-the-badge&logo=clockify&logoColor=F8DDA6&labelColor=13252C&color=E8A849" alt="Last Commit" />
  </a>
  <a href="https://github.com/RafiAlfrz/RotiMkok10ribusihsekaranghaduh/pulls?q=is%3Apr+is%3Aclosed">
    <img src="https://img.shields.io/github/issues-pr-closed/RafiAlfrz/RotiMkok10ribusihsekaranghaduh?style=for-the-badge&logo=git&logoColor=F8DDA6&label=PULL%20REQUESTS&labelColor=13252C&color=1B4955" alt="Pull Requests" />
  </a>
  <a href="https://github.com/RafiAlfrz/RotiMkok10ribusihsekaranghaduh">
    <img src="https://img.shields.io/github/languages/top/RafiAlfrz/RotiMkok10ribusihsekaranghaduh?style=for-the-badge&logo=c&logoColor=white&labelColor=13252C&color=00599C" alt="Top Language" />
  </a>
  <a href="https://github.com/RafiAlfrz/RotiMkok10ribusihsekaranghaduh">
    <img src="https://img.shields.io/github/languages/code-size/RafiAlfrz/RotiMkok10ribusihsekaranghaduh?style=for-the-badge&logo=files&logoColor=F8DDA6&labelColor=13252C&color=4D6268" alt="Code Size" />
  </a>
</p>

<!-- Tech Stack Badges -->
<p>
  <img src="https://img.shields.io/badge/ISO_C99-Pure_Core-00599C?style=flat-square&logo=c&logoColor=white" alt="ISO C99" />
  <img src="https://img.shields.io/badge/Compiler-GCC_C99_(--Wall_--Wextra)-2F7A5D?style=flat-square&logo=gnu&logoColor=white" alt="GCC Clean" />
  <img src="https://img.shields.io/badge/Python_3-Thin_Bridge_(stdlib)-3776AB?style=flat-square&logo=python&logoColor=FFD43B" alt="Python Thin Bridge" />
  <img src="https://img.shields.io/badge/HTML5-Semantic_UI-E34F26?style=flat-square&logo=html5&logoColor=white" alt="HTML5" />
  <img src="https://img.shields.io/badge/CSS3-Studio_Lightbox-1572B6?style=flat-square&logo=css&logoColor=white" alt="CSS3" />
  <img src="https://img.shields.io/badge/JavaScript-Vanilla_(0_Framework)-E8A849?style=flat-square&logo=javascript&logoColor=13252C" alt="Vanilla JS" />
  <img src="https://img.shields.io/badge/Workflow-Feature_Branches_%26_PRs-1B4955?style=flat-square&logo=github&logoColor=F8DDA6" alt="Git Workflow" />
</p>

**Navigasi Cepat:**
[Arsitektur](#arsitektur-smart-c-dumb-ui) ·
[Pratinjau Tampilan](#pratinjau-tampilan-aplikasi) ·
[Fitur & Algoritma](#fitur-utama--pemetaan-algoritma) ·
[Statistik & Model Data](#statistik-repositori--model-data) ·
[Tim & Kontributor](#tim-pengembang--kontributor-group-9) ·
[Struktur Folder](#struktur-folder) ·
[Cara Menjalankan](#cara-compile--menjalankan)

</div>

## Arsitektur "Smart C, Dumb UI"

<div align="center">
  <img src="assets/lensadesk-architecture.svg" alt="Arsitektur Smart C, Dumb UI LensaDesk" width="100%" />
</div>

<br />

| Lapisan | File & Teknologi | Tanggung Jawab & Batasan Ketat |
| :--- | :--- | :--- |
| **Core Engine (100% Logika)** | `src/*.c`, `src/proyek.h` — **ISO C99 Murni** | Mengelola 4 `struct`, CRUD + *array shifting*, validasi bentrok & overload, 3 algoritma *Sorting* manual, 2 algoritma *Searching* manual, salin file biner, dan baca/tulis `data/*.txt`. Berjalan penuh di terminal CLI. |
| **Thin Bridge Server** | `web/server.py` — **Python 3 Stdlib** | Server HTTP lokal (`http.server`) yang meneruskan aksi ke `program.exe` via `stdin`/`stdout`, menyediakan *OS Folder Picker* (`tkinter`), `os.scandir`, serta *thumbnail cache* aman (opsional Pillow). |
| **Studio Web UI** | `web/index.html`, `style.css`, `app.js` — **Vanilla** | Antarmuka bertema *Studio Lightbox & Contact Sheet* dengan 0 framework eksternal dan 0 logika sorting/bisnis di JS — murni lapisan presentasi. |

---

## Pratinjau Tampilan Aplikasi

Klik gambar mana saja untuk membuka pratinjau ukuran penuh. Seluruh data, urutan, indikator deadline, dan output terminal pada tangkapan layar berikut diproses langsung oleh `program.exe` (ISO C99).

<table>
  <tr>
    <td width="50%" align="center">
      <a href="assets/screenshots/01-dashboard.png">
        <img src="assets/screenshots/01-dashboard.png" alt="Menu 01 — Dashboard Studio" width="100%" />
      </a>
      <br />
      <strong>01 · Dashboard Studio</strong><br />
      <sub>Banner overload, 4 kartu KPI, jadwal pemotretan terdekat, dan grafik peringatan deadline.</sub>
    </td>
    <td width="50%" align="center">
      <a href="assets/screenshots/02-jadwal.png">
        <img src="assets/screenshots/02-jadwal.png" alt="Menu 02 — Jadwal & Booking Job" width="100%" />
      </a>
      <br />
      <strong>02 · Jadwal &amp; Booking Job</strong><br />
      <sub>Daftar proyek terurut Bubble Sort, validasi anti-bentrok, reschedule, dan hapus <em>cascade</em>.</sub>
    </td>
  </tr>
  <tr>
    <td width="50%" align="center">
      <a href="assets/screenshots/03-sortir-foto.png">
        <img src="assets/screenshots/03-sortir-foto.png" alt="Menu 03 — Sortir File Foto & Contact Sheet" width="100%" />
      </a>
      <br />
      <strong>03 · Sortir File Foto &amp; Contact Sheet</strong><br />
      <sub>Koneksi folder eksternal, 6 mode sort C, seleksi frame JPG/RAW, dan sortir otomatis + salin fisik.</sub>
    </td>
    <td width="50%" align="center">
      <a href="assets/screenshots/04-editing-revisi.png">
        <img src="assets/screenshots/04-editing-revisi.png" alt="Menu 04 — Progres Editing, Deadline & Revisi" width="100%" />
      </a>
      <br />
      <strong>04 · Editing, Deadline &amp; Revisi</strong><br />
      <sub>Antrean prioritas Selection Sort, stepper tahap editing, proteksi belum lunas, dan riwayat revisi.</sub>
    </td>
  </tr>
  <tr>
    <td width="50%" align="center">
      <a href="assets/screenshots/05-keuangan.png">
        <img src="assets/screenshots/05-keuangan.png" alt="Menu 05 — Pembayaran, Tagihan & Draf WA" width="100%" />
      </a>
      <br />
      <strong>05 · Pembayaran, Tagihan &amp; Draf WA</strong><br />
      <sub>Filter status bayar, daftar tunggakan Bubble Sort descending, draf penagihan WA, dan rekap keuangan.</sub>
    </td>
    <td width="50%" align="center">
      <a href="assets/screenshots/06-engine-c-live.png">
        <img src="assets/screenshots/06-engine-c-live.png" alt="Runtime Inspector — Output Engine C Live" width="100%" />
      </a>
      <br />
      <strong>06 · Output Engine C Live (Runtime Inspector)</strong><br />
      <sub>Bukti real-time pengiriman <code>stdin</code> dan raw <code>stdout</code> 80-kolom dari <code>program.exe</code> di setiap aksi UI.</sub>
    </td>
  </tr>
</table>

---

## Fitur Utama & Pemetaan Algoritma

Seluruh modul dirancang **project-centric** (terhubung melalui kunci relasional `idProyek`, ditampilkan sebagai `JOB-001`, `JOB-002`, dst.).

| Menu | Modul & File | Fitur Unggulan | Algoritma Manual di C |
| :---: | :--- | :--- | :--- |
| **01** | **Dashboard Ringkasan**<br>`src/main.c` | Jadwal terdekat, beban editing aktif (`>= 3` overload), status deadline (`TERLAMBAT`/`MEPET`/`AMAN`), proyek revisi, dan total piutang. | **Bubble Sort** jadwal terdekat, agregasi `long long int` |
| **02** | **Jadwal & Booking Job**<br>`src/jadwal.c` | CRUD proyek lengkap, auto-ID & nama folder otomatis, deteksi bentrok tanggal, peringatan overload, reschedule, dan hapus *cascade*. | **Linear Search** (`cekBentrokTanggal`), **Bubble Sort** tanggal, **Binary Search** (`cariProyekById`), *Array Shifting* |
| **03** | **Manajemen & Sortir Foto**<br>`src/foto.c` | Katalog foto 6 mode sort + filter + pencarian substring, hubungkan folder sumber & batch import, sortir otomatis kode klien (dedup + cek kuota) + salin fisik ke `Selected_Edit/`, dan log `hasil_sortir.txt`. | **Insertion Sort** (kode/nama), **Selection Sort** (tanggal/ukuran), **Binary Search** (`cariFotoBinary`), **Linear Search** substring, `salinFileBiner` |
| **04** | **Editing, Deadline & Revisi**<br>`src/editing.c` | Antrean prioritas deadline, **proteksi pelunasan** sebelum status `Selesai`, revisi gratis/berbayar terhubung ke tagihan, dan salin fisik ke `Revisi/`. | **Selection Sort** deadline, kalkulasi kalender absolut (`selisihHari`), `salinFileBiner` |
| **05** | **Pembayaran & Keuangan**<br>`src/keuangan.c` | Filter status bayar (0–3), catat DP/pelunasan (Transfer/QRIS/Cash) + bukti bayar, daftar tunggakan, generator **Draf Reminder WhatsApp**, dan rekap periode. | **Bubble Sort Descending** (sisa tagihan terbesar), **Linear Search** filter, agregasi `long long int` |
| **06** | **Tanggal Hari Ini**<br>`src/main.c` & `src/penyimpanan.c` | Pengaturan tanggal sesi terkontrol (`YYYYMMDD`, persisten di `data/tanggal.txt`) pengganti `time.h` untuk pengujian deadline yang deterministik. | Validasi kalender kabisat & konversi hari absolut manual |

<details>
<summary><strong>Lihat Peta Kepatuhan Kriteria Tugas Akhir COMP6360004 (72 Fungsi C)</strong></summary>

<br />

| Kriteria Wajib | Bukti Implementasi di Codebase |
| :--- | :--- |
| **Struct & Array of Struct** | 4 `struct` di [`src/proyek.h`](src/proyek.h) (`Proyek`, `Foto`, `Revisi`, `Transaksi`) + array 2D `char daftarKode[][20]` di `parsDaftarKode` |
| **File Processing (`.txt`)** | `muatTanggal`, `simpanTanggal`, `muatProyek`, `simpanProyek`, `muatFoto`, `simpanFoto`, `muatRevisi`, `simpanRevisi`, `muatTransaksi`, `simpanTransaksi` di [`src/penyimpanan.c`](src/penyimpanan.c) + log `hasil_sortir.txt` |
| **Manual Sorting (0 `qsort`)** | **Bubble Sort** (`tampilDashboard`, `lihatDaftarJadwal`, `tagihanTertunggakDanReminder`), **Selection Sort** (`tampilAntreanEditing`, `urutkanKatalogFoto`), **Insertion Sort** (`urutkanFotoByKode`, `urutkanKatalogFoto`) |
| **Manual Searching (0 `bsearch`)** | **Binary Search** (`cariProyekById`, `cariFotoBinary`) & **Linear Search** (`cekBentrokTanggal`, `mengandungSubstringTeks`, filter pembayaran/katalog) |
| **CRUD Lengkap + Shifting** | Create, Read, Update, dan Delete dengan pergeseran elemen array + *cascade delete* di [`src/jadwal.c`](src/jadwal.c) dan [`src/foto.c`](src/foto.c) |
| **Binary File Copy (C Murni)** | `salinFileBiner` memakai `fopen(..., "rb"/"wb")`, `fgetc`/`fputc` di [`src/penyimpanan.c`](src/penyimpanan.c) untuk menyalin file fisik ke `Selected_Edit/` & `Revisi/` |

</details>

---

## Statistik Repositori & Model Data

<div align="center">

<a href="https://github.com/RafiAlfrz/RotiMkok10ribusihsekaranghaduh">
  <img src="https://github-readme-stats.vercel.app/api/pin/?username=RafiAlfrz&repo=RotiMkok10ribusihsekaranghaduh&bg_color=152025&title_color=F8DDA6&icon_color=E8A849&text_color=D4E7ED&border_color=2F515D&border_radius=12" alt="LensaDesk GitHub Repository Card" />
</a>

<p>
  <a href="https://github.com/RafiAlfrz/RotiMkok10ribusihsekaranghaduh/graphs/contributors">Insights: Contributors</a> ·
  <a href="https://github.com/RafiAlfrz/RotiMkok10ribusihsekaranghaduh/graphs/commit-activity">Commit Activity</a> ·
  <a href="https://github.com/RafiAlfrz/RotiMkok10ribusihsekaranghaduh/graphs/code-frequency">Code Frequency</a> ·
  <a href="https://github.com/RafiAlfrz/RotiMkok10ribusihsekaranghaduh/network">Branch Network Graph</a>
</p>

</div>

### Metrik Codebase Aktual

| Metrik | Nilai | Rincian |
| :--- | :---: | :--- |
| **Total Kode Sumber** | **11,849 LOC** | 11 file sumber utama (7 file C99 + 4 file Web/Bridge) |
| **Core Engine ISO C99 (`src/`)** | **3,671 LOC** | 72 fungsi C, 4 `struct`, hanya `#include <stdio.h>` & `#include <string.h>` |
| **Thin Bridge Python (`web/server.py`)** | **1,632 LOC** | HTTP bridge, folder picker OS, auto-scan, dan thumbnail cache |
| **Studio Web UI (`web/`)** | **6,546 LOC** | `app.js` (2,957) · `style.css` (2,759) · `index.html` (830) — 0 framework |
| **Database Persisten (`data/`)** | **5 File `.txt`** | `proyek.txt`, `foto.txt`, `revisi.txt`, `transaksi.txt`, `tanggal.txt` |

```mermaid
pie showData
    title Komposisi Baris Kode LensaDesk (Total 11,849 LOC)
    "ISO C99 Core Engine (src/)" : 3671
    "JavaScript Vanilla UI (app.js)" : 2957
    "CSS Studio Lightbox (style.css)" : 2759
    "Python Thin Bridge (server.py)" : 1632
    "HTML5 Semantic UI (index.html)" : 830
```

### Relasi Data Project-Centric (`src/proyek.h`)

```mermaid
erDiagram
    PROYEK ||--o{ FOTO : "memiliki katalog"
    PROYEK ||--o{ REVISI : "mencatat revisi"
    PROYEK ||--o{ TRANSAKSI : "mencatat pembayaran"

    PROYEK {
        int idProyek PK
        string namaKlien
        string jenisJob
        int tanggalFoto
        int deadline
        int kuotaFoto
        int batasRevisi
        int statusEditing
        int biayaDasar
        int biayaTambahan
        int totalDibayar
        string folderSumber
    }

    FOTO {
        int idFoto PK
        int idProyek FK
        string kodeFoto
        string namaFile
        string format
        int statusFoto
        int tanggalFile
        int ukuranKB
    }

    REVISI {
        int idRevisi PK
        int idProyek FK
        int revisiKe
        int tanggalRevisi
        string kodeFotoRevisi
        int biayaRevisi
    }

    TRANSAKSI {
        int idTransaksi PK
        int idProyek FK
        int tanggalBayar
        int nominal
        string metode
    }
```

---

## Tim Pengembang & Kontributor (Group 9)

<div align="center">

<table>
  <tr>
    <td align="center" width="25%">
      <a href="https://github.com/agusnandaseek">
        <img src="https://github.com/agusnandaseek.png?size=160" width="96" alt="I Putu Agus Nanda Pratama" />
        <br />
        <sub><b>I Putu Agus Nanda Pratama</b></sub>
      </a>
      <br />
      <code>@agusnandaseek</code><br />
      <sub>NIM <code>3002762624</code> · Core &amp; Web Bridge</sub>
    </td>
    <td align="center" width="25%">
      <a href="https://github.com/RafiAlfrz">
        <img src="https://github.com/RafiAlfrz.png?size=160" width="96" alt="Rafi Achmad Alfarezi" />
        <br />
        <sub><b>Rafi Achmad Alfarezi</b></sub>
      </a>
      <br />
      <code>@RafiAlfrz</code><br />
      <sub>NIM <code>3002857066</code> · Jadwal &amp; Booking</sub>
    </td>
    <td align="center" width="25%">
      <a href="https://github.com/SenzuMakanNasi">
        <img src="https://github.com/SenzuMakanNasi.png?size=160" width="96" alt="Rio Fernando" />
        <br />
        <sub><b>Rio Fernando</b></sub>
      </a>
      <br />
      <code>@SenzuMakanNasi</code><br />
      <sub>NIM <code>3002760594</code> · Sortir File Foto</sub>
    </td>
    <td align="center" width="25%">
      <a href="https://github.com/Razoruner">
        <img src="https://github.com/Razoruner.png?size=160" width="96" alt="Michael Tjondro Suharto" />
        <br />
        <sub><b>Michael Tjondro Suharto</b></sub>
      </a>
      <br />
      <code>@Razoruner</code><br />
      <sub>NIM <code>3002799330</code> · Editing &amp; Keuangan</sub>
    </td>
  </tr>
</table>

<sub>Lihat grafik kontribusi lengkap di <a href="https://github.com/RafiAlfrz/RotiMkok10ribusihsekaranghaduh/graphs/contributors">GitHub Insights · Contributors</a>.</sub>

</div>

<br />

| Anggota | NIM | Peran & Branch Fitur | File & Modul yang Dikelola |
| :--- | :---: | :--- | :--- |
| **I Putu Agus Nanda Pratama**<br>[`@agusnandaseek`](https://github.com/agusnandaseek) | `3002762624` | **Tech Lead · Core & Web Bridge**<br>`feature/core-dashboard`<br>`feature/web-bridge-ui` | `src/proyek.h`, `src/penyimpanan.c`, `src/main.c`, `data/*.txt`, `web/*`, `assets/*`, `README.md` |
| **Rafi Achmad Alfarezi**<br>[`@RafiAlfrz`](https://github.com/RafiAlfrz) | `3002857066` | **Repo Owner · Jadwal & Booking**<br>`feature/jadwal-booking` | `src/jadwal.c` (Menu 2 — CRUD jadwal, cek bentrok, overload, Bubble Sort, hapus cascade) |
| **Rio Fernando**<br>[`@SenzuMakanNasi`](https://github.com/SenzuMakanNasi) | `3002760594` | **Manajemen & Sortir Foto**<br>`feature/sortir-foto` | `src/foto.c` (Menu 3 — 6 mode sort, batch import, sortir otomatis + salin fisik, Binary Search) |
| **Michael Tjondro Suharto**<br>[`@Razoruner`](https://github.com/Razoruner) | `3002799330` | **Editing, Revisi & Keuangan**<br>`feature/editing-keuangan` | `src/editing.c`, `src/keuangan.c` (Menu 4 — Selection Sort deadline, proteksi lunas, revisi berbayar; Menu 5 — pembayaran, draf WA, rekap) |

---

## Struktur Folder

<details open>
<summary><strong>Klik untuk buka/tutup pohon direktori lengkap</strong></summary>

```text
manajemen-fotografer/
├── assets/                   # Aset visual Animated SVG & dokumentasi tangkapan layar aplikasi untuk README GitHub
│   ├── screenshots/          # Tangkapan layar 5 modul utama Web UI & Runtime Inspector Output Engine C Live
│   ├── lensadesk-hero.svg
│   ├── lensadesk-architecture.svg
│   └── lensadesk-footer.svg
├── src/                      # 100% Core Engine ISO C99 (3,671 LOC · 72 fungsi · stdio.h & string.h)
│   ├── proyek.h              # Deklarasi 4 struct & seluruh function prototype (125 LOC)
│   ├── main.c                # Menu utama (0–6), tanggal hari ini, dan Menu 1 Dashboard (266 LOC)
│   ├── penyimpanan.c         # Input aman, kalender, path normalizer, substring & Binary Search ID, salinFileBiner, I/O .txt (851 LOC)
│   ├── jadwal.c              # Menu 2: CRUD jadwal, cek bentrok, overload, Bubble Sort, cascade delete (448 LOC)
│   ├── foto.c                # Menu 3: Katalog 6 mode sort, hubungkan folder, sortir fisik Selected_Edit/, Binary Search (1,152 LOC)
│   ├── editing.c             # Menu 4: Selection Sort deadline, proteksi pelunasan, revisi gratis/berbayar + salin fisik (412 LOC)
│   └── keuangan.c            # Menu 5: Filter pembayaran, DP/pelunasan, Bubble Sort tunggakan, draf WA, rekap (417 LOC)
├── data/                     # Penyimpanan persisten .txt (proyek, foto, revisi, transaksi, tanggal, hasil_sortir)
├── foto_master/              # Folder sampel bawaan RAW & JPG (fallback jika proyek belum terhubung ke folder lokal)
├── selected_edit/            # Folder fallback tujuan salinan hasil sortir otomatis
├── revisi_foto/              # Folder fallback tujuan salinan file foto revisi
└── web/                      # Lapisan Thin Bridge & Studio Web UI (0 framework, 0 .sort() bisnis di JS)
    ├── server.py             # Thin Bridge Python: HTTP + subprocess C + folder picker OS + thumbnail cache (1,632 LOC)
    ├── index.html            # Antarmuka web semantik 5 modul (830 LOC)
    ├── style.css             # Gaya visual Studio Lightbox & Contact Sheet (2,759 LOC)
    └── app.js                # Interaksi UI, Contact Sheet, Lightbox, dan Drawer Output Engine C (2,957 LOC)
```

</details>

---

## Cara Compile & Menjalankan

### Prasyarat
- **Compiler C (GCC / MinGW / Clang)** yang mendukung standar **ISO C99** (wajib untuk mode CLI maupun Web UI).
- **Python 3.8+** (khusus jika ingin menjalankan mode **Web UI Interaktif**; *Pillow* opsional untuk mempercepat cache thumbnail foto).

### 1. Compile Program C
Jalankan dari root folder `manajemen-fotografer`:

**Windows (MinGW / GCC):**
```bash
gcc -std=c99 -Wall -Wextra src/*.c -o program.exe
```

**macOS / Linux:**
```bash
gcc -std=c99 -Wall -Wextra src/*.c -o program
```

### 2. Jalankan Aplikasi

#### Mode A — Terminal CLI (100% C Murni)
```bash
# Windows
./program.exe

# macOS / Linux
./program
```

#### Mode B — Web UI Interaktif (Terintegrasi dengan `program.exe`)
Pastikan program C sudah di-compile terlebih dahulu, lalu jalankan Thin Bridge Python:
```bash
python web/server.py
```
Buka browser dan kunjungi: **http://127.0.0.1:8080**

> [!TIP]
> **Pembuktian Sinkronisasi Dua Arah (Web UI ↔ CLI):** Tambahkan proyek atau catat pembayaran lewat Web UI, lalu tutup browser dan jalankan `./program.exe` langsung di terminal — seluruh data langsung terbaca identik karena 100% proses bisnis & penyimpanan `data/*.txt` dieksekusi oleh binary C yang sama.

---

<div align="center">
  <img src="assets/lensadesk-footer.svg" alt="LensaDesk — Group 9" width="100%" />
</div>
