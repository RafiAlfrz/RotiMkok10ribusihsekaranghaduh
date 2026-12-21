'use strict';

(function () {
  const VIEW_META = {
    dashboard: {
      eyebrow: 'Menu 01 · Ringkasan Studio',
      title: 'Dashboard Studio',
      subtitle: 'Ringkasan beban kerja, pemotretan terdekat, deadline editing, dan status tagihan langsung dari engine C.'
    },
    jadwal: {
      eyebrow: 'Menu 02 · Manajemen Booking & Anti-Bentrok',
      title: 'Jadwal & Booking Job',
      subtitle: 'Kelola daftar pemotretan, cegah bentrok tanggal, dan pantau beban kerja sebelum menerima job baru.'
    },
    foto: {
      eyebrow: 'Menu 03 · Katalog Darkroom & Salin File Fisik Biner',
      title: 'Sortir File Foto & Contact Sheet',
      subtitle: 'Pilih frame dari contact sheet, sortir otomatis kode klien dengan penyalinan fisik, dan cari file secara biner.'
    },
    editing: {
      eyebrow: 'Menu 04 · Prioritas Deadline Selection Sort & Revisi Klien',
      title: 'Progres Editing, Deadline & Revisi',
      subtitle: 'Pantau antrean prioritas deadline, perbarui tahap editing dengan validasi pelunasan, dan catat revisi klien.'
    },
    keuangan: {
      eyebrow: 'Menu 05 · Pembayaran Klien, Tunggakan & Rekap Transaksi',
      title: 'Pembayaran, Tagihan & Draf WA',
      subtitle: 'Catat DP atau pelunasan, susun draf penagihan WhatsApp, dan pantau rekap omzet per periode.'
    }
  };

  const STAGE_MAP = {
    'Belum Diedit': 0,
    'Proses Editing': 1,
    'Preview Klien': 2,
    'Revisi': 3,
    'Selesai': 4
  };

  const state = {
    activeView: 'dashboard',
    tanggalHariIni: '',
    projects: [],
    fotoSubTab: 'contact',
    fotoCatalogProject: '',
    fotoCatalogItems: [],
    fotoFolderSumber: '-',
    fotoSortMode: '1',
    fotoFilterCatalogFormat: '0',
    fotoFilterCatalogStatus: '0',
    fotoSearchQuery: '',
    fotoSearchTimer: null,
    fotoFolderBusy: false,
    fotoVisibleLimit: 24,
    fotoFilterFormat: 'SEMUA',
    fotoLastSortir: null,
    fotoLastSortirProjectId: '',
    editingAntrean: [],
    editingRiwayatProject: '0',
    keuanganFilter: '0',
    keuanganStatusItems: [],
    keuanganTunggakanItems: [],
    keuanganRekapMode: '1',
    keuanganRekapTahun: '2026',
    keuanganRekapBulan: '12',
    engineLogs: [],
    selectedEngineIndex: 0,
    lightboxItems: [],
    lightboxIndex: -1
  };

  function byId(id) {
    return document.getElementById(id);
  }

  function escapeHtml(value) {
    if (value === null || value === undefined) {
      return '';
    }
    return String(value)
      .replace(/&/g, '&amp;')
      .replace(/</g, '&lt;')
      .replace(/>/g, '&gt;')
      .replace(/"/g, '&quot;')
      .replace(/'/g, '&#39;');
  }

  function extractIdNum(itemOrCode) {
    if (itemOrCode && typeof itemOrCode === 'object') {
      if (itemOrCode.idNum !== undefined && itemOrCode.idNum !== null && itemOrCode.idNum !== '') {
        return Number(itemOrCode.idNum);
      }
      if (itemOrCode.idProyekNum !== undefined && itemOrCode.idProyekNum !== null) {
        return Number(itemOrCode.idProyekNum);
      }
      return extractIdNum(itemOrCode.id || itemOrCode.idProyek || '');
    }
    const match = String(itemOrCode || '').match(/(\d+)/);
    return match ? parseInt(match[1], 10) : 0;
  }

  function parseNumericAmount(value) {
    if (typeof value === 'number' && !Number.isNaN(value)) {
      return value;
    }
    const raw = String(value === null || value === undefined ? '' : value).trim();
    if (!raw) {
      return null;
    }
    const cleaned = raw.replace(/^Rp\s*/i, '').replace(/\./g, '').replace(/,/g, '').trim();
    if (/^-?\d+$/.test(cleaned)) {
      return parseInt(cleaned, 10);
    }
    return null;
  }

  function formatRupiah(value) {
    const parsed = parseNumericAmount(value);
    if (parsed !== null) {
      const sign = parsed < 0 ? '-' : '';
      const absFormatted = new Intl.NumberFormat('id-ID').format(Math.abs(parsed));
      return sign + 'Rp ' + absFormatted;
    }
    const text = String(value === null || value === undefined ? '' : value).trim();
    return text || 'Rp 0';
  }

  function renderStatusPill(text) {
    const raw = String(text || '-').trim();
    const upper = raw.toUpperCase();
    let cls = 'pill-neutral';
    if (upper.includes('TERLAMBAT') || upper.includes('BELUM BAYAR') || upper.includes('GAGAL')) {
      cls = 'pill-crimson';
    } else if (upper.includes('MEPET') || upper.includes('REVISI') || upper.includes('DP') || upper.includes('OVERLOAD') || upper.includes('KATALOG SAJA')) {
      cls = 'pill-amber';
    } else if (upper.includes('AMAN') || upper.includes('LUNAS') || upper.includes('SELESAI') || upper.includes('TERSALIN') || upper.includes('SELECTED')) {
      cls = 'pill-sage';
    } else if (upper.includes('PROSES') || upper.includes('PREVIEW') || upper.includes('TRANSFER') || upper.includes('QRIS')) {
      cls = 'pill-optical';
    }
    return '<span class="status-pill ' + cls + '">' + escapeHtml(raw) + '</span>';
  }

  function showToast(message, variant) {
    const stack = byId('toast-stack');
    if (!stack) {
      return;
    }
    const toast = document.createElement('div');
    const typeClass = variant === 'error'
      ? 'toast-error'
      : variant === 'warning'
        ? 'toast-warning'
        : variant === 'success'
          ? 'toast-success'
          : '';
    toast.className = 'toast ' + typeClass;
    toast.innerHTML =
      '<div>' + escapeHtml(message) + '</div>' +
      '<button type="button" class="toast-close" aria-label="Tutup">&times;</button>';
    const closeBtn = toast.querySelector('.toast-close');
    const removeToast = function () {
      if (toast.parentNode) {
        toast.parentNode.removeChild(toast);
      }
    };
    closeBtn.addEventListener('click', removeToast);
    stack.appendChild(toast);
    window.setTimeout(removeToast, variant === 'error' ? 6500 : 4200);
  }

  function setEngineDotState(mode) {
    const dot = byId('engine-status-dot');
    const lbl = byId('engine-status-label');
    if (dot) {
      dot.classList.remove('is-live', 'is-busy', 'is-error');
      if (mode === 'busy') {
        dot.classList.add('is-busy');
      } else if (mode === 'error') {
        dot.classList.add('is-error');
      } else {
        dot.classList.add('is-live');
      }
    }
    if (lbl) {
      if (mode === 'busy') {
        lbl.textContent = 'Memproses di program.exe...';
      } else if (mode === 'error') {
        lbl.textContent = 'Peringatan / Error terakhir';
      } else {
        lbl.textContent = 'Siap menerima perintah';
      }
    }
  }

  function showGlobalError(message) {
    const banner = byId('global-error-banner');
    const text = byId('global-error-text');
    if (!banner || !text) {
      return;
    }
    text.textContent = message || 'Tidak dapat terhubung ke server bridge. Pastikan python web/server.py aktif.';
    banner.hidden = false;
  }

  function hideGlobalError() {
    const banner = byId('global-error-banner');
    if (banner) {
      banner.hidden = true;
    }
  }

  function openMobileNav() {
    const rail = byId('studio-rail');
    const backdrop = byId('rail-backdrop');
    const menuBtn = byId('btn-mobile-menu');
    if (!rail) {
      return;
    }
    rail.classList.add('is-mobile-open');
    if (backdrop) {
      backdrop.hidden = false;
    }
    if (menuBtn) {
      menuBtn.setAttribute('aria-expanded', 'true');
    }
  }

  function closeMobileNav() {
    const rail = byId('studio-rail');
    const backdrop = byId('rail-backdrop');
    const menuBtn = byId('btn-mobile-menu');
    if (!rail) {
      return;
    }
    rail.classList.remove('is-mobile-open');
    if (backdrop) {
      backdrop.hidden = true;
    }
    if (menuBtn) {
      menuBtn.setAttribute('aria-expanded', 'false');
    }
  }

  function recordEngineLog(method, endpoint, data) {
    const now = new Date();
    const hh = String(now.getHours()).padStart(2, '0');
    const mm = String(now.getMinutes()).padStart(2, '0');
    const ss = String(now.getSeconds()).padStart(2, '0');
    const entry = {
      time: hh + ':' + mm + ':' + ss,
      method: method,
      endpoint: endpoint,
      ok: Boolean(data && data.ok),
      needsConfirm: data && data.needsConfirm ? data.needsConfirm : '',
      message: data && data.message ? data.message : '',
      stdinUsed: data && data.stdinUsed ? data.stdinUsed : '(tidak tersedia)',
      rawOutput: data && data.rawOutput ? data.rawOutput : '(tidak ada output stdout)'
    };
    state.engineLogs.unshift(entry);
    if (state.engineLogs.length > 15) {
      state.engineLogs.pop();
    }
    state.selectedEngineIndex = 0;

    const lastCallEl = byId('engine-last-call');
    if (lastCallEl) {
      lastCallEl.textContent = method + ' ' + endpoint + ' (' + entry.time + ')';
    }
    renderEngineDrawer();
  }

  function renderEngineDrawer() {
    const select = byId('select-engine-history');
    const metaEndpoint = byId('engine-meta-endpoint');
    const metaStatus = byId('engine-meta-status');
    const stdinEl = byId('engine-stdin');
    const stdoutEl = byId('engine-stdout');
    if (!select) {
      return;
    }

    if (state.engineLogs.length === 0) {
      select.innerHTML = '<option value="0">Belum ada eksekusi</option>';
      metaEndpoint.textContent = '-';
      metaStatus.textContent = 'Menunggu';
      metaStatus.className = 'drawer-pill mono';
      stdinEl.textContent = 'Belum ada perintah yang dikirim.';
      stdoutEl.textContent = 'Belum ada output dari engine C.';
      return;
    }

    if (state.selectedEngineIndex >= state.engineLogs.length) {
      state.selectedEngineIndex = 0;
    }

    select.innerHTML = state.engineLogs.map(function (log, index) {
      const label = '[' + log.time + '] ' + log.method + ' ' + log.endpoint;
      const selectedAttr = index === state.selectedEngineIndex ? ' selected' : '';
      return '<option value="' + index + '"' + selectedAttr + '>' + escapeHtml(label) + '</option>';
    }).join('');

    const active = state.engineLogs[state.selectedEngineIndex];
    metaEndpoint.textContent = active.method + ' ' + active.endpoint;
    if (active.needsConfirm) {
      metaStatus.textContent = 'KONFIRMASI: ' + active.needsConfirm.toUpperCase();
      metaStatus.className = 'drawer-pill mono is-warn';
    } else if (active.ok) {
      metaStatus.textContent = 'STATUS: OK';
      metaStatus.className = 'drawer-pill mono is-ok';
    } else {
      metaStatus.textContent = 'STATUS: ERROR / BATAL';
      metaStatus.className = 'drawer-pill mono is-err';
    }
    stdinEl.textContent = active.stdinUsed;
    stdoutEl.textContent = active.rawOutput;
  }

  function openEngineDrawer() {
    const drawer = byId('engine-drawer');
    const backdrop = byId('engine-drawer-backdrop');
    renderEngineDrawer();
    backdrop.hidden = false;
    drawer.classList.add('is-open');
    drawer.setAttribute('aria-hidden', 'false');
  }

  function closeEngineDrawer() {
    const drawer = byId('engine-drawer');
    const backdrop = byId('engine-drawer-backdrop');
    drawer.classList.remove('is-open');
    drawer.setAttribute('aria-hidden', 'true');
    backdrop.hidden = true;
  }

  async function apiRequest(url, options) {
    const method = options && options.method ? options.method : 'GET';
    const fetchOpts = {
      method: method,
      headers: {
        'Accept': 'application/json'
      }
    };
    if (options && options.body !== undefined) {
      fetchOpts.headers['Content-Type'] = 'application/json';
      fetchOpts.body = JSON.stringify(options.body);
    }

    setEngineDotState('busy');
    try {
      const response = await fetch(url, fetchOpts);
      let data = null;
      try {
        data = await response.json();
      } catch (_parseErr) {
        data = {
          ok: false,
          message: 'Respons server bukan JSON yang valid (HTTP ' + response.status + ').',
          rawOutput: '',
          stdinUsed: ''
        };
      }
      recordEngineLog(method, url, data);
      setEngineDotState(data && (data.ok || data.needsConfirm) ? 'live' : 'error');
      hideGlobalError();
      return data;
    } catch (_networkErr) {
      const fallback = {
        ok: false,
        message: 'Tidak dapat terhubung ke server bridge. Pastikan server.py sedang berjalan.',
        rawOutput: '',
        stdinUsed: ''
      };
      recordEngineLog(method, url, fallback);
      setEngineDotState('error');
      showGlobalError(fallback.message);
      return fallback;
    }
  }

  function openModal(config) {
    const backdrop = byId('modal-backdrop');
    const titleEl = byId('modal-title');
    const subtitleEl = byId('modal-subtitle');
    const alertEl = byId('modal-alert');
    const bodyEl = byId('modal-body');
    const footerEl = byId('modal-footer');

    titleEl.textContent = config.title || '';
    if (config.subtitle) {
      subtitleEl.textContent = config.subtitle;
      subtitleEl.hidden = false;
    } else {
      subtitleEl.textContent = '';
      subtitleEl.hidden = true;
    }

    alertEl.hidden = true;
    alertEl.textContent = '';
    alertEl.className = 'modal-alert';

    bodyEl.innerHTML = config.bodyHtml || '';
    footerEl.innerHTML = '';

    const actions = config.actions || [];
    actions.forEach(function (act) {
      const btn = document.createElement('button');
      btn.type = act.type || 'button';
      btn.className = act.className || 'btn btn-secondary';
      btn.textContent = act.label || 'Tutup';
      if (act.id) {
        btn.id = act.id;
      }
      btn.addEventListener('click', function () {
        if (typeof act.onClick === 'function') {
          act.onClick(btn);
        } else {
          closeModal();
        }
      });
      footerEl.appendChild(btn);
    });

    backdrop.hidden = false;
    if (typeof config.onOpen === 'function') {
      config.onOpen(bodyEl, footerEl);
    }
  }

  function setModalAlert(message, kind) {
    const alertEl = byId('modal-alert');
    if (!alertEl) {
      return;
    }
    if (!message) {
      alertEl.hidden = true;
      alertEl.textContent = '';
      return;
    }
    alertEl.textContent = message;
    alertEl.className = 'modal-alert ' + (kind === 'warning' ? 'is-warning' : 'is-error');
    alertEl.hidden = false;
  }

  function closeModal() {
    const backdrop = byId('modal-backdrop');
    backdrop.hidden = true;
    byId('modal-body').innerHTML = '';
    byId('modal-footer').innerHTML = '';
    setModalAlert('');
  }

  function updateDateDisplay(dateStr) {
    const clean = String(dateStr || '').trim();
    if (!clean) {
      return;
    }
    state.tanggalHariIni = clean;
    const railInput = byId('input-tanggal-hari-ini');
    const headerPill = byId('header-date-pill');
    if (railInput) {
      railInput.value = clean;
    }
    if (headerPill) {
      headerPill.textContent = clean;
    }
    if (/^\d{8}$/.test(clean)) {
      const yr = clean.slice(0, 4);
      const mo = String(parseInt(clean.slice(4, 6), 10));
      state.keuanganRekapTahun = yr;
      state.keuanganRekapBulan = mo;
      const yearInput = byId('input-rekap-tahun');
      const monthSelect = byId('select-rekap-bulan');
      if (yearInput && !yearInput.dataset.userEdited) {
        yearInput.value = yr;
      }
      if (monthSelect && !monthSelect.dataset.userEdited) {
        monthSelect.value = mo;
      }
    }
  }

  function populateProjectSelects() {
    const projects = state.projects || [];
    const optionsOnlyProjects = projects.length > 0
      ? projects.map(function (p) {
        const idNum = extractIdNum(p);
        return '<option value="' + escapeHtml(idNum) + '">' + escapeHtml(p.id + ' · ' + p.namaKlien + ' (' + p.jenisJob + ')') + '</option>';
      }).join('')
      : '<option value="">Belum ada proyek</option>';

    const optionsWithAll = '<option value="0">Semua Proyek (ID: 0)</option>' +
      projects.map(function (p) {
        const idNum = extractIdNum(p);
        return '<option value="' + escapeHtml(idNum) + '">' + escapeHtml(p.id + ' · ' + p.namaKlien) + '</option>';
      }).join('');

    const selectFoto = byId('select-foto-proyek');
    const selectSortir = byId('select-sortir-proyek');
    const selectCari = byId('select-cari-proyek');
    const selectRingkasan = byId('select-ringkasan-proyek');
    const selectRiwayat = byId('select-riwayat-proyek');

    if (selectFoto) {
      const prev = state.fotoCatalogProject;
      selectFoto.innerHTML = optionsWithAll;
      const validIds = ['0'].concat(projects.map(function (p) { return String(extractIdNum(p)); }));
      if (prev && validIds.includes(String(prev))) {
        selectFoto.value = String(prev);
      } else if (projects.length > 0) {
        const firstId = String(extractIdNum(projects[0]));
        state.fotoCatalogProject = firstId;
        selectFoto.value = firstId;
      } else {
        state.fotoCatalogProject = '0';
        selectFoto.value = '0';
      }
    }

    [selectSortir, selectCari, selectRingkasan].forEach(function (el) {
      if (!el) {
        return;
      }
      const prev = el.value;
      el.innerHTML = optionsOnlyProjects;
      const numericIds = projects.map(function (p) { return String(extractIdNum(p)); });
      if (prev && numericIds.includes(String(prev))) {
        el.value = String(prev);
      } else if (state.fotoCatalogProject && state.fotoCatalogProject !== '0' && numericIds.includes(String(state.fotoCatalogProject))) {
        el.value = String(state.fotoCatalogProject);
      } else if (projects.length > 0) {
        el.value = String(extractIdNum(projects[0]));
      }
    });

    if (selectRiwayat) {
      const prev = state.editingRiwayatProject;
      selectRiwayat.innerHTML = optionsWithAll;
      const validIds = ['0'].concat(projects.map(function (p) { return String(extractIdNum(p)); }));
      if (validIds.includes(String(prev))) {
        selectRiwayat.value = String(prev);
      } else {
        state.editingRiwayatProject = '0';
        selectRiwayat.value = '0';
      }
    }
  }

  async function refreshProjectCache() {
    const res = await apiRequest('/api/jadwal');
    if (res.ok && Array.isArray(res.items)) {
      state.projects = res.items;
      populateProjectSelects();
    }
    return res;
  }

  function renderDashboardDeadlineRing(summary) {
    const container = byId('dashboard-deadline-ring');
    if (!container) {
      return;
    }
    const aman = Math.max(0, parseInt(summary.aman, 10) || 0);
    const mepet = Math.max(0, parseInt(summary.mepet, 10) || 0);
    const terlambat = Math.max(0, parseInt(summary.terlambat, 10) || 0);
    const total = aman + mepet + terlambat;
    const radius = 34;
    const circumference = 2 * Math.PI * radius;

    const pctAman = total > 0 ? Math.round((aman / total) * 100) : 0;
    const pctMepet = total > 0 ? Math.round((mepet / total) * 100) : 0;
    const pctTerlambat = total > 0 ? Math.round((terlambat / total) * 100) : 0;

    const lenAman = total > 0 ? (aman / total) * circumference : 0;
    const lenMepet = total > 0 ? (mepet / total) * circumference : 0;
    const lenTerlambat = total > 0 ? (terlambat / total) * circumference : 0;

    const offAman = 0;
    const offMepet = -lenAman;
    const offTerlambat = -(lenAman + lenMepet);

    container.innerHTML =
      '<div class="donut-wrap">' +
        '<svg class="donut-svg" viewBox="0 0 88 88" aria-hidden="true">' +
          '<circle cx="44" cy="44" r="34" fill="none" stroke="#DFD4C4" stroke-width="11"/>' +
          (lenAman > 0 ? '<circle cx="44" cy="44" r="34" fill="none" stroke="#2F7A5D" stroke-width="11" stroke-dasharray="' + lenAman.toFixed(2) + ' ' + circumference.toFixed(2) + '" stroke-dashoffset="' + offAman.toFixed(2) + '"/>' : '') +
          (lenMepet > 0 ? '<circle cx="44" cy="44" r="34" fill="none" stroke="#E8A849" stroke-width="11" stroke-dasharray="' + lenMepet.toFixed(2) + ' ' + circumference.toFixed(2) + '" stroke-dashoffset="' + offMepet.toFixed(2) + '"/>' : '') +
          (lenTerlambat > 0 ? '<circle cx="44" cy="44" r="34" fill="none" stroke="#C85A44" stroke-width="11" stroke-dasharray="' + lenTerlambat.toFixed(2) + ' ' + circumference.toFixed(2) + '" stroke-dashoffset="' + offTerlambat.toFixed(2) + '"/>' : '') +
        '</svg>' +
        '<div class="donut-center">' +
          '<span class="donut-center-val">' + escapeHtml(total) + '</span>' +
          '<span class="donut-center-lbl">Aktif</span>' +
        '</div>' +
      '</div>' +
      '<div class="donut-legend">' +
        '<div class="donut-leg-row"><span class="donut-leg-left"><span class="donut-dot donut-dot-sage"></span>Aman (&gt; 3 hr)</span><span class="donut-val-sage mono">' + escapeHtml(aman) + ' (' + pctAman + '%)</span></div>' +
        '<div class="donut-leg-row"><span class="donut-leg-left"><span class="donut-dot donut-dot-amber"></span>Mepet (&le; 3 hr)</span><span class="donut-val-amber mono">' + escapeHtml(mepet) + ' (' + pctMepet + '%)</span></div>' +
        '<div class="donut-leg-row"><span class="donut-leg-left"><span class="donut-dot donut-dot-crimson"></span>Terlambat (&lt; 0)</span><span class="donut-val-crimson mono">' + escapeHtml(terlambat) + ' (' + pctTerlambat + '%)</span></div>' +
      '</div>';
  }

  async function loadDashboard() {
    const res = await apiRequest('/api/dashboard');
    if (!res.ok) {
      showToast(res.message || 'Gagal memuat dashboard dari engine C.', 'error');
      return;
    }

    const s = res.summary || {};
    updateDateDisplay(s.tanggalHariIni);

    const overloadBanner = byId('dashboard-overload-banner');
    const overloadText = byId('dashboard-overload-text');
    const bebanText = String(s.statusBeban || '');
    if (bebanText.toUpperCase().includes('OVERLOAD')) {
      overloadText.textContent = 'Status beban kerja: ' + bebanText + '. Saat ini terdapat ' + (s.proyekAktif || '0') + ' proyek editing aktif (batas normal 3 proyek).';
      overloadBanner.hidden = false;
    } else {
      overloadBanner.hidden = true;
    }

    byId('metric-aktif').textContent = s.proyekAktif !== '' ? s.proyekAktif : '0';
    byId('metric-aktif-sub').textContent = 'Total ' + (s.totalProyek || '0') + ' proyek · ' + (bebanText || 'NORMAL');
    byId('metric-terlambat').textContent = s.terlambat !== '' ? s.terlambat : '0';
    byId('metric-mepet').textContent = s.mepet !== '' ? s.mepet : '0';
    byId('metric-aman-sub').textContent = 'Aman: ' + (s.aman || '0') + ' proyek aktif';
    byId('metric-revisi').textContent = s.proyekRevisi !== '' ? s.proyekRevisi : '0';
    byId('metric-piutang').textContent = formatRupiah(s.totalPiutang);
    byId('metric-masuk-sub').textContent = 'Masuk ' + formatRupiah(s.totalMasuk) + ' · ' + (s.klienBelumLunas || '0') + ' belum lunas';
    renderDashboardDeadlineRing(s);

    const tbodyJadwal = byId('tbody-dashboard-jadwal');
    const jadwalItems = Array.isArray(res.jadwalTerdekat) ? res.jadwalTerdekat : [];
    if (jadwalItems.length === 0) {
      tbodyJadwal.innerHTML = '<tr><td colspan="5" class="table-empty">Belum ada jadwal pemotretan mendatang.</td></tr>';
    } else {
      tbodyJadwal.innerHTML = jadwalItems.map(function (item) {
        return '<tr>' +
          '<td class="mono cell-primary">' + escapeHtml(item.id) + '</td>' +
          '<td><div class="cell-primary">' + escapeHtml(item.namaKlien) + '</div><div class="cell-sub">' + escapeHtml(item.jenisJob) + '</div></td>' +
          '<td class="mono">' + escapeHtml(item.tglFoto) + '</td>' +
          '<td class="mono">' + escapeHtml(item.deadline) + '</td>' +
          '<td>' + renderStatusPill(item.statusEditing) + '</td>' +
        '</tr>';
      }).join('');
    }

    const deadlineList = byId('list-dashboard-deadline');
    const deadlineItems = Array.isArray(res.peringatanDeadline) ? res.peringatanDeadline : [];
    if (deadlineItems.length === 0) {
      deadlineList.innerHTML = '<div class="empty-state">Semua deadline aman. Tidak ada proyek terlambat atau mepet.</div>';
    } else {
      deadlineList.innerHTML = deadlineItems.map(function (item) {
        const isLate = String(item.indikator || '').toUpperCase().includes('TERLAMBAT');
        const sisaNum = parseInt(item.sisaHari, 10);
        const sisaText = Number.isNaN(sisaNum)
          ? String(item.sisaHari)
          : sisaNum < 0
            ? 'Lewat ' + Math.abs(sisaNum) + ' hari'
            : sisaNum === 0
              ? 'Hari ini'
              : 'Sisa ' + sisaNum + ' hari';
        return '<div class="deadline-item' + (isLate ? ' is-late' : '') + '">' +
          '<div class="deadline-item-main">' +
            '<div class="deadline-item-top">' +
              '<span class="mono cell-primary">' + escapeHtml(item.id) + '</span>' +
              '<span class="deadline-item-name">' + escapeHtml(item.namaKlien) + '</span>' +
            '</div>' +
            '<div class="deadline-item-meta">Deadline <span class="mono">' + escapeHtml(item.deadline) + '</span> · ' + escapeHtml(item.statusEditing) + '</div>' +
          '</div>' +
          '<div class="deadline-item-right">' +
            renderStatusPill(item.indikator) +
            '<div class="deadline-days mono">' + escapeHtml(sisaText) + '</div>' +
          '</div>' +
        '</div>';
      }).join('');
    }

    const tbodyRevisi = byId('tbody-dashboard-revisi');
    const revisiItems = Array.isArray(res.daftarRevisi) ? res.daftarRevisi : [];
    if (revisiItems.length === 0) {
      tbodyRevisi.innerHTML = '<tr><td colspan="5" class="table-empty">Tidak ada proyek yang sedang dalam tahap revisi.</td></tr>';
    } else {
      tbodyRevisi.innerHTML = revisiItems.map(function (item) {
        return '<tr>' +
          '<td class="mono cell-primary">' + escapeHtml(item.id) + '</td>' +
          '<td class="cell-primary">' + escapeHtml(item.namaKlien) + '</td>' +
          '<td class="mono">' + escapeHtml(item.revisi) + '</td>' +
          '<td class="mono">' + escapeHtml(item.deadline) + '</td>' +
          '<td class="mono">' + escapeHtml(formatRupiah(item.sisaTagihan)) + '</td>' +
        '</tr>';
      }).join('');
    }
  }

  async function loadJadwal() {
    const res = await refreshProjectCache();
    const tbody = byId('tbody-jadwal');
    const countBadge = byId('jadwal-count-badge');
    if (!res.ok) {
      tbody.innerHTML = '<tr><td colspan="10" class="table-empty">' + escapeHtml(res.message || 'Gagal memuat jadwal.') + '</td></tr>';
      countBadge.textContent = '0 proyek';
      return;
    }

    const items = Array.isArray(res.items) ? res.items : [];
    countBadge.textContent = items.length + ' proyek';
    const capLabel = byId('jadwal-capacity-label');
    if (capLabel) {
      capLabel.textContent = 'Kapasitas: ' + items.length + ' / 100 proyek';
    }

    if (items.length === 0) {
      tbody.innerHTML = '<tr><td colspan="10" class="table-empty">Belum ada jadwal proyek tersimpan. Klik "+ Tambah Job Baru" untuk memulai.</td></tr>';
      return;
    }

    tbody.innerHTML = items.map(function (item) {
      const idNum = extractIdNum(item);
      const hasFolder = item.folderSumber && String(item.folderSumber).trim() !== '' && String(item.folderSumber).trim() !== '-';
      const folderHint = hasFolder ? String(item.folderSumber) : 'Belum terhubung';
      return '<tr>' +
        '<td class="mono cell-primary">' + escapeHtml(item.id) + '</td>' +
        '<td><div class="cell-primary">' + escapeHtml(item.namaKlien) + '</div><div class="cell-sub mono" title="' + escapeHtml(folderHint) + '">' + escapeHtml(item.folder) + '</div></td>' +
        '<td>' + escapeHtml(item.jenisJob) + '</td>' +
        '<td class="mono">' + escapeHtml(item.tglFoto) + '</td>' +
        '<td class="mono">' + escapeHtml(item.deadline) + '</td>' +
        '<td class="mono">' + escapeHtml(item.kuota) + '</td>' +
        '<td class="mono">' + escapeHtml(item.revisi) + '</td>' +
        '<td class="mono">' + escapeHtml(formatRupiah(item.biayaTotal)) + '</td>' +
        '<td>' + renderStatusPill(item.status) + '</td>' +
        '<td class="col-actions"><div class="row-actions">' +
          '<button type="button" class="btn-table btn-table-secondary" data-action="reschedule-jadwal" data-id="' + escapeHtml(idNum) + '">Reschedule</button>' +
          '<button type="button" class="btn-table btn-table-danger" data-action="delete-jadwal" data-id="' + escapeHtml(idNum) + '">Hapus</button>' +
        '</div></td>' +
      '</tr>';
    }).join('');
  }

  function openTambahJadwalModal(prefill) {
    const initial = prefill || {};
    const defaultDate = state.tanggalHariIni || '20261226';
    openModal({
      title: 'Tambah Jadwal / Job Baru',
      subtitle: 'Engine C akan memeriksa bentrok tanggal pemotretan dan batas beban kerja studio.',
      bodyHtml:
        '<form id="form-modal-tambah-jadwal" class="form-stack" autocomplete="off">' +
          '<div class="form-grid-2">' +
            '<div class="form-group">' +
              '<label class="form-label" for="mj-nama">Nama Klien</label>' +
              '<input id="mj-nama" type="text" class="input-text" placeholder="Misal: Dinda & Raka" value="' + escapeHtml(initial.namaKlien || '') + '" required>' +
            '</div>' +
            '<div class="form-group">' +
              '<label class="form-label" for="mj-jenis">Jenis Job</label>' +
              '<input id="mj-jenis" type="text" list="list-jenis-job" class="input-text" placeholder="Wedding / Wisuda / Event" value="' + escapeHtml(initial.jenisJob || '') + '" required>' +
              '<datalist id="list-jenis-job"><option value="Wedding"><option value="Wisuda"><option value="Prewedding"><option value="Event"><option value="Produk"><option value="Lainnya"></datalist>' +
            '</div>' +
          '</div>' +
          '<div class="form-grid-2">' +
            '<div class="form-group">' +
              '<label class="form-label" for="mj-tgl">Tanggal Foto (YYYYMMDD)</label>' +
              '<input id="mj-tgl" type="text" inputmode="numeric" maxlength="8" class="input-text mono" placeholder="' + escapeHtml(defaultDate) + '" value="' + escapeHtml(initial.tanggalFoto || '') + '" required>' +
            '</div>' +
            '<div class="form-group">' +
              '<label class="form-label" for="mj-deadline">Deadline Editing (YYYYMMDD)</label>' +
              '<input id="mj-deadline" type="text" inputmode="numeric" maxlength="8" class="input-text mono" placeholder="' + escapeHtml(defaultDate) + '" value="' + escapeHtml(initial.deadline || '') + '" required>' +
            '</div>' +
          '</div>' +
          '<div class="form-grid-2">' +
            '<div class="form-group">' +
              '<label class="form-label" for="mj-kuota">Kuota Foto Editing</label>' +
              '<input id="mj-kuota" type="number" min="1" class="input-text mono" value="' + escapeHtml(initial.kuotaFoto || '10') + '" required>' +
            '</div>' +
            '<div class="form-group">' +
              '<label class="form-label" for="mj-revisi">Batas Revisi Gratis</label>' +
              '<input id="mj-revisi" type="number" min="0" class="input-text mono" value="' + escapeHtml(initial.batasRevisi !== undefined ? initial.batasRevisi : '2') + '" required>' +
            '</div>' +
          '</div>' +
          '<div class="form-group">' +
            '<label class="form-label" for="mj-biaya">Biaya Dasar (Rp)</label>' +
            '<input id="mj-biaya" type="number" min="0" step="50000" class="input-text mono" placeholder="2500000" value="' + escapeHtml(initial.biayaDasar || '') + '" required>' +
          '</div>' +
        '</form>',
      onOpen: function () {
        const form = byId('form-modal-tambah-jadwal');
        if (form) {
          form.addEventListener('submit', function (ev) {
            ev.preventDefault();
          });
        }
      },
      actions: [
        { label: 'Batal', className: 'btn btn-secondary', onClick: closeModal },
        {
          label: 'Simpan Proyek',
          className: 'btn btn-primary',
          onClick: async function (btn) {
            const payload = {
              namaKlien: byId('mj-nama').value.trim(),
              jenisJob: byId('mj-jenis').value.trim(),
              tanggalFoto: byId('mj-tgl').value.trim(),
              deadline: byId('mj-deadline').value.trim(),
              kuotaFoto: byId('mj-kuota').value.trim(),
              batasRevisi: byId('mj-revisi').value.trim(),
              biayaDasar: byId('mj-biaya').value.trim(),
              konfirmasiOverload: false
            };
            if (!payload.namaKlien || !payload.jenisJob || !payload.tanggalFoto || !payload.deadline) {
              setModalAlert('Lengkapi nama klien, jenis job, tanggal foto, dan deadline terlebih dahulu.', 'error');
              return;
            }
            btn.disabled = true;
            setModalAlert('');
            const res = await apiRequest('/api/jadwal', { method: 'POST', body: payload });
            btn.disabled = false;

            if (res.needsConfirm === 'overload') {
              openOverloadConfirmModal(payload, res.warning || res.message);
              return;
            }
            if (!res.ok) {
              setModalAlert(res.message || 'Gagal menyimpan jadwal baru.', 'error');
              return;
            }
            closeModal();
            showToast(res.message || 'Proyek baru berhasil disimpan.', 'success');
            await loadJadwal();
          }
        }
      ]
    });
  }

  function openOverloadConfirmModal(payload, warningText) {
    openModal({
      title: 'Peringatan Overload Studio',
      subtitle: 'Konfirmasi diperlukan oleh engine C sebelum menyimpan proyek baru.',
      bodyHtml:
        '<div class="modal-info-card">' +
          '<div><div class="modal-info-label">Nama Klien</div><div class="modal-info-value">' + escapeHtml(payload.namaKlien) + '</div></div>' +
          '<div><div class="modal-info-label">Jenis Job</div><div class="modal-info-value">' + escapeHtml(payload.jenisJob) + '</div></div>' +
          '<div><div class="modal-info-label">Tanggal Foto</div><div class="modal-info-value mono">' + escapeHtml(payload.tanggalFoto) + '</div></div>' +
          '<div><div class="modal-info-label">Deadline</div><div class="modal-info-value mono">' + escapeHtml(payload.deadline) + '</div></div>' +
        '</div>' +
        '<p class="panel-desc">Klik <strong>Tetap Simpan Proyek</strong> jika Anda yakin kapasitas editing masih sanggup menangani proyek ini.</p>',
      actions: [
        {
          label: 'Ubah Data',
          className: 'btn btn-secondary',
          onClick: function () {
            openTambahJadwalModal(payload);
          }
        },
        {
          label: 'Tetap Simpan Proyek',
          className: 'btn btn-amber',
          onClick: async function (btn) {
            btn.disabled = true;
            const confirmPayload = Object.assign({}, payload, { konfirmasiOverload: true });
            const res = await apiRequest('/api/jadwal', { method: 'POST', body: confirmPayload });
            btn.disabled = false;
            if (!res.ok) {
              setModalAlert(res.message || 'Gagal menyimpan proyek.', 'error');
              return;
            }
            closeModal();
            showToast(res.message || 'Proyek berhasil disimpan meski studio overload.', 'success');
            await loadJadwal();
          }
        }
      ],
      onOpen: function () {
        setModalAlert(warningText || 'PERINGATAN OVERLOAD: Beban editing aktif sudah mencapai batas.', 'warning');
      }
    });
  }

  function openRescheduleModal(project) {
    const idNum = extractIdNum(project);
    openModal({
      title: 'Reschedule & Ubah Proyek ' + project.id,
      subtitle: 'Engine C akan memvalidasi bentrok tanggal dan urutan deadline secara otomatis.',
      bodyHtml:
        '<div class="form-grid-2">' +
          '<div class="form-group">' +
            '<label class="form-label" for="uj-nama">Nama Klien</label>' +
            '<input id="uj-nama" type="text" class="input-text" value="' + escapeHtml(project.namaKlien) + '">' +
          '</div>' +
          '<div class="form-group">' +
            '<label class="form-label" for="uj-jenis">Jenis Job</label>' +
            '<input id="uj-jenis" type="text" class="input-text" value="' + escapeHtml(project.jenisJob) + '">' +
          '</div>' +
        '</div>' +
        '<div class="form-grid-2">' +
          '<div class="form-group">' +
            '<label class="form-label" for="uj-tgl">Tanggal Foto Baru (YYYYMMDD)</label>' +
            '<input id="uj-tgl" type="text" inputmode="numeric" maxlength="8" class="input-text mono" value="' + escapeHtml(project.tglFoto) + '">' +
          '</div>' +
          '<div class="form-group">' +
            '<label class="form-label" for="uj-deadline">Deadline Baru (YYYYMMDD)</label>' +
            '<input id="uj-deadline" type="text" inputmode="numeric" maxlength="8" class="input-text mono" value="' + escapeHtml(project.deadline) + '">' +
          '</div>' +
        '</div>',
      actions: [
        { label: 'Batal', className: 'btn btn-secondary', onClick: closeModal },
        {
          label: 'Simpan Perubahan',
          className: 'btn btn-primary',
          onClick: async function (btn) {
            const payload = {
              idProyek: idNum,
              tanggalFoto: byId('uj-tgl').value.trim() || 0,
              deadline: byId('uj-deadline').value.trim() || 0,
              namaKlien: byId('uj-nama').value.trim(),
              jenisJob: byId('uj-jenis').value.trim()
            };
            btn.disabled = true;
            setModalAlert('');
            const res = await apiRequest('/api/jadwal/update', { method: 'POST', body: payload });
            btn.disabled = false;
            if (!res.ok) {
              setModalAlert(res.message || 'Gagal memperbarui jadwal.', 'error');
              return;
            }
            closeModal();
            showToast(res.message || 'Jadwal proyek diperbarui.', 'success');
            await loadJadwal();
          }
        }
      ]
    });
  }

  function openDeleteJadwalModal(project) {
    const idNum = extractIdNum(project);
    openModal({
      title: 'Hapus Proyek ' + project.id + '?',
      subtitle: 'Data foto, riwayat revisi, dan transaksi terkait proyek ini juga akan dihapus oleh engine C.',
      bodyHtml:
        '<div class="modal-info-card">' +
          '<div><div class="modal-info-label">Klien</div><div class="modal-info-value">' + escapeHtml(project.namaKlien) + '</div></div>' +
          '<div><div class="modal-info-label">Jenis Job</div><div class="modal-info-value">' + escapeHtml(project.jenisJob) + '</div></div>' +
          '<div><div class="modal-info-label">Tanggal Foto</div><div class="modal-info-value mono">' + escapeHtml(project.tglFoto) + '</div></div>' +
          '<div><div class="modal-info-label">Folder</div><div class="modal-info-value mono">' + escapeHtml(project.folder) + '</div></div>' +
        '</div>',
      actions: [
        { label: 'Batal', className: 'btn btn-secondary', onClick: closeModal },
        {
          label: 'Hapus Permanen',
          className: 'btn btn-danger',
          onClick: async function (btn) {
            btn.disabled = true;
            const res = await apiRequest('/api/jadwal/delete', { method: 'POST', body: { idProyek: idNum } });
            btn.disabled = false;
            if (!res.ok) {
              setModalAlert(res.message || 'Gagal menghapus proyek.', 'error');
              return;
            }
            closeModal();
            showToast(res.message || 'Proyek berhasil dihapus.', 'success');
            await loadJadwal();
          }
        }
      ]
    });
  }

  function parseCodeInputTokens(rawText) {
    const parts = String(rawText || '').split(/[\s,;]+/);
    const tokens = [];
    parts.forEach(function (part) {
      const clean = part.trim();
      if (clean) {
        tokens.push(clean);
      }
    });
    return tokens;
  }

  function getSelectedCodeSet() {
    const input = byId('input-sortir-kode');
    const tokens = parseCodeInputTokens(input ? input.value : '');
    const set = new Set();
    tokens.forEach(function (t) {
      set.add(t.toUpperCase());
    });
    return set;
  }

  function toggleFotoCodeSelection(kodeFoto, idProyekNum) {
    const input = byId('input-sortir-kode');
    if (!input) {
      return;
    }
    const targetUpper = String(kodeFoto || '').trim().toUpperCase();
    if (!targetUpper) {
      return;
    }

    const selectSortir = byId('select-sortir-proyek');
    if (selectSortir && idProyekNum) {
      selectSortir.value = String(idProyekNum);
    }

    const tokens = parseCodeInputTokens(input.value);
    const exists = tokens.some(function (t) {
      return t.toUpperCase() === targetUpper;
    });

    let nextTokens;
    if (exists) {
      nextTokens = tokens.filter(function (t) {
        return t.toUpperCase() !== targetUpper;
      });
    } else {
      nextTokens = tokens.concat([String(kodeFoto).trim()]);
    }
    input.value = nextTokens.join(', ');
    syncContactSheetHighlights();
  }

  function syncContactSheetHighlights() {
    const selectedSet = getSelectedCodeSet();
    const clearBtn = byId('btn-clear-selection');
    if (clearBtn) {
      clearBtn.hidden = selectedSet.size === 0;
    }
    const cards = document.querySelectorAll('#contact-sheet-grid .photo-frame');
    cards.forEach(function (card) {
      const kode = String(card.dataset.kode || '').toUpperCase();
      const isPicked = selectedSet.has(kode);
      card.classList.toggle('is-selected', isPicked);
      const chip = card.querySelector('.frame-picked-chip');
      if (chip) {
        chip.hidden = !isPicked;
      }
    });
  }

  function appendCacheBust(url, ts) {
    const base = String(url || '');
    if (!base) {
      return '';
    }
    return base + (base.indexOf('?') !== -1 ? '&' : '?') + 't=' + ts;
  }

  function formatFotoTanggal(value) {
    const clean = String(value === null || value === undefined ? '' : value).trim();
    if (!clean || clean === '0' || clean === '-') {
      return '-';
    }
    return clean;
  }

  function formatFotoUkuran(value) {
    const raw = String(value === null || value === undefined ? '' : value).trim();
    if (!raw || raw === '0' || raw === '-') {
      return '-';
    }
    const num = parseInt(raw.replace(/[^\d]/g, ''), 10);
    if (Number.isNaN(num) || num <= 0) {
      return '-';
    }
    if (/kb|mb/i.test(raw)) {
      return raw;
    }
    return num + ' KB';
  }

  function normalizeFolderPathKey(pathStr) {
    return String(pathStr || '').trim().replace(/\\/g, '/').replace(/\/+$/, '').toLowerCase();
  }

  function getActiveProjectFolder(responseFolder) {
    if (!state.fotoCatalogProject || state.fotoCatalogProject === '0') {
      return '-';
    }
    const fromRes = String(responseFolder || '').trim();
    if (fromRes && fromRes !== '-') {
      return fromRes;
    }
    const targetId = Number(state.fotoCatalogProject);
    const proj = (state.projects || []).find(function (p) {
      return extractIdNum(p) === targetId;
    });
    if (proj && proj.folderSumber) {
      const fromProj = String(proj.folderSumber).trim();
      if (fromProj && fromProj !== '-') {
        return fromProj;
      }
    }
    return '-';
  }

  function updateFolderLinkBar(forceInputSync) {
    const displayEl = byId('foto-folder-aktif');
    const inputEl = byId('input-folder-sumber');
    const btnPilih = byId('btn-pilih-folder');
    const btnHubungkan = byId('btn-hubungkan-folder');
    const btnScanUlang = byId('btn-scan-ulang-folder');
    if (!displayEl || !inputEl || !btnPilih || !btnHubungkan || !btnScanUlang) {
      return;
    }

    if (!state.fotoCatalogProject || state.fotoCatalogProject === '0') {
      displayEl.textContent = 'Pilih proyek spesifik untuk menghubungkan folder sumber eksternal.';
      displayEl.classList.remove('is-linked');
      displayEl.title = '';
      inputEl.disabled = true;
      inputEl.value = '';
      delete inputEl.dataset.userEdited;
      inputEl.dataset.syncedProject = '0';
      btnPilih.disabled = true;
      btnHubungkan.disabled = true;
      btnScanUlang.hidden = true;
      btnScanUlang.disabled = true;
      return;
    }

    const activePath = getActiveProjectFolder(state.fotoFolderSumber);
    const isLinked = Boolean(activePath && activePath !== '-');
    const currentProjectKey = String(state.fotoCatalogProject);
    const projectChanged = inputEl.dataset.syncedProject !== currentProjectKey;

    if (projectChanged) {
      delete inputEl.dataset.userEdited;
      inputEl.dataset.syncedProject = currentProjectKey;
    }

    inputEl.disabled = state.fotoFolderBusy;
    btnPilih.disabled = state.fotoFolderBusy;
    btnHubungkan.disabled = state.fotoFolderBusy;

    if (!isLinked) {
      displayEl.textContent = 'Belum terhubung: pilih folder foto di komputer lalu klik Hubungkan & Scan';
      displayEl.classList.remove('is-linked');
      displayEl.title = '';
      btnScanUlang.hidden = true;
      btnScanUlang.disabled = true;
      if (!inputEl.dataset.userEdited || forceInputSync) {
        inputEl.value = '';
      }
    } else {
      displayEl.textContent = activePath;
      displayEl.classList.add('is-linked');
      displayEl.title = activePath;
      btnScanUlang.hidden = false;
      btnScanUlang.disabled = state.fotoFolderBusy;
      if (!inputEl.dataset.userEdited || forceInputSync || projectChanged) {
        inputEl.value = activePath;
      }
    }
  }

  async function handlePilihFolder() {
    if (state.fotoFolderBusy) {
      return;
    }
    if (!state.fotoCatalogProject || state.fotoCatalogProject === '0') {
      showToast('Pilih proyek spesifik terlebih dahulu untuk menghubungkan folder sumber.', 'warning');
      return;
    }

    const btnPilih = byId('btn-pilih-folder');
    const btnHubungkan = byId('btn-hubungkan-folder');
    const btnScanUlang = byId('btn-scan-ulang-folder');
    const inputEl = byId('input-folder-sumber');

    state.fotoFolderBusy = true;
    if (btnPilih) {
      btnPilih.disabled = true;
      btnPilih.textContent = 'Memilih...';
    }
    if (btnHubungkan) {
      btnHubungkan.disabled = true;
    }
    if (btnScanUlang) {
      btnScanUlang.disabled = true;
    }

    const res = await apiRequest('/api/foto/pilih-folder', { method: 'POST', body: {} });

    state.fotoFolderBusy = false;
    if (btnPilih) {
      btnPilih.textContent = 'Pilih Folder...';
    }
    updateFolderLinkBar();

    if (!res.ok) {
      showToast(res.message || 'Gagal membuka dialog pilih folder.', 'error');
      return;
    }
    if (res.canceled || !res.path) {
      return;
    }

    const pickedPath = String(res.path).trim();
    if (inputEl) {
      inputEl.value = pickedPath;
      delete inputEl.dataset.userEdited;
    }

    const prevNorm = state.fotoFolderSumber && state.fotoFolderSumber !== '-'
      ? normalizeFolderPathKey(state.fotoFolderSumber)
      : '';
    const nextNorm = normalizeFolderPathKey(pickedPath);
    const shouldReplace = !prevNorm || prevNorm !== nextNorm;

    await handleHubungkanFolder(shouldReplace);
  }

  async function handleHubungkanFolder(replaceExisting) {
    if (state.fotoFolderBusy) {
      return;
    }
    const idProyek = state.fotoCatalogProject;
    const inputEl = byId('input-folder-sumber');
    const folderPath = inputEl ? inputEl.value.trim() : '';

    if (!idProyek || idProyek === '0') {
      showToast('Pilih proyek spesifik terlebih dahulu untuk menghubungkan folder sumber.', 'warning');
      return;
    }
    if (!folderPath) {
      showToast('Masukkan path folder sumber atau klik "Pilih Folder..." terlebih dahulu.', 'warning');
      if (inputEl) {
        inputEl.focus();
      }
      return;
    }

    const btnPilih = byId('btn-pilih-folder');
    const btnHubungkan = byId('btn-hubungkan-folder');
    const btnScanUlang = byId('btn-scan-ulang-folder');

    state.fotoFolderBusy = true;
    if (btnPilih) {
      btnPilih.disabled = true;
    }
    if (btnHubungkan) {
      btnHubungkan.disabled = true;
      if (replaceExisting) {
        btnHubungkan.textContent = 'Memindai...';
      }
    }
    if (btnScanUlang) {
      btnScanUlang.disabled = true;
      if (!replaceExisting) {
        btnScanUlang.textContent = 'Memindai...';
      }
    }

    const res = await apiRequest('/api/foto/hubungkan-folder', {
      method: 'POST',
      body: {
        idProyek: idProyek,
        folderPath: folderPath,
        replaceExisting: Boolean(replaceExisting)
      }
    });

    state.fotoFolderBusy = false;
    if (btnHubungkan) {
      btnHubungkan.textContent = 'Hubungkan & Scan';
    }
    if (btnScanUlang) {
      btnScanUlang.textContent = 'Scan Ulang';
    }

    if (!res.ok) {
      updateFolderLinkBar();
      showToast(res.message || 'Gagal menghubungkan dan memindai folder sumber.', 'error');
      return;
    }

    if (inputEl) {
      delete inputEl.dataset.userEdited;
    }

    const lap = res.laporan || {};
    state.fotoFolderSumber = lap.folderSumber || res.folderSumber || folderPath;

    let summaryMsg = res.message || 'Folder sumber berhasil dihubungkan dan dipindai.';
    if (lap.fotoDitambahkan !== undefined && lap.fotoDitambahkan !== '') {
      const skipInfo = (lap.duplikatDilewati !== undefined && String(lap.duplikatDilewati) !== '' && String(lap.duplikatDilewati) !== '0')
        ? ' (' + lap.duplikatDilewati + ' sudah ada)'
        : '';
      summaryMsg = lap.fotoDitambahkan + ' foto diimpor dari folder eksternal' + skipInfo + '.';
    }
    showToast(summaryMsg, 'success');

    await refreshProjectCache();
    updateFolderLinkBar(true);
    await loadFotoKatalog();
    if (state.fotoSubTab === 'ringkasan') {
      await loadFotoRingkasan();
    }
  }

  function renderContactSheetLoading() {
    const grid = byId('contact-sheet-grid');
    const meta = byId('contact-sheet-meta');
    const pagEl = byId('contact-sheet-pagination');
    if (meta) {
      meta.textContent = 'Memuat katalog dari engine C...';
    }
    if (pagEl) {
      pagEl.hidden = true;
      pagEl.innerHTML = '';
    }
    if (!grid) {
      return;
    }
    grid.innerHTML = [1, 2, 3, 4, 5, 6].map(function () {
      return '<div class="skeleton-frame" aria-hidden="true">' +
        '<div class="skeleton-line skeleton-line-sm"></div>' +
        '<div class="skeleton-media"></div>' +
        '<div class="skeleton-line"></div>' +
        '<div class="skeleton-line skeleton-line-sm"></div>' +
      '</div>';
    }).join('');
  }

  function buildFullResUrl(item) {
    const projNum = item.idProyekNum || extractIdNum(item.idProyek) || state.fotoCatalogProject || '';
    const base = item.previewMasterUrl ||
      ('/api/foto/preview?idProyek=' + encodeURIComponent(projNum) +
        '&zone=master&file=' + encodeURIComponent(item.namaFile || '') + '&thumb=1');
    if (base.indexOf('thumb=1') !== -1) {
      return base.replace('thumb=1', 'thumb=0');
    }
    return base + (base.indexOf('?') !== -1 ? '&' : '?') + 'thumb=0';
  }

  function updateLightboxView() {
    const item = state.lightboxItems[state.lightboxIndex];
    if (!item) {
      return;
    }
    const img = byId('lightbox-img');
    const title = byId('lightbox-title');
    const meta = byId('lightbox-meta');
    const prevBtn = byId('lightbox-prev');
    const nextBtn = byId('lightbox-next');
    const pickBtn = byId('lightbox-toggle-pick');

    if (title) {
      title.textContent = 'Lightbox Full-Res Preview (thumb=0) · #' + (item.kodeFoto || '');
    }
    if (meta) {
      meta.textContent = (item.namaFile || '-') + ' · ' + formatFotoUkuran(item.ukuranKB) + ' · ' + formatFotoTanggal(item.tanggalFile) + ' · ' + (item.idProyek || '');
    }
    if (img) {
      img.src = buildFullResUrl(item);
      img.alt = 'Pratinjau penuh ' + (item.namaFile || item.kodeFoto || '');
    }
    if (prevBtn) {
      prevBtn.disabled = state.lightboxIndex <= 0;
    }
    if (nextBtn) {
      nextBtn.disabled = state.lightboxIndex >= state.lightboxItems.length - 1;
    }
    if (pickBtn) {
      const selected = getSelectedCodeSet().has(String(item.kodeFoto || '').toUpperCase());
      pickBtn.textContent = selected ? 'Dipilih untuk Sortir (Klik untuk Batal)' : 'Pilih untuk Sortir';
    }
  }

  function openLightboxForFoto(idFoto) {
    const previewable = (state.fotoCatalogItems || []).filter(function (it) {
      const fmt = String(it.format || '').toUpperCase();
      return (fmt === 'JPG' || fmt === 'JPEG') && it.hasMaster;
    });
    const idx = previewable.findIndex(function (it) {
      return String(it.idFoto) === String(idFoto);
    });
    if (idx === -1) {
      return;
    }
    state.lightboxItems = previewable;
    state.lightboxIndex = idx;
    updateLightboxView();
    byId('lightbox-backdrop').hidden = false;
  }

  function closeLightbox() {
    const backdrop = byId('lightbox-backdrop');
    const img = byId('lightbox-img');
    if (backdrop) {
      backdrop.hidden = true;
    }
    if (img) {
      img.src = '';
    }
    state.lightboxIndex = -1;
  }

  function renderContactSheet(items) {
    const grid = byId('contact-sheet-grid');
    const meta = byId('contact-sheet-meta');
    const kicker = document.querySelector('.contact-sheet-kicker');
    const selectedSet = getSelectedCodeSet();
    const hasActiveFilter = Boolean(String(state.fotoSearchQuery || '').trim()) ||
      state.fotoFilterCatalogFormat !== '0' ||
      state.fotoFilterCatalogStatus !== '0';

    if (kicker) {
      if (!state.fotoCatalogProject || state.fotoCatalogProject === '0') {
        kicker.textContent = 'FILM CONTACT SHEET · SEMUA PROYEK';
      } else if (!state.fotoFolderSumber || state.fotoFolderSumber === '-') {
        kicker.textContent = 'FILM CONTACT SHEET · BELUM TERHUBUNG';
      } else {
        const parts = String(state.fotoFolderSumber).replace(/\\/g, '/').split('/').filter(Boolean);
        const leaf = parts.length > 0 ? parts[parts.length - 1].toUpperCase() : 'FOLDER';
        kicker.textContent = 'FILM CONTACT SHEET · ' + leaf;
      }
    }

    const totalCount = items.length;
    const limit = Math.max(24, state.fotoVisibleLimit || 24);
    const visibleItems = items.slice(0, limit);

    if (hasActiveFilter) {
      meta.textContent = totalCount + ' frame cocok (filter & urut engine C)';
    } else if (totalCount > visibleItems.length) {
      meta.textContent = 'Menampilkan ' + visibleItems.length + ' dari ' + totalCount + ' frame (thumbnail ringan aktif)';
    } else {
      meta.textContent = totalCount + ' frame terdaftar di katalog engine C';
    }

    const pagEl = byId('contact-sheet-pagination');
    if (totalCount === 0) {
      if (pagEl) {
        pagEl.hidden = true;
        pagEl.innerHTML = '';
      }
      if (state.fotoCatalogProject && state.fotoCatalogProject !== '0' && !hasActiveFilter) {
        grid.innerHTML =
          '<div class="darkroom-onboarding">' +
            '<div class="darkroom-onboarding-icon" aria-hidden="true">' +
              '<svg width="30" height="30" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round">' +
                '<circle cx="12" cy="12" r="9"/>' +
                '<line x1="14.31" y1="8" x2="20.05" y2="17.94"/>' +
                '<line x1="9.69" y1="8" x2="21.17" y2="8"/>' +
                '<line x1="7.38" y1="12" x2="13.12" y2="2.06"/>' +
                '<line x1="9.69" y1="16" x2="3.95" y2="6.06"/>' +
                '<line x1="14.31" y1="16" x2="2.83" y2="16"/>' +
                '<line x1="16.62" y1="12" x2="10.88" y2="21.94"/>' +
              '</svg>' +
            '</div>' +
            '<div class="darkroom-onboarding-title">Folder Foto Proyek Belum Terhubung</div>' +
            '<p class="darkroom-onboarding-desc">Proyek ini belum memiliki katalog foto. Pilih folder foto di komputer untuk memindai dan menampilkannya otomatis.</p>' +
            '<button type="button" class="btn btn-primary" data-action="quick-pilih-folder">Pilih Folder Foto dari Komputer</button>' +
          '</div>';
      } else {
        grid.innerHTML = '<div class="darkroom-empty">Tidak ada file foto yang cocok dengan filter atau pencarian tersebut.</div>';
      }
      syncContactSheetHighlights();
      return;
    }

    const cardsHtml = visibleItems.map(function (item) {
      const formatUpper = String(item.format || '').toUpperCase();
      const isJpg = formatUpper === 'JPG' || formatUpper === 'JPEG';
      const isPicked = selectedSet.has(String(item.kodeFoto || '').toUpperCase());
      const statusLower = String(item.status || '').toLowerCase();
      const statusCls = statusLower.includes('selected')
        ? 'is-selected-edit'
        : statusLower.includes('revisi')
          ? 'is-revisi'
          : '';
      const projNum = item.idProyekNum || extractIdNum(item.idProyek) || state.fotoCatalogProject || '';
      const rawPreviewUrl = item.previewMasterUrl ||
        ('/api/foto/preview?idProyek=' + encodeURIComponent(projNum) +
          '&zone=master&file=' + encodeURIComponent(item.namaFile || '') + '&thumb=1');
      const previewSrc = rawPreviewUrl.indexOf('thumb=') === -1
        ? rawPreviewUrl + (rawPreviewUrl.indexOf('?') !== -1 ? '&' : '?') + 'thumb=1'
        : rawPreviewUrl;
      const tglText = formatFotoTanggal(item.tanggalFile);
      const kbText = formatFotoUkuran(item.ukuranKB);

      let mediaHtml;
      let zoomBtnHtml = '';
      if (isJpg && item.hasMaster) {
        mediaHtml =
          '<img src="' + escapeHtml(previewSrc) + '" alt="Frame ' + escapeHtml(item.kodeFoto) + '" width="420" height="315" loading="lazy" decoding="async" data-fallback-master="1">' +
          '<div class="frame-raw-card" hidden>' +
            '<div class="frame-raw-tag mono">JPG PREVIEW</div>' +
            '<div class="frame-raw-note">' + escapeHtml(item.namaFile) + '</div>' +
          '</div>';
        zoomBtnHtml = '<button type="button" class="frame-zoom-btn" data-action="zoom-foto" data-id-foto="' + escapeHtml(item.idFoto) + '" title="Lihat resolusi penuh (thumb=0)" aria-label="Zoom foto ' + escapeHtml(item.namaFile) + '">Zoom</button>';
      } else {
        const tag = isJpg ? 'JPG · KATALOG' : 'RAW NEGATIVE';
        const note = item.hasMaster ? 'File master tersedia' : 'Master belum ada di disk';
        mediaHtml =
          '<div class="frame-raw-card">' +
            '<svg width="26" height="26" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.6" aria-hidden="true">' +
              '<rect x="3" y="4" width="18" height="16" rx="2"/>' +
              '<path d="M7 4V20M17 4V20M3 9H7M3 15H7M17 9H21M17 15H21"/>' +
              '<circle cx="12" cy="12" r="2.2"/>' +
            '</svg>' +
            '<div class="frame-raw-tag mono">' + escapeHtml(tag) + '</div>' +
            '<div class="frame-raw-note">' + escapeHtml(note) + '</div>' +
          '</div>';
      }

      const projectTag = state.fotoCatalogProject === '0'
        ? '<span class="frame-format mono">' + escapeHtml(item.idProyek) + '</span>'
        : '';

      return '<div class="photo-frame' + (isPicked ? ' is-selected' : '') + '" data-kode="' + escapeHtml(item.kodeFoto) + '" data-proyek-num="' + escapeHtml(item.idProyekNum) + '" tabindex="0" role="button" aria-label="Pilih frame ' + escapeHtml(item.kodeFoto) + '">' +
        '<div class="frame-rebate">' +
          '<span class="frame-code mono">#' + escapeHtml(item.kodeFoto) + '</span>' +
          '<div class="frame-badges">' +
            projectTag +
            '<span class="frame-format mono ' + (isJpg ? 'is-jpg' : 'is-raw') + '">' + escapeHtml(formatUpper) + '</span>' +
          '</div>' +
        '</div>' +
        '<div class="frame-media">' +
          mediaHtml +
          '<span class="frame-picked-chip"' + (isPicked ? '' : ' hidden') + '>Dipilih</span>' +
          zoomBtnHtml +
        '</div>' +
        '<div class="frame-footer">' +
          '<div class="frame-filename mono" title="' + escapeHtml(item.namaFile) + '">' + escapeHtml(item.namaFile) + '</div>' +
          '<div class="frame-exif mono"><span>' + escapeHtml(tglText) + '</span><span>' + escapeHtml(kbText) + '</span></div>' +
          '<div class="frame-footer-row">' +
            '<span class="frame-status ' + statusCls + '">' + escapeHtml(item.status) + '</span>' +
            '<button type="button" class="frame-delete-btn" data-action="hapus-foto" data-id-foto="' + escapeHtml(item.idFoto) + '" data-nama-file="' + escapeHtml(item.namaFile) + '" title="Hapus dari katalog" aria-label="Hapus ' + escapeHtml(item.namaFile) + '">' +
              '<svg width="13" height="13" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round" aria-hidden="true">' +
                '<polyline points="3 6 5 6 21 6"/>' +
                '<path d="M19 6l-1 14a2 2 0 0 1-2 2H8a2 2 0 0 1-2-2L5 6"/>' +
                '<path d="M10 11v6M14 11v6"/>' +
              '</svg>' +
            '</button>' +
          '</div>' +
        '</div>' +
      '</div>';
    }).join('');

    const remaining = totalCount - visibleItems.length;
    if (pagEl) {
      if (remaining > 0) {
        const nextStep = Math.min(24, remaining);
        pagEl.innerHTML =
          '<span class="contact-pagination-info mono">Menampilkan ' + visibleItems.length + ' / ' + totalCount + ' frame (gulir grid 3x2 di atas)</span>' +
          '<div class="contact-pagination-actions">' +
            '<button type="button" class="btn-darkroom-ghost" data-action="load-more-foto">Muat ' + nextStep + ' Frame Berikutnya</button>' +
            '<button type="button" class="btn-darkroom-ghost" data-action="show-all-foto">Tampilkan Semua (' + totalCount + ')</button>' +
          '</div>';
        pagEl.hidden = false;
      } else if (totalCount > 6) {
        pagEl.innerHTML =
          '<span class="contact-pagination-info mono">Total ' + totalCount + ' frame · Gulir di dalam kotak 3x2 untuk melihat seluruh foto</span>';
        pagEl.hidden = false;
      } else {
        pagEl.innerHTML = '';
        pagEl.hidden = true;
      }
    }

    grid.innerHTML = cardsHtml;

    grid.querySelectorAll('img[data-fallback-master]').forEach(function (img) {
      img.addEventListener('error', function () {
        img.hidden = true;
        if (img.nextElementSibling) {
          img.nextElementSibling.hidden = false;
        }
      });
    });

    syncContactSheetHighlights();
  }

  async function loadFotoKatalog() {
    renderContactSheetLoading();
    const idProyek = state.fotoCatalogProject || '0';
    const query = 'idProyek=' + encodeURIComponent(idProyek) +
      '&sort=' + encodeURIComponent(state.fotoSortMode || '1') +
      '&format=' + encodeURIComponent(state.fotoFilterCatalogFormat || '0') +
      '&status=' + encodeURIComponent(state.fotoFilterCatalogStatus || '0') +
      '&q=' + encodeURIComponent(state.fotoSearchQuery || '');
    const res = await apiRequest('/api/foto/katalog?' + query);
    if (!res.ok) {
      state.fotoFolderSumber = getActiveProjectFolder('');
      updateFolderLinkBar();
      byId('contact-sheet-grid').innerHTML = '<div class="darkroom-empty">' + escapeHtml(res.message || 'Gagal memuat katalog foto.') + '</div>';
      return;
    }
    state.fotoCatalogItems = Array.isArray(res.items) ? res.items : [];
    state.fotoFolderSumber = getActiveProjectFolder(res.folderSumber);
    updateFolderLinkBar();
    renderContactSheet(state.fotoCatalogItems);
  }

  function openSortirResultModal() {
    const backdrop = byId('sortir-result-backdrop');
    const section = byId('sortir-result-section');
    if (backdrop && section && state.fotoLastSortir) {
      section.hidden = false;
      backdrop.hidden = false;
    }
  }

  function closeSortirResultModal() {
    const backdrop = byId('sortir-result-backdrop');
    const section = byId('sortir-result-section');
    if (backdrop) {
      backdrop.hidden = true;
    }
    if (section) {
      section.hidden = true;
    }
  }

  function renderSortirResult(res) {
    const backdrop = byId('sortir-result-backdrop');
    const section = byId('sortir-result-section');
    const reopenBtn = byId('btn-open-sortir-result');
    const laporanGrid = byId('sortir-laporan-grid');
    const previewBlock = byId('sortir-preview-block');
    const previewStrip = byId('sortir-preview-strip');
    const tbody = byId('tbody-sortir-terpilih');

    if (!res || !res.laporan) {
      if (backdrop) {
        backdrop.hidden = true;
      }
      section.hidden = true;
      if (reopenBtn) {
        reopenBtn.hidden = true;
      }
      return;
    }

    state.fotoLastSortir = res;
    section.hidden = false;
    if (backdrop) {
      backdrop.hidden = false;
    }
    if (reopenBtn) {
      reopenBtn.hidden = false;
    }

    const lap = res.laporan || {};
    const statItems = [
      { label: 'Proyek', value: lap.proyek || '-', wide: true, meta: true }
    ];
    if (lap.folderSumber) {
      statItems.push({ label: 'Folder Sumber', value: lap.folderSumber, wide: true, meta: true });
    }
    statItems.push(
      { label: 'Filter Format', value: lap.filterFormat || '-', mono: true },
      { label: 'Kode Unik Diproses', value: lap.kodeUnik || '0', num: true },
      { label: 'Duplikat Dihapus', value: lap.duplikatDihapus || '0', num: true },
      { label: 'Kuota Paket', value: lap.kuotaPaket || '-', num: true },
      { label: 'Foto Cocok', value: lap.fotoCocok || '0', num: true, accent: 'optical' },
      { label: 'File Fisik Tersalin', value: lap.fileFisikTersalin || '0', num: true, accent: 'sage' },
      { label: 'Master Belum Ada', value: lap.masterBelumAda || '0', num: true },
      { label: 'Kode Tidak Ditemukan', value: lap.kodeTidakDitemukan || '-', wide: true, mono: true }
    );

    laporanGrid.innerHTML = statItems.map(function (st) {
      const tileCls = [
        'stat-tile',
        st.meta ? 'stat-tile-meta' : '',
        st.wide ? 'stat-tile-wide' : '',
        st.accent ? 'stat-tile-accent-' + st.accent : ''
      ].filter(Boolean).join(' ');
      const valCls = st.num
        ? 'stat-tile-value-num mono'
        : 'stat-tile-value' + (st.mono || st.meta ? ' mono' : '');
      return '<div class="' + tileCls + '" title="' + escapeHtml(st.value) + '">' +
        '<div class="stat-tile-label">' + escapeHtml(st.label) + '</div>' +
        '<div class="' + valCls + '">' + escapeHtml(st.value) + '</div>' +
      '</div>';
    }).join('');

    const terpilih = Array.isArray(res.terpilih) ? res.terpilih : [];
    const copiedJpgs = terpilih.filter(function (item) {
      const fmt = String(item.format || '').toUpperCase();
      const st = String(item.statusSalin || '');
      return (fmt === 'JPG' || fmt === 'JPEG') && st.includes('Tersalin');
    });

    const ts = Date.now();
    if (copiedJpgs.length > 0) {
      previewBlock.hidden = false;
      previewStrip.innerHTML = copiedJpgs.map(function (item) {
        const basePreview = item.previewUrl ||
          ('/api/foto/preview?idProyek=' + encodeURIComponent(state.fotoLastSortirProjectId || '') +
            '&zone=selected&file=' + encodeURIComponent(item.namaFile || '') + '&thumb=1');
        const thumbBase = basePreview.indexOf('thumb=') === -1
          ? basePreview + (basePreview.indexOf('?') !== -1 ? '&' : '?') + 'thumb=1'
          : basePreview;
        const imgSrc = appendCacheBust(thumbBase, ts);
        return '<div class="selected-thumb-card">' +
          '<div class="selected-thumb-media">' +
            '<img src="' + escapeHtml(imgSrc) + '" alt="' + escapeHtml(item.namaFile) + '" width="64" height="48" loading="lazy" decoding="async">' +
          '</div>' +
          '<div class="selected-thumb-meta">' +
            '<div class="selected-thumb-code mono">#' + escapeHtml(item.kodeFoto) + ' · ' + renderStatusPill('Tersalin Fisik') + '</div>' +
            '<div class="selected-thumb-file mono" title="' + escapeHtml(item.tujuan) + '">' + escapeHtml(item.namaFile) + '</div>' +
          '</div>' +
        '</div>';
      }).join('');
    } else {
      previewBlock.hidden = true;
      previewStrip.innerHTML = '';
    }

    if (terpilih.length === 0) {
      tbody.innerHTML = '<tr><td colspan="6" class="table-empty">Tidak ada file foto yang cocok dengan kode dan filter format tersebut.</td></tr>';
    } else {
      tbody.innerHTML = terpilih.map(function (item) {
        return '<tr>' +
          '<td class="mono">' + escapeHtml(item.idFoto) + '</td>' +
          '<td class="mono cell-primary">#' + escapeHtml(item.kodeFoto) + '</td>' +
          '<td class="mono">' + escapeHtml(item.namaFile) + '</td>' +
          '<td class="mono">' + escapeHtml(item.format) + '</td>' +
          '<td>' + renderStatusPill(item.statusSalin) + '</td>' +
          '<td class="mono">' + escapeHtml(item.tujuan) + '</td>' +
        '</tr>';
      }).join('');
    }
  }

  async function executeSortir(payload) {
    state.fotoLastSortirProjectId = String(payload.idProyek || '');
    const btn = byId('btn-run-sortir');
    btn.disabled = true;
    const res = await apiRequest('/api/foto/sortir', { method: 'POST', body: payload });
    btn.disabled = false;

    if (res.needsConfirm === 'kuota') {
      openModal({
        title: 'Kuota Foto Paket Terlampaui',
        subtitle: 'Engine C menahan proses sortir sampai Anda memberi konfirmasi.',
        bodyHtml:
          '<div class="modal-info-card">' +
            '<div><div class="modal-info-label">Proyek Target</div><div class="modal-info-value mono">ID ' + escapeHtml(payload.idProyek) + '</div></div>' +
            '<div><div class="modal-info-label">Filter Format</div><div class="modal-info-value mono">' + escapeHtml(payload.filterFormat) + '</div></div>' +
          '</div>' +
          '<div class="form-group">' +
            '<div class="form-label">Daftar Kode Diminta</div>' +
            '<div class="inline-code">' + escapeHtml(payload.daftarKode) + '</div>' +
          '</div>',
        actions: [
          { label: 'Batal', className: 'btn btn-secondary', onClick: closeModal },
          {
            label: 'Tetap Lanjutkan Sortir',
            className: 'btn btn-amber',
            onClick: async function (confirmBtn) {
              confirmBtn.disabled = true;
              const nextPayload = Object.assign({}, payload, { konfirmasiKuota: true });
              const confirmRes = await apiRequest('/api/foto/sortir', { method: 'POST', body: nextPayload });
              confirmBtn.disabled = false;
              if (!confirmRes.ok) {
                setModalAlert(confirmRes.message || 'Gagal menjalankan sortir.', 'error');
                return;
              }
              closeModal();
              showToast(confirmRes.message || 'Sortir selesai dijalankan.', 'success');
              renderSortirResult(confirmRes);
              await loadFotoKatalog();
            }
          }
        ],
        onOpen: function () {
          setModalAlert(res.warning || res.message || 'PERINGATAN KUOTA: Jumlah kode unik melebihi kuota paket.', 'warning');
        }
      });
      return;
    }

    if (!res.ok) {
      showToast(res.message || 'Sortir foto gagal dijalankan.', 'error');
      return;
    }

    showToast(res.message || 'Sortir otomatis selesai.', 'success');
    renderSortirResult(res);
    await loadFotoKatalog();
  }

  function openTambahFotoModal() {
    const projects = state.projects || [];
    if (projects.length === 0) {
      showToast('Buat proyek jadwal terlebih dahulu sebelum menambah katalog foto.', 'warning');
      return;
    }
    const defaultProjId = (state.fotoCatalogProject && state.fotoCatalogProject !== '0')
      ? state.fotoCatalogProject
      : String(extractIdNum(projects[0]));

    const projOptions = projects.map(function (p) {
      const idNum = String(extractIdNum(p));
      const sel = idNum === defaultProjId ? ' selected' : '';
      return '<option value="' + escapeHtml(idNum) + '"' + sel + '>' + escapeHtml(p.id + ' · ' + p.namaKlien) + '</option>';
    }).join('');

    openModal({
      title: 'Tambah File Foto ke Katalog',
      subtitle: 'Daftarkan file master baru ke data/foto.txt melalui engine C.',
      bodyHtml:
        '<div class="form-group">' +
          '<label class="form-label" for="tf-proyek">Proyek</label>' +
          '<select id="tf-proyek" class="input-select">' + projOptions + '</select>' +
        '</div>' +
        '<div class="form-grid-2">' +
          '<div class="form-group">' +
            '<label class="form-label" for="tf-kode">Kode Foto</label>' +
            '<input id="tf-kode" type="text" class="input-text mono" placeholder="Misal: 0512" required>' +
          '</div>' +
          '<div class="form-group">' +
            '<label class="form-label" for="tf-format">Format File</label>' +
            '<select id="tf-format" class="input-select">' +
              '<option value="JPG">JPG</option>' +
              '<option value="RAW">RAW</option>' +
            '</select>' +
          '</div>' +
        '</div>' +
        '<div class="form-group">' +
          '<label class="form-label" for="tf-nama">Nama File</label>' +
          '<input id="tf-nama" type="text" class="input-text mono" placeholder="Misal: IMG_0512.JPG" required>' +
        '</div>' +
        '<div class="form-grid-2">' +
          '<div class="form-group">' +
            '<label class="form-label" for="tf-tgl">Tanggal File (YYYYMMDD, 0=hari ini)</label>' +
            '<input id="tf-tgl" type="text" inputmode="numeric" maxlength="8" class="input-text mono" value="0" placeholder="0 atau YYYYMMDD">' +
          '</div>' +
          '<div class="form-group">' +
            '<label class="form-label" for="tf-kb">Ukuran KB</label>' +
            '<input id="tf-kb" type="number" min="0" class="input-text mono" value="0" placeholder="0">' +
          '</div>' +
        '</div>',
      actions: [
        { label: 'Batal', className: 'btn btn-secondary', onClick: closeModal },
        {
          label: 'Tambahkan Foto',
          className: 'btn btn-primary',
          onClick: async function (btn) {
            const tglRaw = byId('tf-tgl').value.trim();
            const kbRaw = byId('tf-kb').value.trim();
            const payload = {
              idProyek: byId('tf-proyek').value,
              kodeFoto: byId('tf-kode').value.trim(),
              namaFile: byId('tf-nama').value.trim(),
              format: byId('tf-format').value,
              tanggalFile: tglRaw === '' ? 0 : (/^\d+$/.test(tglRaw) ? parseInt(tglRaw, 10) : tglRaw),
              ukuranKB: kbRaw === '' ? 0 : (parseInt(kbRaw, 10) || 0)
            };
            if (!payload.kodeFoto || !payload.namaFile) {
              setModalAlert('Kode foto dan nama file wajib diisi.', 'error');
              return;
            }
            btn.disabled = true;
            setModalAlert('');
            const res = await apiRequest('/api/foto/tambah', { method: 'POST', body: payload });
            btn.disabled = false;
            if (!res.ok) {
              setModalAlert(res.message || 'Gagal menambahkan foto.', 'error');
              return;
            }
            closeModal();
            showToast(res.message || 'Foto berhasil ditambahkan ke katalog.', 'success');
            if (state.fotoCatalogProject !== '0' && payload.idProyek) {
              state.fotoCatalogProject = String(payload.idProyek);
              const selFoto = byId('select-foto-proyek');
              if (selFoto) {
                selFoto.value = state.fotoCatalogProject;
              }
            }
            await loadFotoKatalog();
          }
        }
      ],
      onOpen: function () {
        const kodeEl = byId('tf-kode');
        const fmtEl = byId('tf-format');
        const namaEl = byId('tf-nama');
        let userEditedName = false;
        namaEl.addEventListener('input', function () {
          userEditedName = namaEl.value.trim() !== '';
        });
        const suggestName = function () {
          if (userEditedName) {
            return;
          }
          const k = kodeEl.value.trim().toUpperCase();
          if (k) {
            namaEl.value = 'IMG_' + k + '.' + fmtEl.value;
          }
        };
        kodeEl.addEventListener('input', suggestName);
        fmtEl.addEventListener('change', suggestName);
      }
    });
  }

  function openHapusFotoModal(idFoto, namaFile) {
    openModal({
      title: 'Hapus Foto dari Katalog?',
      subtitle: 'Penghapusan dilakukan pada data/foto.txt melalui engine C.',
      bodyHtml: '<p class="panel-desc">Yakin menghapus <strong class="mono">' + escapeHtml(namaFile) + '</strong> (ID Foto: <span class="mono">' + escapeHtml(idFoto) + '</span>)?</p>',
      actions: [
        { label: 'Batal', className: 'btn btn-secondary', onClick: closeModal },
        {
          label: 'Hapus Foto',
          className: 'btn btn-danger',
          onClick: async function (btn) {
            btn.disabled = true;
            const res = await apiRequest('/api/foto/hapus', { method: 'POST', body: { idFoto: idFoto } });
            btn.disabled = false;
            if (!res.ok) {
              setModalAlert(res.message || 'Gagal menghapus foto.', 'error');
              return;
            }
            closeModal();
            showToast(res.message || 'Foto dihapus dari katalog.', 'success');
            await loadFotoKatalog();
          }
        }
      ]
    });
  }

  async function runCariCepatFoto(idProyek, kode) {
    const box = byId('cari-result-box');
    box.innerHTML = '<div class="empty-state">Menjalankan Binary Search di engine C...</div>';
    const url = '/api/foto/cari?idProyek=' + encodeURIComponent(idProyek) + '&kode=' + encodeURIComponent(kode);
    const res = await apiRequest(url);
    if (!res.ok) {
      box.innerHTML = '<div class="modal-alert is-error" style="margin:0">' + escapeHtml(res.message || 'Pencarian gagal.') + '</div>';
      return;
    }

    const items = Array.isArray(res.items) ? res.items : [];
    if (items.length === 0) {
      box.innerHTML = '<div class="empty-state">' + escapeHtml(res.message || 'Kode foto tidak ditemukan pada proyek tersebut.') + '</div>';
      return;
    }

    box.innerHTML =
      '<div class="table-wrap">' +
        '<table class="data-table">' +
          '<thead><tr><th>ID Foto</th><th>Kode</th><th>Nama File</th><th>Format</th><th>Status</th><th>Path Master</th><th>Path Tujuan</th></tr></thead>' +
          '<tbody>' +
            items.map(function (item) {
              return '<tr>' +
                '<td class="mono">' + escapeHtml(item.idFoto) + '</td>' +
                '<td class="mono cell-primary">#' + escapeHtml(item.kodeFoto) + '</td>' +
                '<td class="mono">' + escapeHtml(item.namaFile) + '</td>' +
                '<td class="mono">' + escapeHtml(item.format) + '</td>' +
                '<td>' + renderStatusPill(item.status) + '</td>' +
                '<td class="mono">' + escapeHtml(item.pathMaster) + '</td>' +
                '<td class="mono">' + escapeHtml(item.pathTujuan) + '</td>' +
              '</tr>';
            }).join('') +
          '</tbody>' +
        '</table>' +
      '</div>';
  }

  async function loadFotoRingkasan() {
    const select = byId('select-ringkasan-proyek');
    const idProyek = select ? select.value : '';
    const statsGrid = byId('ringkasan-stats-grid');
    const tbody = byId('tbody-riwayat-sortir');
    if (!idProyek) {
      statsGrid.innerHTML = '';
      tbody.innerHTML = '<tr><td colspan="7" class="table-empty">Belum ada proyek yang dipilih.</td></tr>';
      return;
    }

    const res = await apiRequest('/api/foto/ringkasan?idProyek=' + encodeURIComponent(idProyek));
    if (!res.ok) {
      statsGrid.innerHTML = '';
      tbody.innerHTML = '<tr><td colspan="7" class="table-empty">' + escapeHtml(res.message || 'Gagal memuat ringkasan.') + '</td></tr>';
      return;
    }

    const r = res.ringkasan || {};
    const revisiNum = parseInt(r.statusRevisi, 10) || 0;
    const tiles = [
      { label: 'Proyek', value: r.proyek || '-', span: '3', kind: 'meta' },
      { label: 'Nama Folder', value: r.namaFolder || '-', span: '3', kind: 'meta-mono' },
      { label: 'Folder Sumber', value: r.folderSumber || '-', span: '6', kind: 'meta-path' },
      { label: 'Total File Foto', value: r.totalFoto || '0', span: '2', kind: 'num', accent: 'optical' },
      { label: 'Format RAW', value: r.formatRaw || '0', span: '2', kind: 'num' },
      { label: 'Format JPG', value: r.formatJpg || '0', span: '2', kind: 'num' },
      { label: 'Status Master', value: r.statusMaster || '0', span: '2', kind: 'num' },
      { label: 'Selected Edit', value: r.selectedEdit || '0', span: '2', kind: 'quota', accent: 'sage' },
      { label: 'Status Revisi', value: r.statusRevisi || '0', span: '2', kind: 'num', accent: revisiNum > 0 ? 'amber' : '' }
    ];
    statsGrid.className = 'stat-strip-grid stat-strip-ringkasan';
    statsGrid.innerHTML = tiles.map(function (t) {
      const isMeta = t.kind === 'meta' || t.kind === 'meta-mono' || t.kind === 'meta-path';
      const tileCls = [
        'stat-tile',
        'stat-tile-span-' + t.span,
        isMeta ? 'stat-tile-meta' : '',
        t.accent ? 'stat-tile-accent-' + t.accent : ''
      ].filter(Boolean).join(' ');
      let valCls = 'stat-tile-value';
      if (t.kind === 'num') {
        valCls = 'stat-tile-value-num mono';
      } else if (t.kind === 'quota') {
        valCls = 'stat-tile-value-quota mono';
      } else if (t.kind === 'meta-mono') {
        valCls = 'stat-tile-value stat-tile-value-nowrap mono';
      } else if (t.kind === 'meta-path') {
        valCls = 'stat-tile-value mono';
      } else if (t.kind === 'meta') {
        valCls = 'stat-tile-value stat-tile-value-nowrap';
      }
      return '<div class="' + tileCls + '" title="' + escapeHtml(t.value) + '">' +
        '<div class="stat-tile-label">' + escapeHtml(t.label) + '</div>' +
        '<div class="' + valCls + '">' + escapeHtml(t.value) + '</div>' +
      '</div>';
    }).join('');

    const riwayat = Array.isArray(res.riwayat) ? res.riwayat : [];
    if (riwayat.length === 0) {
      tbody.innerHTML = '<tr><td colspan="7" class="table-empty">Belum ada riwayat penyortiran untuk proyek ini.</td></tr>';
    } else {
      tbody.innerHTML = riwayat.map(function (row) {
        return '<tr>' +
          '<td class="mono">' + escapeHtml(row.tanggal) + '</td>' +
          '<td class="mono">' + escapeHtml(row.filter) + '</td>' +
          '<td class="mono">' + escapeHtml(row.kodeUnik) + '</td>' +
          '<td class="mono">' + escapeHtml(row.duplikat) + '</td>' +
          '<td class="mono">' + escapeHtml(row.cocok) + '</td>' +
          '<td class="mono">' + escapeHtml(row.tersalinFisik) + '</td>' +
          '<td class="mono">' + escapeHtml(row.tidakDitemukan) + '</td>' +
        '</tr>';
      }).join('');
    }
  }

  function switchFotoSubTab(subtab) {
    state.fotoSubTab = subtab;
    document.querySelectorAll('.subtab-btn').forEach(function (btn) {
      const active = btn.dataset.subtab === subtab;
      btn.classList.toggle('is-active', active);
      btn.setAttribute('aria-selected', active ? 'true' : 'false');
    });
    byId('foto-panel-contact').hidden = subtab !== 'contact';
    byId('foto-panel-cari').hidden = subtab !== 'cari';
    byId('foto-panel-ringkasan').hidden = subtab !== 'ringkasan';

    if (subtab === 'ringkasan') {
      loadFotoRingkasan();
    }
  }

  async function loadFotoView() {
    await refreshProjectCache();
    updateFolderLinkBar();
    await loadFotoKatalog();
    if (state.fotoSubTab === 'ringkasan') {
      await loadFotoRingkasan();
    }
  }

  function showEditingGuardBanner(title, message) {
    const banner = byId('editing-alert-banner');
    byId('editing-alert-title').textContent = title || 'Validasi Pelunasan Engine C';
    byId('editing-alert-text').textContent = message || '';
    banner.hidden = false;
  }

  function renderRevisiSummaryCard(res) {
    const box = byId('editing-revisi-summary');
    const grid = byId('editing-revisi-summary-grid');
    const summary = res.ringkasan || res.hasil || res.summary || res;
    if (!summary || (!summary.fotoDitandai && !summary.fileFisikTersalin && !summary.biayaTambahan && !summary.kodeTidakDitemukan)) {
      return;
    }
    const tiles = [
      { label: 'Proyek', value: summary.proyek || '-' },
      { label: 'Revisi Ke', value: summary.revisiKe || '-' },
      { label: 'Deadline Baru', value: summary.deadlineBaru || '-' },
      { label: 'Foto Ditandai Revisi', value: summary.fotoDitandai || '0' },
      { label: 'File Fisik Tersalin', value: summary.fileFisikTersalin || '0' },
      { label: 'Biaya Tambahan', value: formatRupiah(summary.biayaTambahan) },
      { label: 'Kode Tidak Ditemukan', value: summary.kodeTidakDitemukan || '-' }
    ];
    grid.innerHTML = tiles.map(function (t) {
      return '<div class="stat-tile">' +
        '<div class="stat-tile-label">' + escapeHtml(t.label) + '</div>' +
        '<div class="stat-tile-value mono">' + escapeHtml(t.value) + '</div>' +
      '</div>';
    }).join('');
    box.hidden = false;
  }

  function renderStageStepper(tahapEditing, statusBayar) {
    const stageIdx = STAGE_MAP[tahapEditing] !== undefined ? STAGE_MAP[tahapEditing] : 0;
    const isUnpaid = String(statusBayar || '').toUpperCase() !== 'LUNAS';
    const dots = [0, 1, 2, 3, 4].map(function (idx) {
      let cls = 'step-dot';
      if (idx === 4 && isUnpaid && stageIdx < 4) {
        cls += ' is-locked';
      } else if (idx < stageIdx) {
        cls += ' is-done';
      } else if (idx === stageIdx) {
        cls += stageIdx === 3 ? ' is-current-amber' : ' is-current';
      }
      return '<span class="' + cls + '" aria-hidden="true"></span>';
    }).join('');
    return '<div class="stepper-cell">' +
      renderStatusPill(tahapEditing) +
      '<div class="stepper-dots" title="Tahap ' + escapeHtml(stageIdx) + ' dari 4">' + dots + '</div>' +
    '</div>';
  }

  async function loadEditingAntrean() {
    const res = await apiRequest('/api/editing/antrean');
    const tbody = byId('tbody-editing-antrean');
    const badge = byId('editing-count-badge');
    if (!res.ok) {
      tbody.innerHTML = '<tr><td colspan="9" class="table-empty">' + escapeHtml(res.message || 'Gagal memuat antrean editing.') + '</td></tr>';
      badge.textContent = '0 antrean';
      return;
    }

    const items = Array.isArray(res.items) ? res.items : [];
    state.editingAntrean = items;
    badge.textContent = items.length + ' antrean';

    if (items.length === 0) {
      tbody.innerHTML = '<tr><td colspan="9" class="table-empty">Tidak ada antrean editing. Semua proyek sudah selesai.</td></tr>';
      return;
    }

    tbody.innerHTML = items.map(function (item) {
      const idNum = extractIdNum(item);
      const sisaNum = parseInt(item.sisaHari, 10);
      const sisaDisplay = Number.isNaN(sisaNum) ? item.sisaHari : (sisaNum >= 0 ? '+' + sisaNum + ' hr' : sisaNum + ' hr');
      return '<tr>' +
        '<td class="mono cell-primary">' + escapeHtml(item.id) + '</td>' +
        '<td><div class="cell-primary">' + escapeHtml(item.namaKlien) + '</div><div class="cell-sub">' + escapeHtml(item.jenisJob) + '</div></td>' +
        '<td class="mono">' + escapeHtml(item.deadline) + '</td>' +
        '<td class="mono">' + escapeHtml(sisaDisplay) + '</td>' +
        '<td>' + renderStatusPill(item.indikator) + '</td>' +
        '<td>' + renderStageStepper(item.tahapEditing, item.statusBayar) + '</td>' +
        '<td class="mono">' + escapeHtml(item.revisi) + '</td>' +
        '<td>' + renderStatusPill(item.statusBayar) + '</td>' +
        '<td class="col-actions"><div class="row-actions">' +
          '<button type="button" class="btn-table btn-table-optical" data-action="update-tahap" data-id="' + escapeHtml(idNum) + '">Update Tahap</button>' +
          '<button type="button" class="btn-table btn-table-amber" data-action="catat-revisi" data-id="' + escapeHtml(idNum) + '">+ Catat Revisi</button>' +
        '</div></td>' +
      '</tr>';
    }).join('');
  }

  async function loadEditingRiwayat() {
    const idProyek = state.editingRiwayatProject || '0';
    const res = await apiRequest('/api/editing/riwayat?idProyek=' + encodeURIComponent(idProyek));
    const tbody = byId('tbody-editing-riwayat');
    if (!res.ok) {
      tbody.innerHTML = '<tr><td colspan="7" class="table-empty">' + escapeHtml(res.message || 'Gagal memuat riwayat revisi.') + '</td></tr>';
      return;
    }
    const items = Array.isArray(res.items) ? res.items : [];
    if (items.length === 0) {
      tbody.innerHTML = '<tr><td colspan="7" class="table-empty">Belum ada riwayat revisi pada filter proyek ini.</td></tr>';
      return;
    }
    tbody.innerHTML = items.map(function (row) {
      return '<tr>' +
        '<td class="mono">' + escapeHtml(row.idRev) + '</td>' +
        '<td class="mono cell-primary">' + escapeHtml(row.idProyek) + '</td>' +
        '<td class="mono">Ke-' + escapeHtml(row.revisiKe) + '</td>' +
        '<td class="mono">' + escapeHtml(row.tanggal) + '</td>' +
        '<td class="mono">' + escapeHtml(row.kodeFoto) + '</td>' +
        '<td class="mono">' + escapeHtml(formatRupiah(row.biaya)) + '</td>' +
        '<td>' + escapeHtml(row.catatan) + '</td>' +
      '</tr>';
    }).join('');
  }

  async function loadEditingView() {
    await refreshProjectCache();
    await loadEditingAntrean();
    await loadEditingRiwayat();
  }

  function openUpdateTahapModal(item) {
    const idNum = extractIdNum(item);
    const currentStageVal = STAGE_MAP[item.tahapEditing] !== undefined ? STAGE_MAP[item.tahapEditing] : 1;
    const isUnpaid = String(item.statusBayar || '').toUpperCase() !== 'LUNAS';
    const unpaidNote = isUnpaid
      ? '<div class="form-hint">Status pembayaran saat ini <strong>' + escapeHtml(item.statusBayar) + '</strong>. Jika memilih tahap 4 (Selesai), engine C akan menolak dengan peringatan pelunasan.</div>'
      : '<div class="form-hint">Pembayaran sudah lunas. Proyek dapat ditandai Selesai.</div>';

    openModal({
      title: 'Update Tahap Editing · ' + item.id,
      subtitle: item.namaKlien + ' (' + item.jenisJob + ')',
      bodyHtml:
        '<div class="modal-info-card">' +
          '<div><div class="modal-info-label">Tahap Saat Ini</div><div class="modal-info-value">' + escapeHtml(item.tahapEditing) + '</div></div>' +
          '<div><div class="modal-info-label">Status Bayar</div><div class="modal-info-value">' + escapeHtml(item.statusBayar) + '</div></div>' +
        '</div>' +
        '<div class="form-group">' +
          '<label class="form-label" for="ut-tahap">Pilih Tahap Baru</label>' +
          '<select id="ut-tahap" class="input-select">' +
            '<option value="0"' + (currentStageVal === 0 ? ' selected' : '') + '>0 · Belum Diedit</option>' +
            '<option value="1"' + (currentStageVal === 1 ? ' selected' : '') + '>1 · Proses Editing</option>' +
            '<option value="2"' + (currentStageVal === 2 ? ' selected' : '') + '>2 · Preview Klien</option>' +
            '<option value="3"' + (currentStageVal === 3 ? ' selected' : '') + '>3 · Revisi</option>' +
            '<option value="4"' + (currentStageVal === 4 ? ' selected' : '') + '>4 · Selesai (Wajib Lunas)</option>' +
          '</select>' +
          unpaidNote +
        '</div>' +
        '<div id="ut-link-group" class="form-group"' + (currentStageVal === 2 || currentStageVal === 4 ? '' : ' hidden') + '>' +
          '<label class="form-label" for="ut-link">Link Preview / Hasil Akhir (Opsional)</label>' +
          '<input id="ut-link" type="text" class="input-text mono" placeholder="drive.google.com/drive/folders/hasil-proyek">' +
          '<div class="form-hint">Kosongkan untuk mempertahankan link sebelumnya.</div>' +
        '</div>',
      actions: [
        { label: 'Batal', className: 'btn btn-secondary', onClick: closeModal },
        {
          label: 'Simpan Tahap',
          className: 'btn btn-primary',
          onClick: async function (btn) {
            const tahapBaru = parseInt(byId('ut-tahap').value, 10);
            const linkHasil = byId('ut-link').value.trim();
            btn.disabled = true;
            setModalAlert('');
            const res = await apiRequest('/api/editing/status', {
              method: 'POST',
              body: {
                idProyek: idNum,
                tahapBaru: tahapBaru,
                linkHasil: linkHasil
              }
            });
            btn.disabled = false;

            if (!res.ok) {
              const errMsg = res.message || 'Gagal memperbarui tahap editing.';
              setModalAlert(errMsg, 'error');
              if (errMsg.toUpperCase().includes('BELUM LUNAS')) {
                showEditingGuardBanner('Blokir Pelunasan Engine C (ERROR BELUM LUNAS)', errMsg);
                showToast(errMsg, 'error');
              } else {
                showToast(errMsg, 'error');
              }
              return;
            }
            byId('editing-alert-banner').hidden = true;
            closeModal();
            showToast(res.message || 'Tahap editing berhasil diperbarui.', 'success');
            await loadEditingAntrean();
          }
        }
      ],
      onOpen: function () {
        const sel = byId('ut-tahap');
        const linkGroup = byId('ut-link-group');
        sel.addEventListener('change', function () {
          const val = parseInt(sel.value, 10);
          linkGroup.hidden = !(val === 2 || val === 4);
        });
      }
    });
  }

  function openCatatRevisiModal(item, prefill) {
    const idNum = extractIdNum(item);
    const init = prefill || {};
    openModal({
      title: 'Catat Revisi Klien · ' + item.id,
      subtitle: item.namaKlien + ' · Kuota revisi terpakai: ' + item.revisi,
      bodyHtml:
        '<div class="modal-info-card">' +
          '<div><div class="modal-info-label">Proyek</div><div class="modal-info-value">' + escapeHtml(item.id + ' · ' + item.namaKlien) + '</div></div>' +
          '<div><div class="modal-info-label">Revisi / Deadline</div><div class="modal-info-value mono">' + escapeHtml(item.revisi + ' · ' + item.deadline) + '</div></div>' +
        '</div>' +
        '<div class="form-group">' +
          '<label class="form-label" for="cr-kode">Daftar Kode Foto Revisi</label>' +
          '<input id="cr-kode" type="text" class="input-text mono" placeholder="Misal: 0301 atau 0142, 0155" value="' + escapeHtml(init.kodeFotoRevisi || '') + '" required>' +
          '<div class="form-hint">File master yang cocok akan otomatis disalin oleh engine C ke folder revisi_foto/.</div>' +
        '</div>' +
        '<div class="form-group">' +
          '<label class="form-label" for="cr-catatan">Catatan Revisi Klien</label>' +
          '<textarea id="cr-catatan" rows="3" class="input-textarea" placeholder="Misal: Naikkan exposure, haluskan tone kulit, rapikan crop background" required>' + escapeHtml(init.catatan || '') + '</textarea>' +
        '</div>' +
        '<div class="form-group">' +
          '<label class="form-label" for="cr-deadline">Deadline Revisi Baru (YYYYMMDD)</label>' +
          '<input id="cr-deadline" type="text" inputmode="numeric" maxlength="8" class="input-text mono" placeholder="YYYYMMDD" value="' + escapeHtml(init.deadlineBaru || item.deadline || '') + '" required>' +
        '</div>',
      actions: [
        { label: 'Batal', className: 'btn btn-secondary', onClick: closeModal },
        {
          label: 'Catat Revisi',
          className: 'btn btn-primary',
          onClick: async function (btn) {
            const payload = {
              idProyek: idNum,
              konfirmasiBerbayar: false,
              biayaRevisi: 0,
              kodeFotoRevisi: byId('cr-kode').value.trim(),
              catatan: byId('cr-catatan').value.trim(),
              deadlineBaru: byId('cr-deadline').value.trim()
            };
            if (!payload.kodeFotoRevisi || !payload.catatan || !payload.deadlineBaru) {
              setModalAlert('Lengkapi kode foto revisi, catatan klien, dan deadline revisi baru.', 'error');
              return;
            }
            btn.disabled = true;
            setModalAlert('');
            const res = await apiRequest('/api/editing/revisi', { method: 'POST', body: payload });
            btn.disabled = false;

            if (res.needsConfirm === 'revisi_berbayar') {
              openPaidRevisionModal(item, payload, res.warning || res.message);
              return;
            }
            if (!res.ok) {
              setModalAlert(res.message || 'Gagal mencatat revisi.', 'error');
              return;
            }
            closeModal();
            showToast(res.message || 'Revisi berhasil dicatat.', 'success');
            renderRevisiSummaryCard(res);
            await loadEditingAntrean();
            await loadEditingRiwayat();
          }
        }
      ]
    });
  }

  function openPaidRevisionModal(item, payload, warningText) {
    openModal({
      title: 'Konfirmasi Revisi Berbayar · ' + item.id,
      subtitle: 'Kuota revisi gratis sudah habis. Tentukan biaya tambahan untuk menambahkan tagihan proyek.',
      bodyHtml:
        '<div class="modal-info-card">' +
          '<div><div class="modal-info-label">Kode Foto Revisi</div><div class="modal-info-value mono">' + escapeHtml(payload.kodeFotoRevisi) + '</div></div>' +
          '<div><div class="modal-info-label">Deadline Baru</div><div class="modal-info-value mono">' + escapeHtml(payload.deadlineBaru) + '</div></div>' +
        '</div>' +
        '<div class="form-group">' +
          '<label class="form-label" for="input-biaya-revisi-berbayar">Biaya Tambahan Revisi (Rp)</label>' +
          '<input id="input-biaya-revisi-berbayar" type="number" min="0" step="25000" class="input-text mono" value="250000" required>' +
          '<div class="form-hint">Biaya ini akan ditambahkan langsung ke total tagihan proyek oleh engine C.</div>' +
        '</div>',
      actions: [
        {
          label: 'Kembali',
          className: 'btn btn-secondary',
          onClick: function () {
            openCatatRevisiModal(item, payload);
          }
        },
        {
          label: 'Lanjut Revisi Berbayar',
          className: 'btn btn-amber',
          onClick: async function (btn) {
            const biayaInput = byId('input-biaya-revisi-berbayar').value.trim();
            const biayaVal = parseInt(biayaInput, 10);
            if (Number.isNaN(biayaVal) || biayaVal < 0) {
              setModalAlert('Masukkan nominal biaya revisi yang valid (minimal 0).', 'error');
              return;
            }
            btn.disabled = true;
            setModalAlert('');
            const paidPayload = Object.assign({}, payload, {
              konfirmasiBerbayar: true,
              biayaRevisi: biayaVal
            });
            const res = await apiRequest('/api/editing/revisi', { method: 'POST', body: paidPayload });
            btn.disabled = false;
            if (!res.ok) {
              setModalAlert(res.message || 'Gagal mencatat revisi berbayar.', 'error');
              return;
            }
            closeModal();
            showToast(res.message || 'Revisi berbayar berhasil dicatat dan tagihan diperbarui.', 'success');
            renderRevisiSummaryCard(res);
            await loadEditingAntrean();
            await loadEditingRiwayat();
          }
        }
      ],
      onOpen: function () {
        setModalAlert(warningText || 'PERINGATAN KUOTA REVISI: Kuota revisi gratis sudah habis.', 'warning');
      }
    });
  }

  async function loadKeuanganStatus() {
    const res = await apiRequest('/api/keuangan/status?filter=' + encodeURIComponent(state.keuanganFilter));
    const tbody = byId('tbody-keuangan-status');
    if (!res.ok) {
      tbody.innerHTML = '<tr><td colspan="9" class="table-empty">' + escapeHtml(res.message || 'Gagal memuat status pembayaran.') + '</td></tr>';
      return;
    }
    const items = Array.isArray(res.items) ? res.items : [];
    state.keuanganStatusItems = items;
    if (items.length === 0) {
      tbody.innerHTML = '<tr><td colspan="9" class="table-empty">Tidak ada data pembayaran sesuai filter status ini.</td></tr>';
      return;
    }

    tbody.innerHTML = items.map(function (item) {
      const idNum = extractIdNum(item);
      const sisaVal = parseNumericAmount(item.sisaTagihan);
      const isUnpaid = String(item.statusBayar || '').toUpperCase() !== 'LUNAS' && (sisaVal === null || sisaVal > 0);
      const actionsHtml = isUnpaid
        ? '<div class="row-actions">' +
            '<button type="button" class="btn-table btn-table-sage" data-action="catat-bayar" data-source="status" data-id="' + escapeHtml(idNum) + '">Catat Bayar</button>' +
            '<button type="button" class="btn-table btn-table-optical" data-action="draf-wa" data-id="' + escapeHtml(idNum) + '">Draf WA</button>' +
          '</div>'
        : '<span class="cell-sub">Sudah lunas</span>';

      return '<tr>' +
        '<td class="mono cell-primary">' + escapeHtml(item.id) + '</td>' +
        '<td><div class="cell-primary">' + escapeHtml(item.namaKlien) + '</div><div class="cell-sub">' + escapeHtml(item.jenisJob) + '</div></td>' +
        '<td class="mono">' + escapeHtml(formatRupiah(item.biayaDasar)) + '</td>' +
        '<td class="mono">' + escapeHtml(formatRupiah(item.biayaRevisi)) + '</td>' +
        '<td class="mono">' + escapeHtml(formatRupiah(item.totalTagihan)) + '</td>' +
        '<td class="mono">' + escapeHtml(formatRupiah(item.sudahDibayar)) + '</td>' +
        '<td class="mono cell-primary">' + escapeHtml(formatRupiah(item.sisaTagihan)) + '</td>' +
        '<td>' + renderStatusPill(item.statusBayar) + '</td>' +
        '<td class="col-actions">' + actionsHtml + '</td>' +
      '</tr>';
    }).join('');
  }

  async function loadKeuanganTunggakan() {
    const res = await apiRequest('/api/keuangan/tunggakan');
    const tbody = byId('tbody-keuangan-tunggakan');
    const badge = byId('tunggakan-count-badge');
    if (!res.ok) {
      tbody.innerHTML = '<tr><td colspan="8" class="table-empty">' + escapeHtml(res.message || 'Gagal memuat tagihan tertunggak.') + '</td></tr>';
      badge.textContent = '0 tagihan';
      return;
    }
    const items = Array.isArray(res.items) ? res.items : [];
    state.keuanganTunggakanItems = items;
    badge.textContent = items.length + ' tagihan';
    if (items.length === 0) {
      tbody.innerHTML = '<tr><td colspan="8" class="table-empty">Semua klien sudah lunas. Tidak ada tagihan tertunggak.</td></tr>';
      return;
    }

    tbody.innerHTML = items.map(function (item) {
      const idNum = extractIdNum(item);
      const totalAmt = parseNumericAmount(item.totalTagihan) || 0;
      const paidAmt = parseNumericAmount(item.sudahDibayar) || 0;
      const pct = totalAmt > 0 ? Math.min(100, Math.max(0, Math.round((paidAmt / totalAmt) * 100))) : 0;
      const barCls = pct === 0 ? 'pay-progress-fill is-zero' : pct < 35 ? 'pay-progress-fill is-low' : 'pay-progress-fill';
      const barWidth = pct === 0 ? 3 : pct;
      return '<tr>' +
        '<td class="mono cell-primary">' + escapeHtml(item.id) + '</td>' +
        '<td class="cell-primary">' + escapeHtml(item.namaKlien) + '</td>' +
        '<td>' + escapeHtml(item.jenisJob) + '</td>' +
        '<td>' +
          '<div class="pay-progress-cell">' +
            '<div class="pay-progress-head"><span class="mono">' + escapeHtml(formatRupiah(item.totalTagihan)) + '</span><span class="mono">' + pct + '%</span></div>' +
            '<div class="pay-progress-track"><div class="' + barCls + '" style="width:' + barWidth + '%"></div></div>' +
          '</div>' +
        '</td>' +
        '<td class="mono">' + escapeHtml(formatRupiah(item.sudahDibayar)) + '</td>' +
        '<td class="mono cell-primary">' + escapeHtml(formatRupiah(item.sisaTagihan)) + '</td>' +
        '<td>' + renderStatusPill(item.statusEditing) + '</td>' +
        '<td class="col-actions"><div class="row-actions">' +
          '<button type="button" class="btn-table btn-table-optical" data-action="catat-bayar" data-source="tunggakan" data-id="' + escapeHtml(idNum) + '">Catat Bayar</button>' +
          '<button type="button" class="btn-table btn-table-sage" data-action="draf-wa" data-id="' + escapeHtml(idNum) + '">Draf WA</button>' +
        '</div></td>' +
      '</tr>';
    }).join('');
  }

  async function loadKeuanganRekap() {
    const mode = state.keuanganRekapMode;
    const tahun = byId('input-rekap-tahun').value.trim() || state.keuanganRekapTahun;
    const bulan = byId('select-rekap-bulan').value || state.keuanganRekapBulan;
    const url = '/api/keuangan/rekap?mode=' + encodeURIComponent(mode) +
      '&tahun=' + encodeURIComponent(tahun) +
      '&bulan=' + encodeURIComponent(bulan);

    const res = await apiRequest(url);
    const grid = byId('rekap-summary-grid');
    const tbody = byId('tbody-keuangan-transaksi');
    if (!res.ok) {
      grid.innerHTML = '';
      tbody.innerHTML = '<tr><td colspan="6" class="table-empty">' + escapeHtml(res.message || 'Gagal memuat rekap keuangan.') + '</td></tr>';
      return;
    }

    const r = res.rekap || {};
    const tiles = [
      { label: 'Periode', value: r.periode || '-' },
      { label: 'Jumlah Proyek', value: r.jumlahProyek || '0' },
      { label: 'Total Omzet', value: formatRupiah(r.totalOmzet) },
      { label: 'Total Uang Masuk', value: formatRupiah(r.totalUangMasuk) },
      { label: 'Total Piutang', value: formatRupiah(r.totalPiutang) },
      { label: 'Lunas / DP / Belum', value: (r.proyekLunas || '0') + ' / ' + (r.proyekDp || '0') + ' / ' + (r.proyekBelumBayar || '0') }
    ];
    grid.innerHTML = tiles.map(function (t) {
      return '<div class="stat-tile">' +
        '<div class="stat-tile-label">' + escapeHtml(t.label) + '</div>' +
        '<div class="stat-tile-value mono">' + escapeHtml(t.value) + '</div>' +
      '</div>';
    }).join('');

    const trx = Array.isArray(res.transaksi) ? res.transaksi : [];
    if (trx.length === 0) {
      tbody.innerHTML = '<tr><td colspan="6" class="table-empty">Belum ada riwayat transaksi pada periode ini.</td></tr>';
    } else {
      tbody.innerHTML = trx.map(function (row) {
        return '<tr>' +
          '<td class="mono">' + escapeHtml(row.idTrx) + '</td>' +
          '<td class="mono cell-primary">' + escapeHtml(row.idProyek) + '</td>' +
          '<td class="cell-primary">' + escapeHtml(row.namaKlien) + '</td>' +
          '<td class="mono">' + escapeHtml(row.tanggal) + '</td>' +
          '<td class="mono">' + escapeHtml(formatRupiah(row.nominal)) + '</td>' +
          '<td>' + renderStatusPill(row.metode) + '</td>' +
        '</tr>';
      }).join('');
    }
  }

  async function loadKeuanganView() {
    await loadKeuanganStatus();
    await loadKeuanganTunggakan();
    await loadKeuanganRekap();
  }

  function openCatatBayarModal(item) {
    const idNum = extractIdNum(item);
    const sisaNum = parseNumericAmount(item.sisaTagihan) || 0;
    openModal({
      title: 'Catat Pembayaran Masuk · ' + item.id,
      subtitle: item.namaKlien + ' (' + item.jenisJob + ')',
      bodyHtml:
        '<div class="modal-info-card">' +
          '<div><div class="modal-info-label">Total Tagihan</div><div class="modal-info-value mono">' + escapeHtml(formatRupiah(item.totalTagihan)) + '</div></div>' +
          '<div><div class="modal-info-label">Sudah Dibayar</div><div class="modal-info-value mono">' + escapeHtml(formatRupiah(item.sudahDibayar)) + '</div></div>' +
          '<div><div class="modal-info-label">Sisa Tagihan</div><div class="modal-info-value mono">' + escapeHtml(formatRupiah(item.sisaTagihan)) + '</div></div>' +
          '<div><div class="modal-info-label">Tanggal Aktif</div><div class="modal-info-value mono">' + escapeHtml(state.tanggalHariIni || 'Hari ini') + '</div></div>' +
        '</div>' +
        '<div class="form-group">' +
          '<div class="form-label-row">' +
            '<label class="form-label" for="cb-nominal">Nominal Pembayaran Masuk (Rp)</label>' +
            (sisaNum > 0 ? '<button id="btn-fill-lunas" type="button" class="link-btn">Isi Lunas (' + escapeHtml(formatRupiah(sisaNum)) + ')</button>' : '') +
          '</div>' +
          '<input id="cb-nominal" type="number" min="1" class="input-text mono" placeholder="Masukkan nominal Rupiah" value="' + escapeHtml(sisaNum > 0 ? sisaNum : '') + '" required>' +
        '</div>' +
        '<div class="form-grid-2">' +
          '<div class="form-group">' +
            '<label class="form-label" for="cb-tanggal">Tanggal Bayar (0 = Hari Ini)</label>' +
            '<input id="cb-tanggal" type="text" inputmode="numeric" maxlength="8" class="input-text mono" value="0" placeholder="0 atau YYYYMMDD">' +
          '</div>' +
          '<div class="form-group">' +
            '<label class="form-label" for="cb-metode">Metode Pembayaran</label>' +
            '<select id="cb-metode" class="input-select">' +
              '<option value="1">1 · Transfer</option>' +
              '<option value="2">2 · QRIS</option>' +
              '<option value="3">3 · Cash</option>' +
            '</select>' +
          '</div>' +
        '</div>',
      actions: [
        { label: 'Batal', className: 'btn btn-secondary', onClick: closeModal },
        {
          label: 'Simpan Pembayaran',
          className: 'btn btn-sage',
          onClick: async function (btn) {
            const nominalVal = parseInt(byId('cb-nominal').value.trim(), 10);
            const tanggalVal = byId('cb-tanggal').value.trim() || '0';
            const metodeVal = parseInt(byId('cb-metode').value, 10);
            if (Number.isNaN(nominalVal) || nominalVal <= 0) {
              setModalAlert('Nominal pembayaran harus lebih dari 0.', 'error');
              return;
            }
            btn.disabled = true;
            setModalAlert('');
            const res = await apiRequest('/api/keuangan/bayar', {
              method: 'POST',
              body: {
                idProyek: idNum,
                nominal: nominalVal,
                tanggalBayar: tanggalVal === '0' ? 0 : tanggalVal,
                metode: metodeVal
              }
            });
            btn.disabled = false;
            if (!res.ok) {
              setModalAlert(res.message || 'Gagal mencatat pembayaran.', 'error');
              return;
            }
            closeModal();
            showToast(res.message || 'Pembayaran berhasil dicatat.', 'success');
            await loadKeuanganView();
            if (res.bukti) {
              openPaymentReceiptModal(res.bukti);
            }
          }
        }
      ],
      onOpen: function () {
        const fillBtn = byId('btn-fill-lunas');
        if (fillBtn) {
          fillBtn.addEventListener('click', function () {
            byId('cb-nominal').value = String(sisaNum);
          });
        }
      }
    });
  }

  function openPaymentReceiptModal(bukti) {
    openModal({
      title: 'Bukti Kwitansi Pembayaran Ringkas',
      subtitle: 'Tercatat di data/transaksi.txt melalui engine C.',
      bodyHtml:
        '<div class="receipt-card">' +
          '<div class="receipt-title">Pembayaran Diterima · ' + escapeHtml(bukti.idTransaksi || 'TRX') + '</div>' +
          '<div class="receipt-grid">' +
            '<div><div class="modal-info-label">Proyek</div><div class="modal-info-value mono">' + escapeHtml(bukti.proyek || '-') + '</div></div>' +
            '<div><div class="modal-info-label">Tanggal / Metode</div><div class="modal-info-value mono">' + escapeHtml((bukti.tanggalBayar || '-') + ' · ' + (bukti.metode || '-')) + '</div></div>' +
            '<div><div class="modal-info-label">Nominal Masuk</div><div class="modal-info-value mono">' + escapeHtml(formatRupiah(bukti.nominalMasuk)) + '</div></div>' +
            '<div><div class="modal-info-label">Sisa Tagihan</div><div class="modal-info-value mono">' + escapeHtml(formatRupiah(bukti.sisaTagihan)) + '</div></div>' +
          '</div>' +
          '<div>' + renderStatusPill(bukti.statusBayar || 'Lunas') + '</div>' +
        '</div>',
      actions: [
        { label: 'Selesai', className: 'btn btn-primary', onClick: closeModal }
      ]
    });
  }

  async function copyTextWithFallback(text) {
    if (navigator.clipboard && typeof navigator.clipboard.writeText === 'function') {
      try {
        await navigator.clipboard.writeText(text);
        return true;
      } catch (_err) {
      }
    }
    const ta = document.createElement('textarea');
    ta.value = text;
    ta.setAttribute('readonly', '');
    ta.style.position = 'fixed';
    ta.style.opacity = '0';
    ta.style.left = '-9999px';
    document.body.appendChild(ta);
    ta.select();
    let ok = false;
    try {
      ok = document.execCommand('copy');
    } catch (_execErr) {
      ok = false;
    }
    document.body.removeChild(ta);
    return ok;
  }

  async function openWhatsappDraftModal(idProyek) {
    const res = await apiRequest('/api/keuangan/reminder?idProyek=' + encodeURIComponent(idProyek));
    if (!res.ok || !res.draft) {
      showToast(res.message || 'Gagal membuat draf pesan WhatsApp.', 'error');
      return;
    }

    openModal({
      title: 'Draf Reminder Tagihan WhatsApp',
      subtitle: 'Dibuat langsung oleh engine C sesuai sisa tagihan terbaru.',
      bodyHtml:
        '<div class="wa-preview-card">' +
          '<div class="wa-preview-head">' +
            '<span>Pratinjau Pesan Siap Kirim</span>' +
            '<span class="mono">Proyek ID ' + escapeHtml(idProyek) + '</span>' +
          '</div>' +
          '<pre id="wa-draft-text" class="wa-preview-text mono">' + escapeHtml(res.draft) + '</pre>' +
        '</div>',
      actions: [
        { label: 'Tutup', className: 'btn btn-secondary', onClick: closeModal },
        {
          label: 'Salin Pesan WA',
          className: 'btn btn-sage',
          id: 'btn-copy-wa-draft',
          onClick: async function (btn) {
            const copied = await copyTextWithFallback(res.draft);
            if (copied) {
              btn.textContent = 'Pesan Tersalin!';
              showToast('Draf pesan WhatsApp berhasil disalin ke clipboard.', 'success');
              window.setTimeout(function () {
                if (btn) {
                  btn.textContent = 'Salin Pesan WA';
                }
              }, 2200);
            } else {
              showToast('Gagal menyalin otomatis. Salin manual dari kotak pratinjau.', 'warning');
            }
          }
        }
      ]
    });
  }

  async function loadActiveView() {
    if (state.activeView === 'dashboard') {
      await loadDashboard();
    } else if (state.activeView === 'jadwal') {
      await loadJadwal();
    } else if (state.activeView === 'foto') {
      await loadFotoView();
    } else if (state.activeView === 'editing') {
      await loadEditingView();
    } else if (state.activeView === 'keuangan') {
      await loadKeuanganView();
    }
  }

  async function switchView(viewName) {
    if (!VIEW_META[viewName]) {
      return;
    }
    state.activeView = viewName;
    const meta = VIEW_META[viewName];

    byId('view-eyebrow').textContent = meta.eyebrow;
    byId('view-title').textContent = meta.title;
    byId('view-subtitle').textContent = meta.subtitle;

    document.querySelectorAll('.nav-item').forEach(function (btn) {
      btn.classList.toggle('is-active', btn.dataset.view === viewName);
    });
    document.querySelectorAll('.view-section').forEach(function (sec) {
      sec.classList.toggle('is-active', sec.id === 'view-' + viewName);
    });
    const lockFotoViewport = viewName === 'foto';
    document.documentElement.classList.toggle('is-foto-locked', lockFotoViewport);
    document.body.classList.toggle('is-foto-locked', lockFotoViewport);
    if (lockFotoViewport) {
      window.scrollTo(0, 0);
    }
    closeMobileNav();

    await loadActiveView();
  }

  function bindEvents() {
    document.querySelectorAll('.nav-item').forEach(function (btn) {
      btn.addEventListener('click', function () {
        switchView(btn.dataset.view);
      });
    });

    document.addEventListener('click', function (ev) {
      const gotoBtn = ev.target.closest('[data-goto]');
      if (gotoBtn) {
        switchView(gotoBtn.dataset.goto);
        return;
      }

      const actionBtn = ev.target.closest('[data-action]');
      if (actionBtn) {
        const action = actionBtn.dataset.action;
        if (action === 'reschedule-jadwal') {
          const targetId = Number(actionBtn.dataset.id);
          const proj = state.projects.find(function (p) { return extractIdNum(p) === targetId; });
          if (proj) {
            openRescheduleModal(proj);
          }
          return;
        }
        if (action === 'delete-jadwal') {
          const targetId = Number(actionBtn.dataset.id);
          const proj = state.projects.find(function (p) { return extractIdNum(p) === targetId; });
          if (proj) {
            openDeleteJadwalModal(proj);
          }
          return;
        }
        if (action === 'hapus-foto') {
          ev.stopPropagation();
          openHapusFotoModal(actionBtn.dataset.idFoto, actionBtn.dataset.namaFile);
          return;
        }
        if (action === 'zoom-foto') {
          ev.stopPropagation();
          openLightboxForFoto(actionBtn.dataset.idFoto);
          return;
        }
        if (action === 'quick-pilih-folder') {
          handlePilihFolder();
          return;
        }
        if (action === 'load-more-foto') {
          state.fotoVisibleLimit = (state.fotoVisibleLimit || 24) + 24;
          renderContactSheet(state.fotoCatalogItems);
          return;
        }
        if (action === 'show-all-foto') {
          state.fotoVisibleLimit = state.fotoCatalogItems.length;
          renderContactSheet(state.fotoCatalogItems);
          return;
        }
        if (action === 'update-tahap') {
          const targetId = Number(actionBtn.dataset.id);
          const row = state.editingAntrean.find(function (r) { return extractIdNum(r) === targetId; });
          if (row) {
            openUpdateTahapModal(row);
          }
          return;
        }
        if (action === 'catat-revisi') {
          const targetId = Number(actionBtn.dataset.id);
          const row = state.editingAntrean.find(function (r) { return extractIdNum(r) === targetId; });
          if (row) {
            openCatatRevisiModal(row);
          }
          return;
        }
        if (action === 'catat-bayar') {
          const targetId = Number(actionBtn.dataset.id);
          const list = actionBtn.dataset.source === 'tunggakan'
            ? state.keuanganTunggakanItems
            : state.keuanganStatusItems;
          const row = list.find(function (r) { return extractIdNum(r) === targetId; });
          if (row) {
            openCatatBayarModal(row);
          }
          return;
        }
        if (action === 'draf-wa') {
          openWhatsappDraftModal(actionBtn.dataset.id);
          return;
        }
      }

      const frameCard = ev.target.closest('#contact-sheet-grid .photo-frame');
      if (frameCard && !ev.target.closest('[data-action]')) {
        toggleFotoCodeSelection(frameCard.dataset.kode, frameCard.dataset.proyekNum);
      }
    });

    byId('contact-sheet-grid').addEventListener('keydown', function (ev) {
      if (ev.key === 'Enter' || ev.key === ' ') {
        const frameCard = ev.target.closest('.photo-frame');
        if (frameCard) {
          ev.preventDefault();
          toggleFotoCodeSelection(frameCard.dataset.kode, frameCard.dataset.proyekNum);
        }
      }
    });

    byId('form-tanggal').addEventListener('submit', async function (ev) {
      ev.preventDefault();
      const input = byId('input-tanggal-hari-ini');
      const btn = byId('btn-simpan-tanggal');
      const val = input.value.trim();
      if (!val) {
        showToast('Masukkan tanggal dalam format YYYYMMDD.', 'warning');
        return;
      }
      btn.disabled = true;
      const res = await apiRequest('/api/tanggal', {
        method: 'POST',
        body: { tanggal: /^\d+$/.test(val) ? parseInt(val, 10) : val }
      });
      btn.disabled = false;
      if (!res.ok) {
        showToast(res.message || 'Gagal memperbarui tanggal hari ini.', 'error');
        return;
      }
      updateDateDisplay(val);
      showToast(res.message || 'Tanggal hari ini diperbarui.', 'success');
      await loadActiveView();
    });

    byId('btn-refresh-view').addEventListener('click', function () {
      loadActiveView();
    });

    byId('btn-tambah-jadwal').addEventListener('click', function () {
      openTambahJadwalModal();
    });

    byId('select-foto-proyek').addEventListener('change', async function (ev) {
      const val = ev.target.value;
      state.fotoCatalogProject = val;
      state.fotoVisibleLimit = 24;
      if (val && val !== '0') {
        byId('select-sortir-proyek').value = val;
        byId('select-cari-proyek').value = val;
        byId('select-ringkasan-proyek').value = val;
      }
      state.fotoFolderSumber = getActiveProjectFolder('');
      updateFolderLinkBar(true);
      await loadFotoKatalog();
      if (state.fotoSubTab === 'ringkasan') {
        await loadFotoRingkasan();
      }
    });

    byId('input-folder-sumber').addEventListener('input', function (ev) {
      ev.target.dataset.userEdited = '1';
    });

    byId('input-folder-sumber').addEventListener('keydown', function (ev) {
      if (ev.key === 'Enter') {
        ev.preventDefault();
        handleHubungkanFolder(true);
      }
    });

    byId('btn-pilih-folder').addEventListener('click', function () {
      handlePilihFolder();
    });

    byId('btn-hubungkan-folder').addEventListener('click', function () {
      handleHubungkanFolder(true);
    });

    byId('btn-scan-ulang-folder').addEventListener('click', function () {
      handleHubungkanFolder(false);
    });

    byId('select-foto-sort').addEventListener('change', function (ev) {
      state.fotoSortMode = ev.target.value || '1';
      state.fotoVisibleLimit = 24;
      loadFotoKatalog();
    });

    byId('select-foto-filter-format').addEventListener('change', function (ev) {
      state.fotoFilterCatalogFormat = ev.target.value || '0';
      state.fotoVisibleLimit = 24;
      loadFotoKatalog();
    });

    byId('select-foto-filter-status').addEventListener('change', function (ev) {
      state.fotoFilterCatalogStatus = ev.target.value || '0';
      state.fotoVisibleLimit = 24;
      loadFotoKatalog();
    });

    byId('input-foto-search').addEventListener('input', function (ev) {
      const nextQuery = ev.target.value.trim();
      if (state.fotoSearchTimer) {
        window.clearTimeout(state.fotoSearchTimer);
      }
      state.fotoSearchTimer = window.setTimeout(function () {
        state.fotoSearchTimer = null;
        state.fotoSearchQuery = nextQuery;
        state.fotoVisibleLimit = 24;
        loadFotoKatalog();
      }, 220);
    });

    document.querySelectorAll('.subtab-btn').forEach(function (btn) {
      btn.addEventListener('click', function () {
        switchFotoSubTab(btn.dataset.subtab);
      });
    });

    byId('btn-tambah-foto').addEventListener('click', openTambahFotoModal);

    byId('input-sortir-kode').addEventListener('input', syncContactSheetHighlights);

    byId('btn-clear-kode').addEventListener('click', function () {
      byId('input-sortir-kode').value = '';
      syncContactSheetHighlights();
    });

    byId('btn-clear-selection').addEventListener('click', function () {
      byId('input-sortir-kode').value = '';
      syncContactSheetHighlights();
    });

    document.querySelectorAll('.seg-btn').forEach(function (btn) {
      btn.addEventListener('click', function () {
        state.fotoFilterFormat = btn.dataset.format;
        document.querySelectorAll('.seg-btn').forEach(function (b) {
          b.classList.toggle('is-active', b === btn);
        });
      });
    });

    byId('form-sortir-foto').addEventListener('submit', async function (ev) {
      ev.preventDefault();
      const idProyek = byId('select-sortir-proyek').value;
      const daftarKode = byId('input-sortir-kode').value.trim();
      if (!idProyek) {
        showToast('Pilih proyek target sortir terlebih dahulu.', 'warning');
        return;
      }
      if (!daftarKode) {
        showToast('Masukkan atau pilih minimal satu kode foto dari contact sheet.', 'warning');
        return;
      }
      await executeSortir({
        idProyek: idProyek,
        daftarKode: daftarKode,
        filterFormat: state.fotoFilterFormat,
        konfirmasiKuota: false
      });
    });

    byId('form-cari-foto').addEventListener('submit', async function (ev) {
      ev.preventDefault();
      const idProyek = byId('select-cari-proyek').value;
      const kode = byId('input-cari-kode').value.trim();
      if (!idProyek || !kode) {
        showToast('Pilih proyek dan masukkan kode foto yang ingin dicari.', 'warning');
        return;
      }
      await runCariCepatFoto(idProyek, kode);
    });

    byId('select-ringkasan-proyek').addEventListener('change', loadFotoRingkasan);
    byId('btn-muat-ringkasan').addEventListener('click', loadFotoRingkasan);

    byId('btn-dismiss-editing-alert').addEventListener('click', function () {
      byId('editing-alert-banner').hidden = true;
    });

    byId('btn-dismiss-revisi-summary').addEventListener('click', function () {
      byId('editing-revisi-summary').hidden = true;
    });

    byId('select-riwayat-proyek').addEventListener('change', function (ev) {
      state.editingRiwayatProject = ev.target.value;
      loadEditingRiwayat();
    });

    document.querySelectorAll('.filter-pill').forEach(function (btn) {
      btn.addEventListener('click', function () {
        state.keuanganFilter = btn.dataset.payFilter;
        document.querySelectorAll('.filter-pill').forEach(function (b) {
          b.classList.toggle('is-active', b === btn);
        });
        loadKeuanganStatus();
      });
    });

    byId('select-rekap-mode').addEventListener('change', function (ev) {
      state.keuanganRekapMode = ev.target.value;
      byId('rekap-period-inputs').hidden = state.keuanganRekapMode !== '2';
      loadKeuanganRekap();
    });

    byId('input-rekap-tahun').addEventListener('input', function (ev) {
      ev.target.dataset.userEdited = '1';
    });

    byId('select-rekap-bulan').addEventListener('change', function (ev) {
      ev.target.dataset.userEdited = '1';
    });

    byId('form-rekap-keuangan').addEventListener('submit', function (ev) {
      ev.preventDefault();
      loadKeuanganRekap();
    });

    if (byId('btn-open-sortir-result')) {
      byId('btn-open-sortir-result').addEventListener('click', openSortirResultModal);
    }
    if (byId('btn-close-sortir-result')) {
      byId('btn-close-sortir-result').addEventListener('click', closeSortirResultModal);
    }
    if (byId('sortir-result-backdrop')) {
      byId('sortir-result-backdrop').addEventListener('click', function (ev) {
        if (ev.target === byId('sortir-result-backdrop')) {
          closeSortirResultModal();
        }
      });
    }

    byId('modal-close').addEventListener('click', closeModal);
    byId('modal-backdrop').addEventListener('click', function (ev) {
      if (ev.target === byId('modal-backdrop')) {
        closeModal();
      }
    });

    byId('btn-open-engine').addEventListener('click', openEngineDrawer);
    byId('btn-close-engine').addEventListener('click', closeEngineDrawer);
    byId('engine-drawer-backdrop').addEventListener('click', closeEngineDrawer);

    if (byId('btn-mobile-menu')) {
      byId('btn-mobile-menu').addEventListener('click', openMobileNav);
    }
    if (byId('btn-close-rail')) {
      byId('btn-close-rail').addEventListener('click', closeMobileNav);
    }
    if (byId('rail-backdrop')) {
      byId('rail-backdrop').addEventListener('click', closeMobileNav);
    }
    if (byId('btn-retry-load')) {
      byId('btn-retry-load').addEventListener('click', function () {
        hideGlobalError();
        loadActiveView();
      });
    }
    if (byId('btn-error-open-engine')) {
      byId('btn-error-open-engine').addEventListener('click', openEngineDrawer);
    }
    if (byId('lightbox-close')) {
      byId('lightbox-close').addEventListener('click', closeLightbox);
    }
    if (byId('lightbox-backdrop')) {
      byId('lightbox-backdrop').addEventListener('click', function (ev) {
        if (ev.target === byId('lightbox-backdrop')) {
          closeLightbox();
        }
      });
    }
    if (byId('lightbox-prev')) {
      byId('lightbox-prev').addEventListener('click', function () {
        if (state.lightboxIndex > 0) {
          state.lightboxIndex -= 1;
          updateLightboxView();
        }
      });
    }
    if (byId('lightbox-next')) {
      byId('lightbox-next').addEventListener('click', function () {
        if (state.lightboxIndex < state.lightboxItems.length - 1) {
          state.lightboxIndex += 1;
          updateLightboxView();
        }
      });
    }
    if (byId('lightbox-toggle-pick')) {
      byId('lightbox-toggle-pick').addEventListener('click', function () {
        const item = state.lightboxItems[state.lightboxIndex];
        if (item) {
          toggleFotoCodeSelection(item.kodeFoto, item.idProyekNum);
          updateLightboxView();
        }
      });
    }

    byId('select-engine-history').addEventListener('change', function (ev) {
      state.selectedEngineIndex = parseInt(ev.target.value, 10) || 0;
      renderEngineDrawer();
    });

    byId('btn-copy-stdout').addEventListener('click', async function (ev) {
      const btn = ev.currentTarget;
      const text = byId('engine-stdout').textContent || '';
      const copied = await copyTextWithFallback(text);
      if (copied) {
        btn.textContent = 'Tersalin!';
        window.setTimeout(function () {
          btn.textContent = 'Salin Output';
        }, 1800);
      }
    });

    document.addEventListener('keydown', function (ev) {
      if (ev.key === 'Escape') {
        if (byId('lightbox-backdrop') && !byId('lightbox-backdrop').hidden) {
          closeLightbox();
        } else if (byId('sortir-result-backdrop') && !byId('sortir-result-backdrop').hidden) {
          closeSortirResultModal();
        } else if (!byId('modal-backdrop').hidden) {
          closeModal();
        } else if (byId('engine-drawer').classList.contains('is-open')) {
          closeEngineDrawer();
        } else if (byId('studio-rail') && byId('studio-rail').classList.contains('is-mobile-open')) {
          closeMobileNav();
        }
      }
    });
  }

  async function init() {
    bindEvents();
    await loadDashboard();
  }

  document.addEventListener('DOMContentLoaded', init);
})();
