from datetime import datetime
import hashlib
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import io
import json
import mimetypes
import os
import re
import subprocess
import sys
import threading
from urllib.parse import parse_qs, quote, unquote, urlparse

try:
    from PIL import Image, ImageOps
    HAS_PIL = True
except ImportError:
    HAS_PIL = False

WEB_DIR = os.path.dirname(os.path.abspath(__file__))
ROOT_DIR = os.path.dirname(WEB_DIR)
THUMB_CACHE_DIR = os.path.join(WEB_DIR, ".thumb_cache")
PROGRAM_PATH = os.path.join(ROOT_DIR, "program.exe" if os.name == "nt" else "program")
ALLOWED_FOLDERS = ("foto_master", "selected_edit", "revisi_foto")
JPG_EXTS = (".jpg", ".jpeg", ".png", ".webp", ".bmp")
RAW_EXTS = (".raw", ".cr2", ".cr3", ".nef", ".arw", ".dng", ".orf", ".raf")
PROGRAM_LOCK = threading.Lock()
FOLDER_CACHE_LOCK = threading.Lock()
PROJECT_FOLDER_CACHE = {}

TAG_PATTERN = re.compile(
    r"(STATUS:|ERROR BELUM LUNAS:|ERROR:|PERINGATAN BENTROK:|PERINGATAN OVERLOAD:|PERINGATAN KUOTA REVISI:|PERINGATAN KUOTA:|PERINGATAN[^:]*:|INFO:)"
)

STATIC_FILES = {
    "/": ("index.html", "text/html; charset=utf-8"),
    "/index.html": ("index.html", "text/html; charset=utf-8"),
    "/style.css": ("style.css", "text/css; charset=utf-8"),
    "/app.js": ("app.js", "application/javascript; charset=utf-8"),
}

MEDIA_MIME_MAP = {
    ".jpg": "image/jpeg",
    ".jpeg": "image/jpeg",
    ".png": "image/png",
    ".webp": "image/webp",
    ".gif": "image/gif",
    ".svg": "image/svg+xml",
    ".bmp": "image/bmp",
    ".raw": "application/octet-stream",
    ".cr2": "application/octet-stream",
    ".cr3": "application/octet-stream",
    ".nef": "application/octet-stream",
    ".arw": "application/octet-stream",
    ".dng": "application/octet-stream",
    ".orf": "application/octet-stream",
    ".raf": "application/octet-stream",
}


def clean_line_input(value):
    if value is None:
        return ""
    text = str(value).replace("\r", " ").replace("\n", " ")
    return text.strip()


def get_cached_thumbnail(file_path, max_w=420, max_h=315):
    if not HAS_PIL:
        return None
    try:
        st = os.stat(file_path)
        sig = f"{file_path}|{st.st_mtime_ns}|{st.st_size}|{max_w}x{max_h}"
        digest = hashlib.md5(sig.encode("utf-8")).hexdigest()
        os.makedirs(THUMB_CACHE_DIR, exist_ok=True)
        cache_path = os.path.join(THUMB_CACHE_DIR, f"{digest}.jpg")
        if os.path.isfile(cache_path):
            with open(cache_path, "rb") as f:
                return f.read()
        with Image.open(file_path) as img:
            if getattr(img, "format", "") == "JPEG":
                try:
                    img.draft("RGB", (max_w * 2, max_h * 2))
                except Exception:
                    pass
            img = ImageOps.exif_transpose(img)
            if img.mode not in ("RGB", "L"):
                img = img.convert("RGB")
            elif img.mode == "L":
                img = img.convert("RGB")
            img.thumbnail((max_w, max_h), Image.Resampling.BILINEAR)
            buf = io.BytesIO()
            img.save(buf, format="JPEG", quality=74)
            data = buf.getvalue()
        tmp_path = f"{cache_path}.{threading.get_ident()}.tmp"
        try:
            with open(tmp_path, "wb") as f:
                f.write(data)
            os.replace(tmp_path, cache_path)
        except Exception:
            if os.path.exists(tmp_path):
                try:
                    os.remove(tmp_path)
                except Exception:
                    pass
        return data
    except Exception:
        return None


def run_c_program(lines):
    cleaned = [clean_line_input(item) for item in lines]
    stdin_text = "\n".join(cleaned) + "\n"
    stdin_used = " -> ".join(item if item != "" else "(kosong)" for item in cleaned)
    with PROGRAM_LOCK:
        proc = subprocess.run(
            [PROGRAM_PATH],
            input=stdin_text,
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace",
            cwd=ROOT_DIR,
            timeout=15,
        )
    return proc.stdout, proc.stderr, proc.returncode, stdin_used


def parse_section_table(stdout, section_marker):
    lines = stdout.splitlines()
    start_idx = -1
    for i, line in enumerate(lines):
        if line.strip() == section_marker:
            start_idx = i
            break
    if start_idx == -1:
        return []
    idx = start_idx + 1
    if idx >= len(lines):
        return []
    first = lines[idx].strip()
    if not first or "|" not in first:
        return []
    idx += 1
    if idx < len(lines) and lines[idx].strip().startswith("----"):
        idx += 1
    rows = []
    while idx < len(lines):
        raw = lines[idx]
        stripped = raw.strip()
        if not stripped:
            break
        if stripped.startswith(("===", "[", "---", "STATUS:", "INFO:", "ERROR:", "ERROR ", "PERINGATAN")):
            break
        if "|" not in raw:
            break
        rows.append([cell.strip() for cell in raw.split("|")])
        idx += 1
    return rows


def parse_kv(stdout, section_marker=None):
    lines = stdout.splitlines()
    data = {}
    if section_marker is not None:
        start_idx = -1
        for i, line in enumerate(lines):
            if section_marker in line:
                start_idx = i
                break
        if start_idx == -1:
            return data
        idx = start_idx + 1
        if idx < len(lines) and lines[idx].strip().startswith("==="):
            idx += 1
        while idx < len(lines):
            stripped = lines[idx].strip()
            if not stripped:
                break
            if stripped.startswith(("[", "===", "---", "STATUS:", "INFO:", "ERROR:", "ERROR ", "PERINGATAN")):
                break
            if "|" in stripped:
                break
            match = re.match(r"^([^:]+?)\s*:\s*(.*)$", stripped)
            if match:
                data[match.group(1).strip()] = match.group(2).strip()
            idx += 1
        return data
    for line in lines:
        if "|" in line:
            continue
        stripped = line.strip()
        if not stripped:
            continue
        if stripped.startswith(("[", "===", "---", "STATUS:", "INFO:", "ERROR:", "ERROR ", "PERINGATAN")):
            continue
        if " : " in stripped:
            key, val = stripped.split(":", 1)
            data[key.strip()] = val.strip()
    return data


def extract_id_num(job_code):
    match = re.search(r"(\d+)", str(job_code))
    return int(match.group(1)) if match else 0


def parse_project_id_int(value):
    text = clean_line_input(value)
    if not text:
        return 0
    if text.isdigit():
        return int(text)
    return extract_id_num(text)


def invalidate_folder_cache():
    with FOLDER_CACHE_LOCK:
        PROJECT_FOLDER_CACHE.clear()


def update_folder_cache_from_items(items):
    mapping = {}
    for item in items:
        id_num = item.get("idNum", 0)
        if id_num:
            mapping[int(id_num)] = item.get("folderSumber", "-")
    with FOLDER_CACHE_LOCK:
        PROJECT_FOLDER_CACHE.clear()
        PROJECT_FOLDER_CACHE.update(mapping)


