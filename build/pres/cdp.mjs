// Real-time headless Chrome screenshot + diagnostics driver via CDP.
// Usage: node cdp.mjs <width> <height> <tag> [waitMs] [slideList e.g. 1,2,3]
import { spawn } from 'node:child_process';
import fs from 'node:fs';
import path from 'node:path';

const ROOT = '/home/zain/Downloads/parking-management-system';
const OUT = ROOT + '/build/pres';
const CHROME = '/opt/google/chrome/google-chrome';
const W = parseInt(process.argv[2] || '1280', 10);
const H = parseInt(process.argv[3] || '720', 10);
const TAG = process.argv[4] || `cdp_${W}x${H}`;
const WAIT = parseInt(process.argv[5] || '2700', 10);
const SLIDES = (process.argv[6] || '1,2,3,4,5,6').split(',').map(s => parseInt(s, 10));
const PORT = 9300 + Math.floor(Math.random() * 500);
const PROFILE = `${OUT}/cdp_profile_${TAG}_${PORT}`;
const sleep = ms => new Promise(r => setTimeout(r, ms));

fs.mkdirSync(OUT, { recursive: true });
fs.rmSync(PROFILE, { recursive: true, force: true });

const chrome = spawn(CHROME, [
  '--headless=new', '--no-sandbox', '--disable-gpu', '--hide-scrollbars',
  '--force-device-scale-factor=1', '--disable-extensions', '--mute-audio',
  `--window-size=${W},${H}`, `--remote-debugging-port=${PORT}`,
  `--user-data-dir=${PROFILE}`, 'about:blank'
], { stdio: ['ignore', 'ignore', 'pipe'] });
let chromeErr = '';
chrome.stderr.on('data', d => { chromeErr += d.toString(); });

async function waitPort() {
  for (let i = 0; i < 100; i++) {
    try {
      const r = await fetch(`http://127.0.0.1:${PORT}/json/version`);
      if (r.ok) return await r.json();
    } catch (e) { /* retry */ }
    await sleep(100);
  }
  throw new Error('Chrome debugging port did not open: ' + chromeErr.slice(-400));
}

class CDP {
  constructor(ws) { this.ws = ws; this.id = 0; this.pending = new Map(); this.events = []; this.errors = [];
    ws.addEventListener('message', ev => {
      const m = JSON.parse(ev.data);
      if (m.id && this.pending.has(m.id)) {
        const { resolve, reject } = this.pending.get(m.id);
        this.pending.delete(m.id);
        if (m.error) reject(new Error(JSON.stringify(m.error))); else resolve(m.result);
      } else if (m.method) {
        this.events.push(m);
        if (m.method === 'Runtime.exceptionThrown') {
          this.errors.push('EXCEPTION: ' + (m.params.exceptionDetails.exception?.description || m.params.exceptionDetails.text));
        }
        if (m.method === 'Runtime.consoleAPICalled' && (m.params.type === 'error' || m.params.type === 'warning')) {
          this.errors.push('CONSOLE ' + m.params.type + ': ' + m.params.args.map(a => a.value ?? a.description ?? '').join(' '));
        }
        if (m.method === 'Log.entryAdded' && m.params.entry.level === 'error') {
          this.errors.push('LOG: ' + m.params.entry.text);
        }
      }
    });
  }
  send(method, params = {}) {
    const id = ++this.id;
    return new Promise((resolve, reject) => {
      this.pending.set(id, { resolve, reject });
      this.ws.send(JSON.stringify({ id, method, params }));
    });
  }
  async eval(expression) {
    const r = await this.send('Runtime.evaluate', { expression, returnByValue: true, awaitPromise: true });
    if (r.exceptionDetails) throw new Error('eval failed: ' + JSON.stringify(r.exceptionDetails).slice(0, 500));
    return r.result.value;
  }
}

