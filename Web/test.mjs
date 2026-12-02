import assert from 'node:assert/strict';
import { readFileSync, existsSync } from 'node:fs';
import { CLASSES, EQUIP_TYPES, BONUSES, PLAYERS, GUILDS, SYSTEMS, TALISMANS, DUNGEONS, FAQS } from './data.js';
import { hashMetin2Password } from './db.mjs';

// 1. Every equipment category must have both normal (1-5) and rare (6-7) bonuses
for (const eq of EQUIP_TYPES) {
  assert.ok(BONUSES.normal[eq.id]?.length > 0, `Missing normal bonuses for ${eq.id}`);
  assert.ok(BONUSES.rare[eq.id]?.length > 0, `Missing rare bonuses for ${eq.id}`);
}

// 2. Classes & stats bounds
assert.equal(CLASSES.length, 5, 'Expected 5 Metin2 classes including Lycan');
for (const c of CLASSES) {
  assert.ok(c.paths.length >= 1, `Class ${c.id} missing paths`);
  for (const [k, v] of Object.entries(c.stats)) {
    assert.ok(v > 0 && v <= 100, `Invalid stat ${k}=${v} for ${c.id}`);
  }
}

// 3. Rankings integrity
const validEmpires = new Set(['Shinsoo', 'Chunjo', 'Jinno']);
for (const p of PLAYERS) assert.ok(validEmpires.has(p.empire), `Invalid empire ${p.empire}`);
for (const g of GUILDS) assert.ok(validEmpires.has(g.empire), `Invalid guild empire ${g.empire}`);
assert.ok(SYSTEMS.length >= 6 && TALISMANS.length === 6 && DUNGEONS.length >= 8 && FAQS.length >= 4);

// 4. HTML IDs referenced by app.js exist
const html = readFileSync(new URL('./index.html', import.meta.url), 'utf8');
for (const id of ['site-header', 'site-menu', 'toc-toggle', 'toc-drawer', 'class-tablist', 'equip-tablist', 'players-table', 'guilds-table', 'download-dialog', 'register-dialog', 'register-form']) {
  assert.ok(html.includes(`id="${id}"`), `Missing HTML element #${id}`);
}

// 5. Metin2 MySQL PASSWORD() hash check (known vector: PASSWORD('123456') === '*6BB4837EB74329105EE4568DDA7DC67ED2CA2AD9')
assert.equal(hashMetin2Password('123456'), '*6BB4837EB74329105EE4568DDA7DC67ED2CA2AD9');

// 6. Generated visual assets exist
for (const asset of ['./assets/hero-bg.jpg', './assets/classes-art.jpg', './assets/dungeon-art.jpg', './favicon.svg']) {
  assert.ok(existsSync(new URL(asset, import.meta.url)), `Missing asset ${asset}`);
}

console.log('Valmeryn2 Web checks passed: all data, Metin2 hash, assets, rankings, and DOM hooks verified.');