def get_project_folder_map():
    with FOLDER_CACHE_LOCK:
        if PROJECT_FOLDER_CACHE:
            return dict(PROJECT_FOLDER_CACHE)
    result = handle_get_jadwal()
    if result.get("ok"):
        with FOLDER_CACHE_LOCK:
            return dict(PROJECT_FOLDER_CACHE)
    return {}


def resolve_project_dirs(folder_sumber):
    cleaned = clean_line_input(folder_sumber)
    if cleaned and cleaned not in ("-", "foto_master"):
        master_dir = os.path.abspath(cleaned)
        selected_dir = os.path.join(master_dir, "Selected_Edit")
        revisi_dir = os.path.join(master_dir, "Revisi")
        return master_dir, selected_dir, revisi_dir, True
    master_dir = os.path.join(ROOT_DIR, "foto_master")
    selected_dir = os.path.join(ROOT_DIR, "selected_edit")
    revisi_dir = os.path.join(ROOT_DIR, "revisi_foto")
    return master_dir, selected_dir, revisi_dir, False


def get_zone_candidate_dirs(folder_sumber, zone):
    master_dir, selected_dir, revisi_dir, is_external = resolve_project_dirs(folder_sumber)
    if zone == "master":
        if is_external:
            return [master_dir, os.path.join(ROOT_DIR, "foto_master")]
        return [master_dir]
    if zone == "selected":
        if is_external:
            return [selected_dir, os.path.join(ROOT_DIR, "selected_edit")]
        return [selected_dir]
    if zone == "revisi":
        if is_external:
            return [revisi_dir, os.path.join(ROOT_DIR, "revisi_foto")]
        return [revisi_dir]
    return []


def ensure_external_subfolder(id_proyek, subfolder_name):
    id_num = parse_project_id_int(id_proyek)
    if id_num <= 0:
        return
    folder_map = get_project_folder_map()
    folder_sumber = folder_map.get(id_num, "-")
    master_dir, _, _, is_external = resolve_project_dirs(folder_sumber)
    if is_external and os.path.isdir(master_dir):
        try:
            os.makedirs(os.path.join(master_dir, subfolder_name), exist_ok=True)
        except OSError:
            pass


def is_menu_noise(msg):
    return (
        msg.startswith("ERROR: Input harus berupa angka 0 sampai")
        or msg.startswith("ERROR: Pilihan tidak valid. Pilih angka 0 sampai")
    )


def extract_messages(stdout):
    messages = []
    for line in stdout.splitlines():
        match = TAG_PATTERN.search(line)
        if match:
            messages.append(line[match.start():].strip())
    return messages


def find_message_by_prefix(stdout, prefix):
    for msg in extract_messages(stdout):
        if msg.startswith(prefix):
            return msg
    return ""


def extract_status_message(stdout):
    messages = extract_messages(stdout)
    non_menu = [m for m in messages if not is_menu_noise(m)]
    candidates = non_menu if non_menu else messages
    berhasil = [m for m in candidates if m.startswith("STATUS: BERHASIL")]
    if berhasil:
        return True, berhasil[-1]
    errors = [m for m in candidates if m.startswith("ERROR BELUM LUNAS:") or m.startswith("ERROR:")]
    if errors:
        return False, errors[0]
    canceled = [m for m in candidates if m.startswith("STATUS: DIBATALKAN") or m.startswith("STATUS: TIDAK DITEMUKAN")]
    if canceled:
        return False, canceled[-1]
    warnings = [m for m in candidates if m.startswith("PERINGATAN")]
    if warnings:
        return False, warnings[-1]
    infos = [m for m in candidates if m.startswith("INFO:")]
    if infos:
        return False, infos[-1]
    return False, "Tidak ada pesan status dari program C."


def extract_first_error(stdout):
    messages = extract_messages(stdout)
    non_menu = [m for m in messages if not is_menu_noise(m)]
    for msg in non_menu:
        if msg.startswith("ERROR BELUM LUNAS:") or msg.startswith("ERROR:"):
            return msg
    return ""


def extract_draft_wa(stdout):
    start_marker = "--- DRAF PESAN WHATSAPP ---"
    end_marker = "--- AKHIR DRAF WHATSAPP ---"
    lines = stdout.splitlines()
    start_idx = -1
    end_idx = -1
    for i, line in enumerate(lines):
        if start_marker in line and start_idx == -1:
            start_idx = i
        elif end_marker in line and start_idx != -1:
            end_idx = i
            break
    if start_idx == -1 or end_idx == -1:
        return ""
    return "\n".join(lines[start_idx + 1:end_idx])


def normalize_filter_format(value):
    text = clean_line_input(value).upper()
    mapping = {"RAW": "1", "JPG": "2", "SEMUA": "3"}
    return mapping.get(text, clean_line_input(value))


def handle_dashboard():
    stdout, _, _, stdin_used = run_c_program(["1", "0"])
    kv = parse_kv(stdout, "DASHBOARD / RINGKASAN PEKERJAAN")
    summary = {
        "tanggalHariIni": kv.get("Tanggal Hari Ini", ""),
        "totalProyek": kv.get("Total Proyek", ""),
        "proyekAktif": kv.get("Proyek Editing Aktif", ""),
        "statusBeban": kv.get("Status Beban Kerja", ""),
        "terlambat": kv.get("Deadline Terlambat", ""),
        "mepet": kv.get("Deadline Mepet", ""),
        "aman": kv.get("Deadline Aman", ""),
        "proyekRevisi": kv.get("Proyek Tahap Revisi", ""),
        "klienBelumLunas": kv.get("Klien Belum Lunas", ""),
        "totalPiutang": kv.get("Total Piutang", ""),
        "totalMasuk": kv.get("Total Pendapatan Masuk", ""),
    }
    jadwal_rows = parse_section_table(stdout, "[JADWAL PEMOTRETAN TERDEKAT]")
    jadwal_terdekat = [
        {
            "id": r[0],
            "idNum": extract_id_num(r[0]),
            "namaKlien": r[1],
            "jenisJob": r[2],
            "tglFoto": r[3],
            "deadline": r[4],
            "statusEditing": r[5],
        }
        for r in jadwal_rows
        if len(r) >= 6
    ]
    deadline_rows = parse_section_table(stdout, "[PERINGATAN DEADLINE]")
    peringatan_deadline = [
        {
            "id": r[0],
            "idNum": extract_id_num(r[0]),
            "namaKlien": r[1],
            "deadline": r[2],
            "sisaHari": r[3],
            "indikator": r[4],
            "statusEditing": r[5],
        }
        for r in deadline_rows
        if len(r) >= 6
    ]
    revisi_rows = parse_section_table(stdout, "[PROYEK DALAM TAHAP REVISI]")
    daftar_revisi = [
        {
            "id": r[0],
            "idNum": extract_id_num(r[0]),
            "namaKlien": r[1],
            "revisi": r[2],
            "deadline": r[3],
            "sisaTagihan": r[4],
        }
        for r in revisi_rows
        if len(r) >= 5
    ]
    return {
        "ok": True,
        "message": "Dashboard dimuat dari program C",
        "summary": summary,
        "jadwalTerdekat": jadwal_terdekat,
        "peringatanDeadline": peringatan_deadline,
        "daftarRevisi": daftar_revisi,
        "rawOutput": stdout,
        "stdinUsed": stdin_used,
    }


