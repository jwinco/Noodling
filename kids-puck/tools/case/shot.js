const { chromium } = require('playwright'); const http = require('http'); const fs = require('fs'); const path = require('path');
const dir = __dirname;
const srv = http.createServer((q, s) => { const f = path.join(dir, decodeURIComponent(q.url.split('?')[0])); fs.readFile(f, (e, d) => { if (e) { s.writeHead(404); s.end(); return; }
  s.writeHead(200, { 'content-type': f.endsWith('.html') ? 'text/html' : f.endsWith('.js') ? 'text/javascript' : 'application/octet-stream' }); s.end(d); }); }).listen(8765);
(async () => {
  const b = await chromium.launch({ args: ['--use-gl=swiftshader', '--enable-unsafe-swiftshader'] });
  for (const spec of process.argv.slice(2)) {
    const [name, qs] = spec.split('|'); const p = await b.newPage({ viewport: { width: 1200, height: 1200 } });
    p.on('console', m => console.log(name, m.text()));
    await p.goto('http://localhost:8765/scene.html?' + qs); await p.waitForFunction(() => document.title === 'done', null, { timeout: 60000 });
    await (await p.$('canvas')).screenshot({ path: path.join(dir, name + '.png'), omitBackground: true }); await p.close();
  }
  await b.close(); srv.close();
})();
