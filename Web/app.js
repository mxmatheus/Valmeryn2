import { CLASSES, EQUIP_TYPES, BONUSES, PLAYERS, GUILDS, SYSTEMS, TALISMANS, DUNGEONS, FAQS } from './data.js';

const $ = (sel, root = document) => root.querySelector(sel);
const $$ = (sel, root = document) => [...root.querySelectorAll(sel)];
const collator = new Intl.Collator('tr', { numeric: true, sensitivity: 'base' });

/* --- 1. Responsive Navbar (measure inline fit, keep popover on narrow) --- */
const header = $('#site-header');
const headerInner = $('.header-inner', header);
const siteMenu = $('#site-menu');

function syncNavLayout() {
  const wasOpen = siteMenu.matches(':popover-open');
  header.classList.add('is-wide');
  const fits = headerInner.scrollWidth <= headerInner.clientWidth;
  header.classList.toggle('is-wide', fits);
  if (fits) {
    siteMenu.removeAttribute('popover');
  } else {
    siteMenu.setAttribute('popover', 'auto');
    if (wasOpen) siteMenu.showPopover?.();
  }
}

new ResizeObserver(() => requestAnimationFrame(syncNavLayout)).observe(headerInner);
syncNavLayout();

/* --- 2. Searchable TOC Drawer & Active Section Tracker --- */
const tocToggle = $('#toc-toggle');
const tocDrawer = $('#toc-drawer');
const tocList = $('#toc-list');
const tocSearch = $('#toc-search');
const tocCurrent = $('#toc-current-label');
const sections = $$('section[data-toc-num]');

function renderToc(filter = '') {
  const q = filter.trim().toLocaleLowerCase('tr');
  tocList.innerHTML = sections
    .filter((s) => s.dataset.tocTitle.toLocaleLowerCase('tr').includes(q))
    .map((s) => `<li><a href="#${s.id}"><span class="toc-num">${s.dataset.tocNum}</span><span>${s.dataset.tocTitle}</span></a></li>`)
    .join('');
}

tocToggle.addEventListener('click', () => {
  const open = tocToggle.getAttribute('aria-expanded') === 'true';
  tocToggle.setAttribute('aria-expanded', String(!open));
  tocDrawer.hidden = open;
  if (!open) tocSearch.focus();
});

tocSearch.addEventListener('input', (e) => renderToc(e.target.value));
tocList.addEventListener('click', (e) => {
  if (e.target.closest('a')) {
    tocToggle.setAttribute('aria-expanded', 'false');
    tocDrawer.hidden = true;
  }
});

const sectionObserver = new IntersectionObserver(
  (entries) => {
    for (const entry of entries) {
      if (entry.isIntersecting) {
        tocCurrent.textContent = `${entry.target.dataset.tocNum} · ${entry.target.dataset.tocTitle}`;
      }
    }
  },
  { rootMargin: '-30% 0px -60% 0px' }
);
sections.forEach((s) => sectionObserver.observe(s));
renderToc();

/* --- 3. Classes Tabs --- */
const classTablist = $('#class-tablist');
const classPanels = $('#class-panels');

classTablist.innerHTML = CLASSES.map(
  (c, i) => `<button type="button" role="tab" id="tab-${c.id}" aria-selected="${i === 0}" data-idx="${i}">${c.name}</button>`
).join('');

classPanels.innerHTML = CLASSES.map(
  (c, i) => `
    <div role="tabpanel" aria-labelledby="tab-${c.id}" ${i === 0 ? 'tabindex="0"' : 'hidden="until-found"'}>
      <div class="tab-panel-inner">
        <div class="class-meta">
          <p class="ko-label" lang="ko">${c.ko}</p>
          <h3>${c.name}</h3>
          <div class="path-badges">${c.paths.map((p) => `<span class="badge-pill">${p}</span>`).join('')}</div>
          <p>${c.desc}</p>
        </div>
        <div class="stat-bars">
          ${Object.entries(c.stats).map(([k, v]) => `
            <div class="stat-row">
              <span>${k}</span>
              <div class="stat-track"><div class="stat-fill" style="inline-size:${v}%"></div></div>
              <span>${v}</span>
            </div>`).join('')}
        </div>
      </div>
    </div>`
).join('');

