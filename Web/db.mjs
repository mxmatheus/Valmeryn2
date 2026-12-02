import { createHash } from 'node:crypto';
import mysql from 'mysql2/promise';

const DB_CONFIG = {
  host: process.env.VALMERYN_DB_HOST || '127.0.0.1',
  port: Number(process.env.VALMERYN_DB_PORT || 3307),
  user: process.env.VALMERYN_DB_USER || 'mt2',
  password: process.env.VALMERYN_DB_PASS || 'mt2!@#',
  connectTimeout: 2500
};

let pool;
function getPool() {
  if (!pool) {
    pool = mysql.createPool({ ...DB_CONFIG, waitForConnections: true, connectionLimit: 5 });
  }
  return pool;
}

const JOB_NAMES = ['Savaşçı', 'Ninja', 'Sura', 'Şaman', 'Savaşçı', 'Ninja', 'Sura', 'Şaman', 'Lycan'];
const EMPIRE_NAMES = { 1: 'Shinsoo', 2: 'Chunjo', 3: 'Jinno' };

/** Metin2 / MySQL native PASSWORD() hash: '*' + uppercase SHA1(raw SHA1(plain)) */
export function hashMetin2Password(plain) {
  const stage1 = createHash('sha1').update(plain, 'utf8').digest();
  const stage2 = createHash('sha1').update(stage1).digest('hex').toUpperCase();
  return `*${stage2}`;
}

export async function getServerStatus() {
  const p = getPool();
  const [[online]] = await p.query(
    "SELECT COUNT(*) AS cnt FROM player.player WHERE last_play > DATE_SUB(NOW(), INTERVAL 15 MINUTE)"
  );
  const [[players]] = await p.query("SELECT COUNT(*) AS cnt FROM player.player WHERE name NOT LIKE '[%'");
  const [[guilds]] = await p.query("SELECT COUNT(*) AS cnt FROM player.guild");
  return {
    dbConnected: true,
    onlineCount: Number(online.cnt || 0),
    totalPlayers: Number(players.cnt || 0),
    totalGuilds: Number(guilds.cnt || 0)
  };
}

export async function getLiveRankings() {
  const p = getPool();
  const [playerRows] = await p.query(`
    SELECT
      pl.name,
      pl.job,
      pl.level,
      pl.conqueror_level AS champ,
      FLOOR(pl.playtime / 60) AS hours,
      COALESCE(pi.empire, 1) AS empire_id,
      COALESCE(g.name, '—') AS guild
    FROM player.player pl
    LEFT JOIN player.player_index pi ON pi.id = pl.account_id
    LEFT JOIN player.guild_member gm ON gm.pid = pl.id
    LEFT JOIN player.guild g ON g.id = gm.guild_id
    WHERE pl.name NOT LIKE '[%'
    ORDER BY pl.conqueror_level DESC, pl.level DESC, pl.exp DESC, pl.playtime DESC
    LIMIT 50
  `);

  const [guildRows] = await p.query(`
    SELECT
      g.name,
      COALESCE(pl.name, '—') AS leader,
      COALESCE(pi.empire, 1) AS empire_id,
      g.level,
      g.win AS wins,
      g.ladder_point AS points
    FROM player.guild g
    LEFT JOIN player.player pl ON pl.id = g.master
    LEFT JOIN player.player_index pi ON pi.id = pl.account_id
    ORDER BY g.ladder_point DESC, g.win DESC, g.level DESC
    LIMIT 30
  `);

  return {
    players: playerRows.map((r, i) => ({
      rank: i + 1,
      name: r.name,
      cls: JOB_NAMES[r.job] || 'Savaşçı',
      empire: EMPIRE_NAMES[r.empire_id] || 'Shinsoo',
      level: Number(r.level),
      champ: Number(r.champ || 0),
      guild: r.guild,
      hours: Number(r.hours || 0)
    })),
    guilds: guildRows.map((g, i) => ({
      rank: i + 1,
      name: g.name,
      leader: g.leader,
      empire: EMPIRE_NAMES[g.empire_id] || 'Shinsoo',
      level: Number(g.level || 1),
      wins: Number(g.win ?? g.wins ?? 0),
      points: Number(g.points || 0)
    }))
  };
}

export async function registerAccount({ login, password, email, socialId }) {
  if (!/^[a-zA-Z0-9_]{4,16}$/.test(login)) {
    return { ok: false, status: 400, error: 'Kullanıcı adı 4–16 karakter (harf, rakam, _) olmalıdır.' };
  }
  if (typeof password !== 'string' || password.length < 6 || password.length > 30) {
    return { ok: false, status: 400, error: 'Şifre 6–30 karakter arasında olmalıdır.' };
  }
  if (typeof email !== 'string' || !/^[^\s@]+@[^\s@]+\.[^\s@]+$/.test(email) || email.length > 64) {
    return { ok: false, status: 400, error: 'Geçerli bir e-posta adresi girin.' };
  }
  if (!/^\d{7}$/.test(socialId)) {
    return { ok: false, status: 400, error: 'Karakter silme kodu tam 7 rakamdan oluşmalıdır.' };
  }

  const p = getPool();
  const [existing] = await p.query('SELECT id FROM account.account WHERE login = ? LIMIT 1', [login]);
  if (existing.length > 0) {
    return { ok: false, status: 409, error: 'Bu kullanıcı adı zaten kayıtlı.' };
  }

  const hashed = hashMetin2Password(password);
  await p.query(
    `INSERT INTO account.account (login, password, social_id, email, create_time, status)
     VALUES (?, ?, ?, ?, NOW(), 'OK')`,
    [login, hashed, socialId, email]
  );
  return { ok: true, status: 201, message: `Hesabın oluşturuldu: ${login}. Oyuna giriş yapabilirsin!` };
}