def handle_set_tanggal(body):
    tanggal = body.get("tanggal", "")
    stdout, _, _, stdin_used = run_c_program(["6", tanggal, "0"])
    ok, msg = extract_status_message(stdout)
    return {
        "ok": ok,
        "message": msg,
        "rawOutput": stdout,
        "stdinUsed": stdin_used,
    }


def handle_get_jadwal():
    stdout, _, _, stdin_used = run_c_program(["2", "2", "0", "0"])
    err = extract_first_error(stdout)
    if err:
        return {
            "ok": False,
            "message": err,
            "items": [],
            "rawOutput": stdout,
            "stdinUsed": stdin_used,
        }
    rows = parse_section_table(stdout, "[DAFTAR JADWAL PROYEK]")
    items = [
        {
            "id": r[0],
            "idNum": extract_id_num(r[0]),
            "namaKlien": r[1],
            "jenisJob": r[2],
            "tglFoto": r[3],
            "deadline": r[4],
            "kuota": r[5],
            "revisi": r[6],
            "biayaTotal": r[7],
            "status": r[8],
            "folder": r[9],
            "folderSumber": r[10] if len(r) >= 11 else "-",
        }
        for r in rows
        if len(r) >= 10
    ]
    update_folder_cache_from_items(items)
    info_msg = find_message_by_prefix(stdout, "INFO:")
    return {
        "ok": True,
        "message": info_msg if info_msg else "Daftar jadwal dimuat dari program C",
        "items": items,
        "rawOutput": stdout,
        "stdinUsed": stdin_used,
    }


def handle_post_jadwal(body):
    nama_klien = body.get("namaKlien", "")
    jenis_job = body.get("jenisJob", "")
    tanggal_foto = body.get("tanggalFoto", "")
    deadline = body.get("deadline", "")
    kuota_foto = body.get("kuotaFoto", "")
    batas_revisi = body.get("batasRevisi", "")
    biaya_dasar = body.get("biayaDasar", "")
    konfirmasi_overload = bool(body.get("konfirmasiOverload", False))

    probe_out, _, _, probe_stdin = run_c_program(
        ["2", "1", nama_klien, jenis_job, tanggal_foto, "T", "0", "0"]
    )
    bentrok_msg = find_message_by_prefix(probe_out, "PERINGATAN BENTROK")
    if bentrok_msg:
        return {
            "ok": False,
            "message": bentrok_msg,
            "rawOutput": probe_out,
            "stdinUsed": probe_stdin,
        }
    probe_err = extract_first_error(probe_out)
    if probe_err and not probe_err.startswith("ERROR: Deadline harus valid"):
        return {
            "ok": False,
            "message": probe_err,
            "rawOutput": probe_out,
            "stdinUsed": probe_stdin,
        }

    tail = ["Y", "0", "0"] if konfirmasi_overload else ["0", "0", "0"]
    stdout, _, _, stdin_used = run_c_program(
        [
            "2",
            "1",
            nama_klien,
            jenis_job,
            tanggal_foto,
            deadline,
            kuota_foto,
            batas_revisi,
            biaya_dasar,
        ]
        + tail
    )
    invalidate_folder_cache()
    bentrok_msg = find_message_by_prefix(stdout, "PERINGATAN BENTROK")
    if bentrok_msg:
        return {
            "ok": False,
            "message": bentrok_msg,
            "rawOutput": stdout,
            "stdinUsed": stdin_used,
        }
    overload_msg = find_message_by_prefix(stdout, "PERINGATAN OVERLOAD")
    if overload_msg and "DIBATALKAN" in stdout:
        return {
            "ok": False,
            "needsConfirm": "overload",
            "warning": overload_msg,
            "message": overload_msg,
            "rawOutput": stdout,
            "stdinUsed": stdin_used,
        }
    ok, msg = extract_status_message(stdout)
    return {
        "ok": ok,
        "message": msg,
        "rawOutput": stdout,
        "stdinUsed": stdin_used,
    }


def handle_update_jadwal(body):
    id_proyek = body.get("idProyek", "")
    tanggal_foto = body.get("tanggalFoto") or 0
    deadline = body.get("deadline") or 0
    nama_klien = body.get("namaKlien", "")
    jenis_job = body.get("jenisJob", "")
    stdout, _, _, stdin_used = run_c_program(
        ["2", "3", id_proyek, tanggal_foto, deadline, nama_klien, jenis_job, "0", "0"]
    )
    invalidate_folder_cache()
    ok, msg = extract_status_message(stdout)
    return {
        "ok": ok,
        "message": msg,
        "rawOutput": stdout,
        "stdinUsed": stdin_used,
    }


def handle_delete_jadwal(body):
    id_proyek = body.get("idProyek", "")
    stdout, _, _, stdin_used = run_c_program(["2", "4", id_proyek, "Y", "0", "0"])
    invalidate_folder_cache()
    ok, msg = extract_status_message(stdout)
    return {
        "ok": ok,
        "message": msg,
        "rawOutput": stdout,
        "stdinUsed": stdin_used,
    }


def handle_post_pilih_folder():
    script = (
        "import tkinter as tk; "
        "from tkinter import filedialog; "
        "r = tk.Tk(); "
        "r.withdraw(); "
        "r.attributes('-topmost', True); "
        "p = filedialog.askdirectory(title='Pilih Folder Foto Klien'); "
        "r.destroy(); "
        "print(p if p else '')"
    )
    try:
        proc = subprocess.run(
            [sys.executable, "-c", script],
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace",
            timeout=120,
        )
    except subprocess.TimeoutExpired:
        return {
            "ok": False,
            "canceled": True,
            "path": "",
            "message": "Waktu pemilihan folder melebihi batas waktu.",
            "rawOutput": "",
            "stdinUsed": "(OS Folder Picker)",
        }
    if proc.returncode != 0:
        err_text = (proc.stderr or "").strip()
        return {
            "ok": False,
            "canceled": False,
            "path": "",
            "message": f"Gagal membuka pemilih folder OS: {err_text}" if err_text else "Gagal membuka pemilih folder OS.",
            "rawOutput": err_text,
            "stdinUsed": "(OS Folder Picker)",
        }
    chosen = (proc.stdout or "").strip().replace("\\", "/")
    if not chosen:
        return {
            "ok": True,
            "canceled": True,
            "path": "",
            "message": "Pemilihan folder dibatalkan.",
            "rawOutput": "",
            "stdinUsed": "(OS Folder Picker)",
        }
    return {
        "ok": True,
        "canceled": False,
        "path": chosen,
        "message": "Folder berhasil dipilih.",
        "rawOutput": chosen,
        "stdinUsed": "(OS Folder Picker)",
    }


