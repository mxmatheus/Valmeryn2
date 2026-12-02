import { createServer } from 'node:http';
import { readFile } from 'node:fs/promises';
import { extname, resolve, sep } from 'node:path';
import { fileURLToPath } from 'node:url';
import { getLiveRankings, getServerStatus, registerAccount } from './db.mjs';
import { PLAYERS, GUILDS } from './data.js';

const WEB_ROOT = resolve(fileURLToPath(new URL('.', import.meta.url)));
const PORT = Number(process.env.PORT || 3000);

const MIME = {
  '.html': 'text/html; charset=utf-8',
  '.css': 'text/css; charset=utf-8',
  '.js': 'text/javascript; charset=utf-8',
  '.mjs': 'text/javascript; charset=utf-8',
  '.json': 'application/json; charset=utf-8',
  '.png': 'image/png',
  '.jpg': 'image/jpeg',
  '.webp': 'image/webp',
  '.svg': 'image/svg+xml'
};

function sendJson(res, status, data) {
  res.writeHead(status, { 'Content-Type': 'application/json; charset=utf-8' });
  res.end(JSON.stringify(data));
}

async function readJsonBody(req) {
  const chunks = [];
  let size = 0;
  for await (const chunk of req) {
    size += chunk.length;
    if (size > 8192) throw new Error('BODY_TOO_LARGE');
    chunks.push(chunk);
  }
  return JSON.parse(Buffer.concat(chunks).toString('utf8'));
}

const server = createServer(async (req, res) => {
  const url = new URL(req.url || '/', `http://${req.headers.host || 'localhost'}`);

  if (req.method === 'GET' && url.pathname === '/api/status') {
    try {
      return sendJson(res, 200, await getServerStatus());
    } catch {
      return sendJson(res, 200, { dbConnected: false, onlineCount: 0, totalPlayers: PLAYERS.length, totalGuilds: GUILDS.length });
    }
  }

  if (req.method === 'GET' && url.pathname === '/api/rankings') {
    try {
      const live = await getLiveRankings();
      return sendJson(res, 200, { source: 'live', ...live });
    } catch (err) {
      return sendJson(res, 200, { source: 'fallback', reason: err.code || err.message, players: PLAYERS, guilds: GUILDS });
    }
  }

  if (req.method === 'POST' && url.pathname === '/api/register') {
    try {
      const body = await readJsonBody(req);
      const result = await registerAccount(body);
      return sendJson(res, result.status, result);
    } catch (err) {
      if (err.message === 'BODY_TOO_LARGE') return sendJson(res, 413, { ok: false, error: 'İstek boyutu çok büyük.' });
      if (err instanceof SyntaxError) return sendJson(res, 400, { ok: false, error: 'Geçersiz JSON.' });
      return sendJson(res, 503, { ok: false, error: 'Veritabanına bağlanılamadı. MySQL (3307) açık olduğundan emin olun.' });
    }
  }

  if (req.method !== 'GET' && req.method !== 'HEAD') {
    return sendJson(res, 405, { error: 'Method Not Allowed' });
  }

  const relPath = url.pathname === '/' ? 'index.html' : url.pathname.replace(/^\/+/, '');
  const target = resolve(WEB_ROOT, relPath);
  if (target !== WEB_ROOT && !target.startsWith(WEB_ROOT + sep)) {
    res.writeHead(403);
    return res.end('Forbidden');
  }

  try {
    const buf = await readFile(target);
    res.writeHead(200, { 'Content-Type': MIME[extname(target)] || 'application/octet-stream' });
    res.end(req.method === 'HEAD' ? undefined : buf);
  } catch {
    res.writeHead(404, { 'Content-Type': 'text/plain; charset=utf-8' });
    res.end('404 Not Found');
  }
});

server.listen(PORT, () => {
  console.log(`Valmeryn2 Web sunucusu aktif: http://localhost:${PORT}`);
});
