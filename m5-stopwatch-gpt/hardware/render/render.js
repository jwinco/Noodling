// Renders the Party Puck pictures into ../renders/ with three.js in
// Chromium. Run from this folder: npm install, then node render.js
// (needs Playwright; the cloud sessions have it). Optional: a view name
// to render just that one, e.g. node render.js hero
const http = require('http');
const fs = require('fs');
const path = require('path');
const { chromium } = require('playwright');

const root = path.resolve(__dirname, '..', '..'); // m5-stopwatch/
const out = path.resolve(__dirname, '..', 'renders');
const types = { '.html': 'text/html', '.js': 'text/javascript', '.png': 'image/png', '.stl': 'model/stl' };

const views = [
  ['hero', 'party-puck-hero.png', 1600, 1200],
  ['back', 'party-puck-back.png', 1600, 1200],
  ['exploded', 'party-puck-exploded.png', 1400, 1800],
  ['worn', 'party-puck-worn.jpg', 1600, 1200],
  ['crew', 'party-puck-crew.png', 2000, 1000],
  ['side', 'party-puck-side.png', 1600, 900],
  ['parts', 'party-puck-parts.png', 1600, 1000],
];

(async () => {
  const server = http.createServer((req, res) => {
    const file = path.join(root, decodeURIComponent(req.url.split('?')[0]));
    if (!file.startsWith(root) || !fs.existsSync(file)) { res.writeHead(404); res.end(); return; }
    res.writeHead(200, { 'Content-Type': types[path.extname(file)] || 'application/octet-stream' });
    fs.createReadStream(file).pipe(res);
  }).listen(0);
  const port = server.address().port;
  fs.mkdirSync(out, { recursive: true });
  const browser = await chromium.launch({ args: ['--use-angle=swiftshader', '--enable-unsafe-swiftshader'] });
  const only = process.argv[2];
  for (const [view, name, w, h] of views) {
    if (only && only !== view) continue;
    const page = await browser.newPage({ viewport: { width: w, height: h } });
    page.on('console', (m) => { if (m.type() === 'error') console.log(view, m.text()); });
    page.on('pageerror', (e) => console.log(view, e.message));
    await page.goto(`http://localhost:${port}/hardware/render/scene.html#view=${view}&w=${w}&h=${h}`);
    await page.waitForFunction(() => window.__done === true, null, { timeout: 120000 });
    await page.locator('canvas').screenshot({ path: path.join(out, name) });
    console.log('wrote', name);
    await page.close();
  }
  // A turntable: the Puck spinning, as frames for spin.gif (made by
  // make_gif.py, which needs Pillow).
  if (!only || only === 'spin') {
    const frames = path.join(out, 'spin-frames');
    fs.mkdirSync(frames, { recursive: true });
    const page = await browser.newPage({ viewport: { width: 640, height: 480 } });
    for (let i = 0; i < 48; i++) {
      await page.goto(`http://localhost:${port}/hardware/render/scene.html#view=hero&w=640&h=480&angle=${i * 7.5}&n=${i}`);
      await page.reload();
      await page.waitForFunction(() => window.__done === true, null, { timeout: 120000 });
      await page.locator('canvas').screenshot({ path: path.join(frames, `f${String(i).padStart(2, '0')}.png`) });
    }
    await page.close();
    console.log('wrote spin-frames');
  }
  await browser.close();
  server.close();
})();