classTablist.addEventListener('click', (e) => {
  const btn = e.target.closest('[role="tab"]');
  if (!btn) return;
  const idx = Number(btn.dataset.idx);
  $$('[role="tab"]', classTablist).forEach((t, i) => t.setAttribute('aria-selected', String(i === idx)));
  $$('[role="tabpanel"]', classPanels).forEach((p, i) => {
    if (i === idx) {
      p.removeAttribute('hidden');
      p.setAttribute('tabindex', '0');
    } else {
      p.hidden = 'until-found';
      p.removeAttribute('tabindex');
    }
  });
});

/* --- 4. Item Bonuses (1-5 & 6-7 Efsunlar) --- */
let bonusTier = 'normal';
let activeEquip = 'silah';
let bonusQuery = '';

const equipTablist = $('#equip-tablist');
const bonusPanel = $('#bonus-panel');

equipTablist.innerHTML = EQUIP_TYPES.map(
  (eq, i) => `<button type="button" role="tab" aria-selected="${i === 0}" data-equip="${eq.id}">${eq.name}</button>`
).join('');

function renderBonuses() {
  const list = BONUSES[bonusTier]?.[activeEquip] ?? [];
  const q = bonusQuery.trim().toLocaleLowerCase('tr');
  const filtered = q ? list.filter(([name]) => name.toLocaleLowerCase('tr').includes(q)) : list;
  bonusPanel.innerHTML = filtered.length
    ? `<div class="bonus-grid">${filtered.map(([name, val]) => `
        <div class="bonus-card">
          <span class="bonus-name">${name}</span>
          <span class="bonus-val">${val}</span>
        </div>`).join('')}</div>`
    : `<p class="section-lead">Eşleşen efsun bulunamadı.</p>`;
}

$$('[data-bonus-tier]').forEach((btn) => {
  btn.addEventListener('click', () => {
    bonusTier = btn.dataset.bonusTier;
    $$('[data-bonus-tier]').forEach((b) => {
      const active = b === btn;
      b.classList.toggle('is-active', active);
      b.setAttribute('aria-pressed', String(active));
    });
    renderBonuses();
  });
});

equipTablist.addEventListener('click', (e) => {
  const btn = e.target.closest('[role="tab"]');
  if (!btn) return;
  activeEquip = btn.dataset.equip;
  $$('[role="tab"]', equipTablist).forEach((t) => t.setAttribute('aria-selected', String(t === btn)));
  renderBonuses();
});

$('#bonus-search').addEventListener('input', (e) => {
  bonusQuery = e.target.value;
  renderBonuses();
});
renderBonuses();

/* --- 5. Sortable & Filterable Rankings (Live DB + Fallback) --- */
let livePlayers = PLAYERS;
let liveGuilds = GUILDS;

const playersTbody = $('#players-tbody');
const guildsTbody = $('#guilds-tbody');
const sortStatus = $('#sort-status');
const rankingBadge = $('#ranking-source-badge');
const empireClass = (e) => `empire-${e.toLowerCase()}`;

function renderRankings() {
  const emp = $('#rank-empire').value;
  const q = $('#rank-search').value.trim().toLocaleLowerCase('tr');

  playersTbody.innerHTML = livePlayers
    .filter((p) => (emp === 'all' || p.empire === emp) && (!q || p.name.toLocaleLowerCase('tr').includes(q) || p.guild.toLocaleLowerCase('tr').includes(q)))
    .map((p) => `<tr>
      <td data-label="Sıra" data-value="${p.rank}">#${p.rank}</td>
      <td data-label="Karakter"><strong>${p.name}</strong></td>
      <td data-label="Sınıf">${p.cls}</td>
      <td data-label="Krallık" class="${empireClass(p.empire)}">${p.empire}</td>
      <td data-label="Seviye" data-value="${p.level}">${p.level}</td>
      <td data-label="Şampiyon" data-value="${p.champ}">${p.champ > 0 ? `Şamp. ${p.champ}` : '—'}</td>
      <td data-label="Lonca">${p.guild}</td>
      <td data-label="Süre" data-value="${p.hours}">${p.hours} sa</td>
    </tr>`).join('');

  guildsTbody.innerHTML = liveGuilds
    .filter((g) => (emp === 'all' || g.empire === emp) && (!q || g.name.toLocaleLowerCase('tr').includes(q) || g.leader.toLocaleLowerCase('tr').includes(q)))
    .map((g) => `<tr>
      <td data-label="Sıra" data-value="${g.rank}">#${g.rank}</td>
      <td data-label="Lonca Adı"><strong>${g.name}</strong></td>
      <td data-label="Lider">${g.leader}</td>
      <td data-label="Krallık" class="${empireClass(g.empire)}">${g.empire}</td>
      <td data-label="Seviye" data-value="${g.level}">Lv. ${g.level}</td>
      <td data-label="Galibiyet" data-value="${g.wins}">${g.wins}</td>
      <td data-label="Puan" data-value="${g.points}">${g.points.toLocaleString('tr-TR')}</td>
    </tr>`).join('');
}