const DIAG = `(() => {
  const slide = document.querySelector('.slide.active');
  if (!slide) return { error: 'no active slide' };
  const vw = innerWidth, vh = innerHeight;
  const out = [];
  const seen = new Set();
  const all = slide.querySelectorAll('*');
  for (const el of all) {
    const cs = getComputedStyle(el);
    if (cs.display === 'none' || cs.visibility === 'hidden') continue;
    if (parseFloat(cs.opacity) < 0.08) continue;
    const r = el.getBoundingClientRect();
    if (r.width < 1 || r.height < 1) continue;
    if (r.right > vw + 1 || r.left < -1 || r.bottom > vh + 1 || r.top < -1) {
      // ignore knowingly clipped/overflow-hidden children inside terminal/cards
      let p = el, clipped = false;
      while (p && p !== slide) {
        const pcs = getComputedStyle(p);
        if (pcs.overflow === 'hidden' || pcs.overflowX === 'hidden' || pcs.overflowY === 'hidden') { clipped = true; break; }
        p = p.parentElement;
      }
      if (clipped) continue;
      const key = el.tagName + '.' + (el.className && el.className.baseVal !== undefined ? el.className.baseVal : el.className || '').toString().split(' ').join('.');
      if (seen.has(key)) continue;
      seen.add(key);
      out.push({ el: key.slice(0, 70), l: Math.round(r.left), t: Math.round(r.top), r: Math.round(r.right), b: Math.round(r.bottom) });
    }
  }
  const rv = slide.querySelectorAll('.rv');
  const rvIn = slide.querySelectorAll('.rv.in');
  const hiddenRv = [];
  for (const e of rv) { if (!e.classList.contains('in') || parseFloat(getComputedStyle(e).opacity) < 0.9) hiddenRv.push((e.className || '').toString().slice(0, 40)); }
  const res = {
    slide: slide.id, vw, vh, scrollW: document.documentElement.scrollWidth, scrollH: document.documentElement.scrollHeight,
    slideScrollH: slide.scrollHeight, slideClientH: slide.clientHeight,
    rv: rv.length, rvIn: rvIn.length, hiddenRv: hiddenRv.slice(0, 8), overflow: out.slice(0, 14), overflowCount: seen.size,
    counter: document.getElementById('curNum')?.textContent
  };
  if (slide.id === 'slide-3') {
    res.live = document.getElementById('exploded')?.classList.contains('live');
    res.svgDrawn = document.getElementById('calloutSvg')?.classList.contains('drawn');
    res.lines = document.querySelectorAll('#calloutSvg .line').length;
    res.lineOpacity = [...document.querySelectorAll('#calloutSvg .line')].map(l => getComputedStyle(l).opacity).join(',');
    res.calloutsOpacity = [...document.querySelectorAll('.callout')].map(c => getComputedStyle(c).opacity).join(',');
    res.cardsOpacity = [...document.querySelectorAll('.class-card')].map(c => getComputedStyle(c).opacity).join(',');
    res.calloutRects = [...document.querySelectorAll('.callout')].map(c => { const r = c.getBoundingClientRect(); return [Math.round(r.left), Math.round(r.top), Math.round(r.width), Math.round(r.height)]; });
  }
  if (slide.id === 'slide-5') {
    res.tlines = [...document.querySelectorAll('.tline')].map(l => getComputedStyle(l).opacity).join(',');
  }
  return res;
})()`;

async function main() {
  const ver = await waitPort();
  const targets = await (await fetch(`http://127.0.0.1:${PORT}/json/list`)).json();
  const page = targets.find(t => t.type === 'page');
  if (!page) throw new Error('no page target');
  const ws = new WebSocket(page.webSocketDebuggerUrl);
  await new Promise((res, rej) => { ws.addEventListener('open', res); ws.addEventListener('error', rej); });
  const cdp = new CDP(ws);
  await cdp.send('Page.enable');
  await cdp.send('Runtime.enable');
  await cdp.send('Log.enable');
  await cdp.send('Emulation.setDeviceMetricsOverride', { width: W, height: H, deviceScaleFactor: 1, mobile: false });
  await cdp.send('Page.navigate', { url: `file://${ROOT}/presentation/index.html#slide-1` });
  await sleep(1400);

  const start = await cdp.eval(`({ fonts: document.fonts.status, deck: !!window.__deck, w: innerWidth, h: innerHeight, sw: document.documentElement.scrollWidth })`);
  console.log(`[${TAG}] start:`, JSON.stringify(start));

  for (const n of SLIDES) {
    await cdp.eval(`window.__deck.goTo(${n - 1})`);
    await sleep(WAIT);
    const diag = await cdp.eval(DIAG);
    const shot = await cdp.send('Page.captureScreenshot', { format: 'png', fromSurface: true });
    const file = `${OUT}/${TAG}_s${n}.png`;
    fs.writeFileSync(file, Buffer.from(shot.data, 'base64'));
    console.log(`[${TAG}] slide ${n}:`, JSON.stringify(diag));
  }
  console.log(`[${TAG}] errors:`, JSON.stringify(cdp.errors));
  ws.close();
  chrome.kill('SIGKILL');
  await sleep(300);
  fs.rmSync(PROFILE, { recursive: true, force: true });
}

main().catch(async e => {
  console.error('FAILED:', e.message);
  try { chrome.kill('SIGKILL'); } catch (_) {}
  process.exit(1);
});