def handle_post_foto_hubungkan(body):
    id_proyek = clean_line_input(body.get("idProyek", ""))
    folder_path = clean_line_input(body.get("folderPath", ""))
    replace_existing = True if body.get("replaceExisting") is None else bool(body.get("replaceExisting"))

    if not id_proyek:
        return {
            "ok": False,
            "message": "ID Proyek wajib diisi.",
            "laporan": {},
            "scannedCount": 0,
            "rawOutput": "",
            "stdinUsed": "",
        }
    if not folder_path or not os.path.isdir(folder_path):
        return {
            "ok": False,
            "message": "Folder tidak ditemukan di komputer. Periksa kembali path folder.",
            "laporan": {},
            "scannedCount": 0,
            "rawOutput": "",
            "stdinUsed": "",
        }

    abs_folder = os.path.abspath(folder_path)
    norm_folder = abs_folder.replace("\\", "/")
    try:
        os.makedirs(os.path.join(abs_folder, "Selected_Edit"), exist_ok=True)
        os.makedirs(os.path.join(abs_folder, "Revisi"), exist_ok=True)
    except OSError:
        pass

    batch_lines = []
    with os.scandir(abs_folder) as entries:
        for entry in entries:
            try:
                if not entry.is_file():
                    continue
            except OSError:
                continue
            name = entry.name
            if "|" in name or "\n" in name or "\r" in name:
                continue
            ext = os.path.splitext(name)[1].lower()
            if ext in JPG_EXTS:
                fmt = "JPG"
            elif ext in RAW_EXTS:
                fmt = "RAW"
            else:
                continue
            stem = os.path.splitext(name)[0]
            digits = re.findall(r"\d+", stem)
            if digits:
                kode = digits[-1][:16]
            else:
                kode = re.sub(r"[^A-Za-z0-9_-]", "", stem).upper()[:16] or "FOTO"
            try:
                st = entry.stat()
            except OSError:
                continue
            tgl = datetime.fromtimestamp(st.st_mtime).strftime("%Y%m%d")
            kb = max(1, (st.st_size + 1023) // 1024)
            batch_lines.append(f"{kode}|{name}|{fmt}|{tgl}|{kb}")

    stdout, _, _, stdin_used = run_c_program(
        ["3", "5", id_proyek, norm_folder, "Y" if replace_existing else "T"]
        + batch_lines
        + ["SELESAI", "0", "0"]
    )
    invalidate_folder_cache()
    ok, msg = extract_status_message(stdout)
    kv = parse_kv(stdout, "[LAPORAN HUBUNGKAN FOLDER & IMPOR FOTO]")
    laporan = {
        "proyek": kv.get("Proyek", ""),
        "folderSumber": kv.get("Folder Sumber", ""),
        "fotoDitambahkan": kv.get("Foto Ditambahkan", ""),
        "duplikatDilewati": kv.get("Duplikat Dilewati", ""),
        "terbatasKapasitas": kv.get("Terbatas Kapasitas", ""),
        "totalFotoProyek": kv.get("Total Foto Proyek", ""),
    }
    return {
        "ok": ok,
        "message": msg,
        "laporan": laporan,
        "scannedCount": len(batch_lines),
        "rawOutput": stdout,
        "stdinUsed": stdin_used,
    }


def handle_get_foto_katalog(query):
    id_proyek = clean_line_input(query.get("idProyek", ["0"])[0]) or "0"
    sort_mode = clean_line_input(query.get("sort", ["1"])[0]) or "1"
    raw_fmt = clean_line_input(query.get("format", ["0"])[0]) or "0"
    fmt_map = {"SEMUA": "0", "RAW": "1", "JPG": "2"}
    filter_fmt = fmt_map.get(raw_fmt.upper(), raw_fmt)
    filter_status = clean_line_input(query.get("status", ["0"])[0]) or "0"
    q = clean_line_input(query.get("q", [""])[0])

    stdout, _, _, stdin_used = run_c_program(
        ["3", "1", "1", id_proyek, sort_mode, filter_fmt, filter_status, q, "0", "0", "0"]
    )
    err = extract_first_error(stdout)
    if err:
        return {
            "ok": False,
            "message": err,
            "folderSumber": "-",
            "items": [],
            "rawOutput": stdout,
            "stdinUsed": stdin_used,
        }
    folder_match = re.search(r"Folder Sumber\s*:\s*([^\r\n]+)", stdout)
    folder_sumber_stdout = folder_match.group(1).strip() if folder_match else ""
    target_id_num = parse_project_id_int(id_proyek)
    if target_id_num > 0 and folder_sumber_stdout:
        with FOLDER_CACHE_LOCK:
            PROJECT_FOLDER_CACHE[target_id_num] = folder_sumber_stdout
        folder_map = {target_id_num: folder_sumber_stdout}
        top_folder_sumber = folder_sumber_stdout
    else:
        folder_map = get_project_folder_map()
        if target_id_num > 0:
            top_folder_sumber = folder_map.get(target_id_num, "-")
        else:
            top_folder_sumber = "-"

    rows = parse_section_table(stdout, "[KATALOG FILE FOTO]")
    items = []
    for r in rows:
        if len(r) < 6:
            continue
        id_proyek_num = extract_id_num(r[1])
        nama_file = r[3]
        safe_name = os.path.basename(nama_file)
        valid_name = (
            bool(safe_name)
            and safe_name == nama_file
            and safe_name not in (".", "..")
            and "/" not in nama_file
            and "\\" not in nama_file
        )
        if target_id_num > 0 and id_proyek_num == target_id_num and folder_sumber_stdout:
            item_folder = folder_sumber_stdout
        else:
            item_folder = folder_map.get(id_proyek_num, "-")
        encoded_file = quote(nama_file, safe="")
        tgl_val = r[6] if len(r) >= 7 else ""
        kb_val = r[7] if len(r) >= 8 else ""
        ver_tag = quote(f"{tgl_val}_{kb_val}", safe="")
        has_master = valid_name and any(
            os.path.isfile(os.path.join(d, safe_name))
            for d in get_zone_candidate_dirs(item_folder, "master")
        )
        has_selected = valid_name and any(
            os.path.isfile(os.path.join(d, safe_name))
            for d in get_zone_candidate_dirs(item_folder, "selected")
        )
        has_revisi = valid_name and any(
            os.path.isfile(os.path.join(d, safe_name))
            for d in get_zone_candidate_dirs(item_folder, "revisi")
        )
        items.append(
            {
                "idFoto": r[0],
                "idProyek": r[1],
                "idProyekNum": id_proyek_num,
                "kodeFoto": r[2],
                "namaFile": nama_file,
                "format": r[4],
                "status": r[5],
                "tanggalFile": tgl_val,
                "ukuranKB": kb_val,
                "folderSumber": item_folder,
                "hasMaster": has_master,
                "hasSelected": has_selected,
                "hasRevisi": has_revisi,
                "previewMasterUrl": f"/api/foto/preview?idProyek={id_proyek_num}&zone=master&file={encoded_file}&thumb=1&v={ver_tag}",
                "previewSelectedUrl": f"/api/foto/preview?idProyek={id_proyek_num}&zone=selected&file={encoded_file}&thumb=1&v={ver_tag}",
                "previewRevisiUrl": f"/api/foto/preview?idProyek={id_proyek_num}&zone=revisi&file={encoded_file}&thumb=1&v={ver_tag}",
            }
        )
    info_msg = find_message_by_prefix(stdout, "INFO:")
    return {
        "ok": True,
        "message": info_msg if info_msg else "Katalog foto dimuat dari program C",
        "folderSumber": top_folder_sumber,
        "items": items,
        "rawOutput": stdout,
        "stdinUsed": stdin_used,
    }


def handle_post_foto_tambah(body):
    id_proyek = body.get("idProyek", "")
    kode_foto = body.get("kodeFoto", "")
    nama_file = body.get("namaFile", "")
    fmt = body.get("format", "")
    tanggal_file = body.get("tanggalFile") or 0
    ukuran_kb = body.get("ukuranKB") or 0
    stdout, _, _, stdin_used = run_c_program(
        ["3", "1", "2", id_proyek, kode_foto, nama_file, fmt, tanggal_file, ukuran_kb, "0", "0", "0"]
    )
    ok, msg = extract_status_message(stdout)
    return {
        "ok": ok,
        "message": msg,
        "rawOutput": stdout,
        "stdinUsed": stdin_used,
    }


def handle_post_foto_hapus(body):
    id_foto = body.get("idFoto", "")
    stdout, _, _, stdin_used = run_c_program(["3", "1", "3", id_foto, "Y", "0", "0", "0"])
    ok, msg = extract_status_message(stdout)
    return {
        "ok": ok,
        "message": msg,
        "rawOutput": stdout,
        "stdinUsed": stdin_used,
    }


def handle_post_foto_sortir(body):
    id_proyek = body.get("idProyek", "")
    daftar_kode = body.get("daftarKode", "")
    filter_format = normalize_filter_format(body.get("filterFormat", "3"))
    konfirmasi_kuota = bool(body.get("konfirmasiKuota", False))
    ensure_external_subfolder(id_proyek, "Selected_Edit")
    tail = ["Y", "0", "0"] if konfirmasi_kuota else ["0", "0", "0"]
    stdout, _, _, stdin_used = run_c_program(
        ["3", "2", id_proyek, daftar_kode, filter_format] + tail
    )
    kuota_msg = find_message_by_prefix(stdout, "PERINGATAN KUOTA")
    if kuota_msg and "DIBATALKAN" in stdout:
        return {
            "ok": False,
            "needsConfirm": "kuota",
            "warning": kuota_msg,
            "message": kuota_msg,
            "rawOutput": stdout,
            "stdinUsed": stdin_used,
        }
    ok, msg = extract_status_message(stdout)
    kv = parse_kv(stdout, "[LAPORAN HASIL SORTIR FOTO]")
    laporan = {
        "proyek": kv.get("Proyek", ""),
        "folderSumber": kv.get("Folder Sumber", ""),
        "filterFormat": kv.get("Filter Format", ""),
        "kodeUnik": kv.get("Kode Unik Diproses", ""),
        "duplikatDihapus": kv.get("Duplikat Dihapus", ""),
        "kuotaPaket": kv.get("Kuota Paket", ""),
        "fotoCocok": kv.get("Foto Cocok", ""),
        "fileFisikTersalin": kv.get("File Fisik Tersalin", ""),
        "masterBelumAda": kv.get("Master Belum Ada", ""),
        "kodeTidakDitemukan": kv.get("Kode Tidak Ditemukan", ""),
    }
    id_num = parse_project_id_int(id_proyek)
    preview_id = id_num if id_num > 0 else clean_line_input(id_proyek)
    rows = parse_section_table(stdout, "[DAFTAR FOTO TERPILIH]")
    terpilih = [
        {
            "idFoto": r[0],
            "kodeFoto": r[1],
            "namaFile": r[2],
            "format": r[3],
            "statusSalin": r[4],
            "tujuan": r[5],
            "previewUrl": f"/api/foto/preview?idProyek={preview_id}&zone=selected&file={quote(r[2], safe='')}&thumb=1",
        }
        for r in rows
        if len(r) >= 6
    ]
    return {
        "ok": ok,
        "message": msg,
        "laporan": laporan,
        "terpilih": terpilih,
        "rawOutput": stdout,
        "stdinUsed": stdin_used,
    }


def handle_get_foto_cari(query):
    id_proyek = query.get("idProyek", [""])[0]
    kode = query.get("kode", [""])[0]
    stdout, _, _, stdin_used = run_c_program(["3", "3", id_proyek, kode, "0", "0"])
    err = extract_first_error(stdout)
    if err:
        return {
            "ok": False,
            "message": err,
            "items": [],
            "rawOutput": stdout,
            "stdinUsed": stdin_used,
        }
    rows = parse_section_table(stdout, "[HASIL PENCARIAN FOTO]")
    items = [
        {
            "idFoto": r[0],
            "kodeFoto": r[1],
            "namaFile": r[2],
            "format": r[3],
            "status": r[4],
            "pathMaster": r[5],
            "pathTujuan": r[6],
        }
        for r in rows
        if len(r) >= 7
    ]
    not_found = find_message_by_prefix(stdout, "STATUS: TIDAK DITEMUKAN")
    return {
        "ok": True,
        "message": not_found if not_found else "Pencarian foto selesai dari program C",
        "items": items,
        "rawOutput": stdout,
        "stdinUsed": stdin_used,
    }


def handle_get_foto_ringkasan(query):
    id_proyek = query.get("idProyek", [""])[0]
    stdout, _, _, stdin_used = run_c_program(["3", "4", id_proyek, "0", "0"])
    err = extract_first_error(stdout)
    if err:
        return {
            "ok": False,
            "message": err,
            "ringkasan": {},
            "riwayat": [],
            "rawOutput": stdout,
            "stdinUsed": stdin_used,
        }
    kv = parse_kv(stdout, "[RINGKASAN FILE FOTO PROYEK]")
    ringkasan = {
        "proyek": kv.get("Proyek", ""),
        "namaFolder": kv.get("Nama Folder", ""),
        "folderSumber": kv.get("Folder Sumber", "-"),
        "totalFoto": kv.get("Total File Foto", ""),
        "formatRaw": kv.get("Format RAW", ""),
        "formatJpg": kv.get("Format JPG", ""),
        "statusMaster": kv.get("Status Master", ""),
        "selectedEdit": kv.get("Selected_Edit", ""),
        "statusRevisi": kv.get("Status Revisi", ""),
    }
    rows = parse_section_table(stdout, "[RIWAYAT SORTIR PROYEK]")
    riwayat = [
        {
            "tanggal": r[0],
            "filter": r[1],
            "kodeUnik": r[2],
            "duplikat": r[3],
            "cocok": r[4],
            "tersalinFisik": r[5],
            "tidakDitemukan": r[6],
        }
        for r in rows
        if len(r) >= 7
    ]
    info_msg = find_message_by_prefix(stdout, "INFO:")
    return {
        "ok": True,
        "message": info_msg if info_msg else "Ringkasan foto proyek dimuat dari program C",
        "ringkasan": ringkasan,
        "riwayat": riwayat,
        "rawOutput": stdout,
        "stdinUsed": stdin_used,
    }


def handle_get_editing_antrean():
    stdout, _, _, stdin_used = run_c_program(["4", "1", "0", "0"])
    err = extract_first_error(stdout)
    if err:
        return {
            "ok": False,
            "message": err,
            "items": [],
            "rawOutput": stdout,
            "stdinUsed": stdin_used,
        }
    rows = parse_section_table(stdout, "[ANTREAN EDITING & PRIORITAS DEADLINE]")
    items = [
        {
            "id": r[0],
            "idNum": extract_id_num(r[0]),
            "namaKlien": r[1],
            "jenisJob": r[2],
            "deadline": r[3],
            "sisaHari": r[4],
            "indikator": r[5],
            "tahapEditing": r[6],
            "revisi": r[7],
            "statusBayar": r[8],
        }
        for r in rows
        if len(r) >= 9
    ]
    info_msg = find_message_by_prefix(stdout, "INFO:")
    return {
        "ok": True,
        "message": info_msg if info_msg else "Antrean editing dimuat dari program C",
        "items": items,
        "rawOutput": stdout,
        "stdinUsed": stdin_used,
    }


def handle_post_editing_status(body):
    id_proyek = body.get("idProyek", "")
    tahap_baru = body.get("tahapBaru", "")
    link_hasil = body.get("linkHasil", "")
    needs_link = False
    try:
        needs_link = int(tahap_baru) in (2, 4)
    except (ValueError, TypeError):
        needs_link = False
    if needs_link:
        lines = ["4", "2", id_proyek, tahap_baru, link_hasil, "0", "0"]
    else:
        lines = ["4", "2", id_proyek, tahap_baru, "0", "0"]
    stdout, _, _, stdin_used = run_c_program(lines)
    ok, msg = extract_status_message(stdout)
    return {
        "ok": ok,
        "message": msg,
        "rawOutput": stdout,
        "stdinUsed": stdin_used,
    }


def handle_post_editing_revisi(body):
    id_proyek = body.get("idProyek", "")
    konfirmasi_berbayar = bool(body.get("konfirmasiBerbayar", False))
    biaya_revisi = body.get("biayaRevisi", 0)
    kode_foto_revisi = body.get("kodeFotoRevisi", "")
    catatan = body.get("catatan", "")
    deadline_baru = body.get("deadlineBaru", "")

    if not konfirmasi_berbayar:
        probe_out, _, _, probe_stdin = run_c_program(
            ["4", "3", id_proyek, "T", "0", "0", "0", "0"]
        )
        kuota_msg = find_message_by_prefix(probe_out, "PERINGATAN KUOTA REVISI")
        if kuota_msg:
            return {
                "ok": False,
                "needsConfirm": "revisi_berbayar",
                "warning": kuota_msg,
                "message": kuota_msg,
                "rawOutput": probe_out,
                "stdinUsed": probe_stdin,
            }
        probe_err = extract_first_error(probe_out)
        if probe_err and (
            "Proyek tidak ditemukan" in probe_err
            or "ID Proyek tidak valid" in probe_err
            or "Kapasitas riwayat revisi penuh" in probe_err
        ):
            return {
                "ok": False,
                "message": probe_err,
                "rawOutput": probe_out,
                "stdinUsed": probe_stdin,
            }
        ensure_external_subfolder(id_proyek, "Revisi")
        stdout, _, _, stdin_used = run_c_program(
            ["4", "3", id_proyek, kode_foto_revisi, catatan, deadline_baru, "0", "0"]
        )
    else:
        ensure_external_subfolder(id_proyek, "Revisi")
        stdout, _, _, stdin_used = run_c_program(
            ["4", "3", id_proyek, "Y", biaya_revisi, kode_foto_revisi, catatan, deadline_baru, "0", "0"]
        )

    ok, msg = extract_status_message(stdout)
    kv = parse_kv(stdout, "[RINGKASAN REVISI TERCATAT]")
    ringkasan = {}
    if kv:
        ringkasan = {
            "proyek": kv.get("Proyek", ""),
            "revisiKe": kv.get("Revisi Ke", ""),
            "deadlineBaru": kv.get("Deadline Baru", ""),
            "biayaTambahan": kv.get("Biaya Tambahan", ""),
            "fotoDitandai": kv.get("Foto Ditandai Revisi", ""),
            "fileFisikTersalin": kv.get("File Fisik Tersalin", ""),
            "kodeTidakDitemukan": kv.get("Kode Tidak Ditemukan", ""),
        }
    return {
        "ok": ok,
        "message": msg,
        "ringkasan": ringkasan,
        "rawOutput": stdout,
        "stdinUsed": stdin_used,
    }


def handle_get_editing_riwayat(query):
    id_proyek = query.get("idProyek", ["0"])[0]
    stdout, _, _, stdin_used = run_c_program(["4", "4", id_proyek, "0", "0"])
    err = extract_first_error(stdout)
    if err:
        return {
            "ok": False,
            "message": err,
            "items": [],
            "rawOutput": stdout,
            "stdinUsed": stdin_used,
        }
    rows = parse_section_table(stdout, "[RIWAYAT REVISI PROYEK]")
    items = [
        {
            "idRev": r[0],
            "idProyek": r[1],
            "revisiKe": r[2],
            "tanggal": r[3],
            "kodeFoto": r[4],
            "biaya": r[5],
            "catatan": r[6],
        }
        for r in rows
        if len(r) >= 7
    ]
    info_msg = find_message_by_prefix(stdout, "INFO:")
    return {
        "ok": True,
        "message": info_msg if info_msg else "Riwayat revisi dimuat dari program C",
        "items": items,
        "rawOutput": stdout,
        "stdinUsed": stdin_used,
    }


def handle_get_keuangan_status(query):
    filter_val = query.get("filter", ["0"])[0]
    stdout, _, _, stdin_used = run_c_program(["5", "1", filter_val, "0", "0"])
    err = extract_first_error(stdout)
    if err:
        return {
            "ok": False,
            "message": err,
            "items": [],
            "rawOutput": stdout,
            "stdinUsed": stdin_used,
        }
    rows = parse_section_table(stdout, "[STATUS PEMBAYARAN KLIEN]")
    items = [
        {
            "id": r[0],
            "idNum": extract_id_num(r[0]),
            "namaKlien": r[1],
            "jenisJob": r[2],
            "biayaDasar": r[3],
            "biayaRevisi": r[4],
            "totalTagihan": r[5],
            "sudahDibayar": r[6],
            "sisaTagihan": r[7],
            "statusBayar": r[8],
        }
        for r in rows
        if len(r) >= 9
    ]
    info_msg = find_message_by_prefix(stdout, "INFO:")
    return {
        "ok": True,
        "message": info_msg if info_msg else "Status pembayaran dimuat dari program C",
        "items": items,
        "rawOutput": stdout,
        "stdinUsed": stdin_used,
    }


def handle_post_keuangan_bayar(body):
    id_proyek = body.get("idProyek", "")
    nominal = body.get("nominal", "")
    tanggal_bayar = body.get("tanggalBayar") or 0
    metode = body.get("metode", 1)
    stdout, _, _, stdin_used = run_c_program(
        ["5", "2", id_proyek, nominal, tanggal_bayar, metode, "0", "0"]
    )
    ok, msg = extract_status_message(stdout)
    kv = parse_kv(stdout, "[BUKTI PEMBAYARAN TERCATAT]")
    bukti = {}
    if kv:
        bukti = {
            "idTransaksi": kv.get("ID Transaksi", ""),
            "proyek": kv.get("Proyek", ""),
            "tanggalBayar": kv.get("Tanggal Bayar", ""),
            "metode": kv.get("Metode", ""),
            "nominalMasuk": kv.get("Nominal Masuk", ""),
            "sudahDibayar": kv.get("Sudah Dibayar", ""),
            "sisaTagihan": kv.get("Sisa Tagihan", ""),
            "statusBayar": kv.get("Status Bayar", ""),
        }
    return {
        "ok": ok,
        "message": msg,
        "bukti": bukti,
        "rawOutput": stdout,
        "stdinUsed": stdin_used,
    }


def handle_get_keuangan_tunggakan():
    stdout, _, _, stdin_used = run_c_program(["5", "3", "0", "0", "0"])
    err = extract_first_error(stdout)
    if err:
        return {
            "ok": False,
            "message": err,
            "items": [],
            "rawOutput": stdout,
            "stdinUsed": stdin_used,
        }
    rows = parse_section_table(stdout, "[DAFTAR TAGIHAN TERTUNGGAK]")
    items = [
        {
            "id": r[0],
            "idNum": extract_id_num(r[0]),
            "namaKlien": r[1],
            "jenisJob": r[2],
            "totalTagihan": r[3],
            "sudahDibayar": r[4],
            "sisaTagihan": r[5],
            "statusEditing": r[6],
        }
        for r in rows
        if len(r) >= 7
    ]
    info_msg = find_message_by_prefix(stdout, "INFO:")
    return {
        "ok": True,
        "message": info_msg if info_msg else "Daftar tagihan tertunggak dimuat dari program C",
        "items": items,
        "rawOutput": stdout,
        "stdinUsed": stdin_used,
    }


def handle_get_keuangan_reminder(query):
    id_proyek = query.get("idProyek", [""])[0]
    stdout, _, _, stdin_used = run_c_program(["5", "3", id_proyek, "0", "0"])
    draft = extract_draft_wa(stdout)
    if draft:
        return {
            "ok": True,
            "message": "Draf pesan WhatsApp dibuat dari program C",
            "draft": draft,
            "rawOutput": stdout,
            "stdinUsed": stdin_used,
        }
    lunas_all = find_message_by_prefix(stdout, "INFO: Semua klien sudah lunas")
    if lunas_all:
        return {
            "ok": False,
            "message": lunas_all,
            "draft": "",
            "rawOutput": stdout,
            "stdinUsed": stdin_used,
        }
    _, msg = extract_status_message(stdout)
    return {
        "ok": False,
        "message": msg,
        "draft": "",
        "rawOutput": stdout,
        "stdinUsed": stdin_used,
    }


def handle_get_keuangan_rekap(query):
    mode = query.get("mode", ["1"])[0]
    tahun = query.get("tahun", [""])[0]
    bulan = query.get("bulan", [""])[0]
    if str(mode) == "2":
        lines = ["5", "4", "2", tahun, bulan, "0", "0"]
    else:
        lines = ["5", "4", str(mode), "0", "0"]
    stdout, _, _, stdin_used = run_c_program(lines)
    err = extract_first_error(stdout)
    if err:
        return {
            "ok": False,
            "message": err,
            "rekap": {},
            "transaksi": [],
            "rawOutput": stdout,
            "stdinUsed": stdin_used,
        }
    kv = parse_kv(stdout, "[REKAP LAPORAN KEUANGAN]")
    rekap = {
        "periode": kv.get("Periode", ""),
        "jumlahProyek": kv.get("Jumlah Proyek", ""),
        "totalOmzet": kv.get("Total Omzet", ""),
        "totalUangMasuk": kv.get("Total Uang Masuk", ""),
        "totalPiutang": kv.get("Total Piutang", ""),
        "proyekLunas": kv.get("Proyek Lunas", ""),
        "proyekDp": kv.get("Proyek DP/Sebagian", ""),
        "proyekBelumBayar": kv.get("Proyek Belum Bayar", ""),
    }
    rows = parse_section_table(stdout, "[RIWAYAT TRANSAKSI PEMBAYARAN]")
    transaksi = [
        {
            "idTrx": r[0],
            "idProyek": r[1],
            "namaKlien": r[2],
            "tanggal": r[3],
            "nominal": r[4],
            "metode": r[5],
        }
        for r in rows
        if len(r) >= 6
    ]
    info_msg = find_message_by_prefix(stdout, "INFO:")
    return {
        "ok": True,
        "message": info_msg if info_msg else "Rekap keuangan dimuat dari program C",
        "rekap": rekap,
        "transaksi": transaksi,
        "rawOutput": stdout,
        "stdinUsed": stdin_used,
    }


class BridgeHandler(BaseHTTPRequestHandler):
    def send_json(self, status_code, payload):
        body = json.dumps(payload, ensure_ascii=False).encode("utf-8")
        self.send_response(status_code)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(body)

    def send_bytes_response(self, data, content_type, cache_control="no-store", etag=None):
        self.send_response(200)
        self.send_header("Content-Type", content_type)
        self.send_header("Content-Length", str(len(data)))
        self.send_header("Cache-Control", cache_control)
        if etag:
            self.send_header("ETag", etag)
        self.end_headers()
        self.wfile.write(data)

    def send_file_bytes(self, file_path, content_type, cache_control="no-store", etag=None):
        if not os.path.isfile(file_path):
            self.send_response(404)
            self.send_header("Content-Type", "text/plain; charset=utf-8")
            self.send_header("Cache-Control", "no-store")
            self.end_headers()
            self.wfile.write(b"File tidak ditemukan")
            return
        with open(file_path, "rb") as f:
            data = f.read()
        self.send_bytes_response(data, content_type, cache_control=cache_control, etag=etag)

    def read_json_body(self):
        length_header = self.headers.get("Content-Length", "0")
        try:
            length = int(length_header)
        except ValueError:
            length = 0
        raw = self.rfile.read(length) if length > 0 else b"{}"
        if not raw.strip():
            return {}
        data = json.loads(raw.decode("utf-8"))
        if not isinstance(data, dict):
            raise ValueError("Payload harus berupa objek JSON")
        return data

    def serve_media_file(self, path):
        rel = unquote(path[len("/files/"):])
        parts = rel.split("/")
        if len(parts) != 2:
            self.send_response(404)
            self.send_header("Content-Type", "text/plain; charset=utf-8")
            self.send_header("Cache-Control", "no-store")
            self.end_headers()
            self.wfile.write(b"Path tidak valid")
            return
        folder, raw_name = parts[0], parts[1]
        if folder not in ALLOWED_FOLDERS:
            self.send_response(403)
            self.send_header("Content-Type", "text/plain; charset=utf-8")
            self.send_header("Cache-Control", "no-store")
            self.end_headers()
            self.wfile.write(b"Folder tidak diizinkan")
            return
        safe_name = os.path.basename(raw_name)
        if not safe_name or safe_name != raw_name or safe_name in (".", "..") or "\\" in raw_name:
            self.send_response(400)
            self.send_header("Content-Type", "text/plain; charset=utf-8")
            self.send_header("Cache-Control", "no-store")
            self.end_headers()
            self.wfile.write(b"Nama file tidak valid")
            return
        folder_real = os.path.realpath(os.path.join(ROOT_DIR, folder))
        target_real = os.path.realpath(os.path.join(folder_real, safe_name))
        if os.path.dirname(target_real) != folder_real or not os.path.isfile(target_real):
            self.send_response(404)
            self.send_header("Content-Type", "text/plain; charset=utf-8")
            self.send_header("Cache-Control", "no-store")
            self.end_headers()
            self.wfile.write(b"File tidak ditemukan")
            return
        ext = os.path.splitext(safe_name)[1].lower()
        content_type = MEDIA_MIME_MAP.get(ext) or mimetypes.guess_type(safe_name)[0] or "application/octet-stream"
        self.send_file_bytes(target_real, content_type)

    def send_plain(self, status_code, message):
        body = str(message).encode("utf-8")
        self.send_response(status_code)
        self.send_header("Content-Type", "text/plain; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(body)

    def serve_project_preview(self, query):
        zone = clean_line_input(query.get("zone", [""])[0]).lower()
        if zone not in ("master", "selected", "revisi"):
            self.send_plain(400, "Zone preview tidak valid")
            return
        raw_name = query.get("file", [""])[0]
        if (
            not raw_name
            or "/" in raw_name
            or "\\" in raw_name
            or os.path.basename(raw_name) != raw_name
            or raw_name in (".", "..")
        ):
            self.send_plain(400, "Nama file tidak valid")
            return
        ext = os.path.splitext(raw_name)[1].lower()
        if ext not in MEDIA_MIME_MAP:
            self.send_plain(403, "Format file tidak diizinkan")
            return
        id_raw = clean_line_input(query.get("idProyek", [""])[0])
        try:
            id_num = int(id_raw)
        except ValueError:
            id_num = extract_id_num(id_raw) if id_raw.upper().startswith("JOB-") else -1
        if id_num < 0:
            self.send_plain(400, "ID Proyek tidak valid")
            return
        folder_sumber = get_project_folder_map().get(id_num, "-")
        candidate_dirs = get_zone_candidate_dirs(folder_sumber, zone)
        content_type = MEDIA_MIME_MAP[ext]
        want_thumb = clean_line_input(query.get("thumb", ["1"])[0]) != "0"
        for base_dir in candidate_dirs:
            if not os.path.isdir(base_dir):
                continue
            base_real = os.path.realpath(base_dir)
            target_real = os.path.realpath(os.path.join(base_real, raw_name))
            if os.path.dirname(target_real) == base_real and os.path.isfile(target_real):
                st = os.stat(target_real)
                etag = f'"{st.st_mtime_ns}-{st.st_size}-{1 if want_thumb else 0}"'
                if self.headers.get("If-None-Match") == etag:
                    self.send_response(304)
                    self.send_header("ETag", etag)
                    self.send_header("Cache-Control", "private, max-age=3600")
                    self.end_headers()
                    return
                if want_thumb and ext in JPG_EXTS:
                    thumb_bytes = get_cached_thumbnail(target_real)
                    if thumb_bytes is not None:
                        self.send_bytes_response(
                            thumb_bytes,
                            "image/jpeg",
                            cache_control="private, max-age=3600",
                            etag=etag,
                        )
                        return
                self.send_file_bytes(
                    target_real,
                    content_type,
                    cache_control="private, max-age=3600",
                    etag=etag,
                )
                return
        self.send_plain(404, "File tidak ditemukan")

    def do_GET(self):
        parsed = urlparse(self.path)
        path = parsed.path
        query = parse_qs(parsed.query)

        if path in STATIC_FILES:
            filename, content_type = STATIC_FILES[path]
            self.send_file_bytes(os.path.join(WEB_DIR, filename), content_type)
            return

        if path.startswith("/files/"):
            self.serve_media_file(path)
            return

        try:
            if path == "/api/foto/preview":
                self.serve_project_preview(query)
                return
            if path == "/api/dashboard":
                self.send_json(200, handle_dashboard())
                return
            if path == "/api/jadwal":
                self.send_json(200, handle_get_jadwal())
                return
            if path == "/api/foto/katalog":
                self.send_json(200, handle_get_foto_katalog(query))
                return
            if path == "/api/foto/cari":
                self.send_json(200, handle_get_foto_cari(query))
                return
            if path == "/api/foto/ringkasan":
                self.send_json(200, handle_get_foto_ringkasan(query))
                return
            if path == "/api/editing/antrean":
                self.send_json(200, handle_get_editing_antrean())
                return
            if path == "/api/editing/riwayat":
                self.send_json(200, handle_get_editing_riwayat(query))
                return
            if path == "/api/keuangan/status":
                self.send_json(200, handle_get_keuangan_status(query))
                return
            if path == "/api/keuangan/tunggakan":
                self.send_json(200, handle_get_keuangan_tunggakan())
                return
            if path == "/api/keuangan/reminder":
                self.send_json(200, handle_get_keuangan_reminder(query))
                return
            if path == "/api/keuangan/rekap":
                self.send_json(200, handle_get_keuangan_rekap(query))
                return
        except FileNotFoundError:
            self.send_json(
                500,
                {
                    "ok": False,
                    "message": "Binary program C tidak ditemukan. Kompilasi program terlebih dahulu.",
                    "rawOutput": "",
                    "stdinUsed": "",
                },
            )
            return
        except subprocess.TimeoutExpired:
            self.send_json(
                504,
                {
                    "ok": False,
                    "message": "Eksekusi program C melebihi batas waktu.",
                    "rawOutput": "",
                    "stdinUsed": "",
                },
            )
            return
        except Exception as exc:
            self.send_json(
                500,
                {
                    "ok": False,
                    "message": f"Kesalahan server bridge: {exc}",
                    "rawOutput": "",
                    "stdinUsed": "",
                },
            )
            return

        if path.startswith("/api/"):
            self.send_json(
                404,
                {
                    "ok": False,
                    "message": "Endpoint API tidak ditemukan.",
                    "rawOutput": "",
                    "stdinUsed": "",
                },
            )
            return

        self.send_response(404)
        self.send_header("Content-Type", "text/plain; charset=utf-8")
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(b"Not Found")

    def do_POST(self):
        parsed = urlparse(self.path)
        path = parsed.path

        try:
            body = self.read_json_body()
        except Exception as exc:
            self.send_json(
                400,
                {
                    "ok": False,
                    "message": f"Body JSON tidak valid: {exc}",
                    "rawOutput": "",
                    "stdinUsed": "",
                },
            )
            return

        try:
            if path == "/api/tanggal":
                self.send_json(200, handle_set_tanggal(body))
                return
            if path == "/api/jadwal":
                self.send_json(200, handle_post_jadwal(body))
                return
            if path == "/api/jadwal/update":
                self.send_json(200, handle_update_jadwal(body))
                return
            if path == "/api/jadwal/delete":
                self.send_json(200, handle_delete_jadwal(body))
                return
            if path == "/api/foto/pilih-folder":
                self.send_json(200, handle_post_pilih_folder())
                return
            if path == "/api/foto/hubungkan-folder":
                self.send_json(200, handle_post_foto_hubungkan(body))
                return
            if path == "/api/foto/tambah":
                self.send_json(200, handle_post_foto_tambah(body))
                return
            if path == "/api/foto/hapus":
                self.send_json(200, handle_post_foto_hapus(body))
                return
            if path == "/api/foto/sortir":
                self.send_json(200, handle_post_foto_sortir(body))
                return
            if path == "/api/editing/status":
                self.send_json(200, handle_post_editing_status(body))
                return
            if path == "/api/editing/revisi":
                self.send_json(200, handle_post_editing_revisi(body))
                return
            if path == "/api/keuangan/bayar":
                self.send_json(200, handle_post_keuangan_bayar(body))
                return
        except FileNotFoundError:
            self.send_json(
                500,
                {
                    "ok": False,
                    "message": "Binary program C tidak ditemukan. Kompilasi program terlebih dahulu.",
                    "rawOutput": "",
                    "stdinUsed": "",
                },
            )
            return
        except subprocess.TimeoutExpired:
            self.send_json(
                504,
                {
                    "ok": False,
                    "message": "Eksekusi program C melebihi batas waktu.",
                    "rawOutput": "",
                    "stdinUsed": "",
                },
            )
            return
        except Exception as exc:
            self.send_json(
                500,
                {
                    "ok": False,
                    "message": f"Kesalahan server bridge: {exc}",
                    "rawOutput": "",
                    "stdinUsed": "",
                },
            )
            return

        self.send_json(
            404,
            {
                "ok": False,
                "message": "Endpoint API tidak ditemukan.",
                "rawOutput": "",
                "stdinUsed": "",
            },
        )


def main():
    port = 8080
    if len(sys.argv) > 1:
        try:
            port = int(sys.argv[1])
        except ValueError:
            port = 8080
    server = ThreadingHTTPServer(("127.0.0.1", port), BridgeHandler)
    print(f"Server bridge aktif di http://127.0.0.1:{port}", flush=True)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        server.server_close()


if __name__ == "__main__":
    main()