async function loadLiveServerData() {
  try {
    const [statusRes, rankRes] = await Promise.all([fetch('/api/status'), fetch('/api/rankings')]);
    if (statusRes.ok) {
      const st = await statusRes.json();
      $('#live-status-text').textContent = st.dbConnected
        ? `Canlı DB • ${st.onlineCount} Aktif • ${st.totalPlayers} Karakter`
        : 'MySQL Kapalı (Örnek Mod) • 1-120 Official';
      $('#status-dot').style.background = st.dbConnected ? 'var(--emerald)' : '#facc15';
    }
    if (rankRes.ok) {
      const data = await rankRes.json();
      livePlayers = data.players;
      liveGuilds = data.guilds;
      rankingBadge.textContent = data.source === 'live' ? 'Canlı DB' : 'Örnek Veri (MySQL Kapalı)';
      renderRankings();
    }
  } catch {
    rankingBadge.textContent = 'Örnek Veri';
  }
}
loadLiveServerData();

function sortTableBy(table, button) {
  const th = button.closest('th');
  const tbody = table.tBodies[0];
  const direction = th.getAttribute('aria-sort') === 'ascending' ? 'descending' : 'ascending';
  const factor = direction === 'ascending' ? 1 : -1;
  const idx = th.cellIndex;
  const type = th.dataset.type;

  for (const h of table.tHead.rows[0].cells) h.removeAttribute('aria-sort');
  th.setAttribute('aria-sort', direction);

  const val = (row) => row.cells[idx].dataset.value ?? row.cells[idx].textContent.trim();
  const rows = [...tbody.rows].sort((a, b) =>
    factor * (type === 'number' ? Number(val(a)) - Number(val(b)) : collator.compare(val(a), val(b)))
  );

  for (const row of rows) {
    if (tbody.moveBefore) tbody.moveBefore(row, null);
    else tbody.appendChild(row);
  }
  sortStatus.textContent = `${button.textContent.trim()} sütununa göre sıralandı (${rows.length} satır).`;
}

for (const table of [$('#players-table'), $('#guilds-table')]) {
  table.addEventListener('command', (e) => {
    if (e.command === '--sort') sortTableBy(table, e.source);
  });
  if (!('commandForElement' in HTMLButtonElement.prototype)) {
    for (const btn of table.tHead.querySelectorAll('button[command="--sort"]')) {
      btn.addEventListener('click', () => sortTableBy(table, btn));
    }
  }
}

$$('[data-rank-tab]').forEach((btn) => {
  btn.addEventListener('click', () => {
    const showPlayers = btn.dataset.rankTab === 'players';
    $$('[data-rank-tab]').forEach((b) => {
      const active = b === btn;
      b.classList.toggle('is-active', active);
      b.setAttribute('aria-pressed', String(active));
    });
    $('#players-panel').hidden = !showPlayers;
    $('#guilds-panel').hidden = showPlayers;
  });
});

$('#rank-empire').addEventListener('change', renderRankings);
$('#rank-search').addEventListener('input', renderRankings);
renderRankings();

/* --- 6. Systems, Talismans, Dungeons & FAQs --- */
$('#systems-grid').innerHTML = SYSTEMS.map(
  (s) => `<article class="obsidian-card"><h3>${s.title}</h3><p>${s.desc}</p></article>`
).join('');

const talismanTablist = $('#talisman-tablist');
const talismanDetails = $('#talisman-details');

talismanTablist.innerHTML = TALISMANS.map(
  (t, i) => `<button type="button" class="talisman-btn" role="tab" aria-selected="${i === 0}" data-talisman="${t.id}" style="border-inline-start: 3px solid ${t.color}">${t.name}</button>`
).join('');

function renderTalisman(id) {
  const t = TALISMANS.find((x) => x.id === id) ?? TALISMANS[0];
  const tiers = [25, 50, 100, 150, 200];
  talismanDetails.innerHTML = `<div class="talisman-tiers">${tiers
    .map((lv) => `<div class="tier-card"><div class="tier-level">+${lv}</div><div class="tier-stat">+%${Math.round(lv * 0.25)} ${t.element} Gücü</div></div>`)
    .join('')}</div>`;
}

talismanTablist.addEventListener('click', (e) => {
  const btn = e.target.closest('[role="tab"]');
  if (!btn) return;
  $$('[role="tab"]', talismanTablist).forEach((t) => t.setAttribute('aria-selected', String(t === btn)));
  renderTalisman(btn.dataset.talisman);
});
renderTalisman(TALISMANS[0].id);

$('#dungeons-grid').innerHTML = DUNGEONS.map(
  (d) => `<article class="dungeon-card">
    <div><h3>${d.name}</h3><p class="dungeon-boss">Patron: ${d.boss}</p></div>
    <div class="dungeon-meta"><span class="dungeon-lv">${d.level}</span><span class="dungeon-el">${d.element}</span></div>
  </article>`
).join('');

$('#faq-list').innerHTML = FAQS.map(
  (f, i) => `<details class="faq-item"${i === 0 ? ' open' : ''}><summary>${f.q}</summary><p>${f.a}</p></details>`
).join('');

/* --- 7. Modal Fallbacks & Register Form Validation --- */
if (!('commandForElement' in HTMLButtonElement.prototype)) {
  $$('button[command="show-modal"]').forEach((btn) =>
    btn.addEventListener('click', () => $(`#${btn.getAttribute('commandfor')}`)?.showModal())
  );
  $$('button[command="close"]').forEach((btn) =>
    btn.addEventListener('click', () => $(`#${btn.getAttribute('commandfor')}`)?.close())
  );
}

if (!('closedBy' in HTMLDialogElement.prototype)) {
  const outside = (e, d) => {
    const r = d.getBoundingClientRect();
    return e.clientX < r.left || e.clientX > r.right || e.clientY < r.top || e.clientY > r.bottom;
  };
  $$('dialog[closedby="any"]').forEach((d) => {
    let down = false;
    d.addEventListener('pointerdown', (e) => { down = outside(e, d); });
    d.addEventListener('pointerup', (e) => { if (down && outside(e, d)) d.close(); });
  });
}

$('#register-form').addEventListener('submit', async (e) => {
  e.preventDefault();
  const form = e.currentTarget;
  const msg = $('#register-msg');
  if (!form.checkValidity()) {
    msg.style.color = '#f87171';
    msg.textContent = 'Lütfen tüm alanları kurallara uygun doldurun (7 haneli silme kodu dahil).';
    form.reportValidity();
    return;
  }

  msg.style.color = 'var(--gold)';
  msg.textContent = 'Hesap oluşturuluyor...';
  try {
    const res = await fetch('/api/register', {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({
        login: form.username.value.trim(),
        email: form.email.value.trim(),
        password: form.password.value,
        socialId: form.deleteCode.value.trim()
      })
    });
    const data = await res.json();
    if (!res.ok || !data.ok) {
      msg.style.color = '#f87171';
      msg.textContent = data.error || 'Kayıt başarısız oldu.';
      return;
    }
    msg.style.color = '#3dd68c';
    msg.textContent = data.message;
    form.reset();
  } catch {
    msg.style.color = '#f87171';
    msg.textContent = 'Sunucuya ulaşılamadı. `Baslat_Web.bat` ile çalıştırdığınızdan emin olun.';
  }
});
