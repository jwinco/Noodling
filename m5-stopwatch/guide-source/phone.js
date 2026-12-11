const { chromium, devices } = require('playwright');
(async () => {
  const b = await chromium.launch();
  const ctx = await b.newContext({ ...devices['iPhone 13'] });
  const p = await ctx.newPage();
  // node phone.js <folder> [tap]: with tap, the TAP remote (phone/?tap) for the TAP guide (update 49).
  const tap = process.argv[3] === 'tap';
  await p.goto('file:///home/user/noodling/m5-stopwatch/web/phone/index.html' + (tap ? '?tap' : ''));
  const out = process.argv[2];
  // Before connecting.
  await p.screenshot({ path: out + '/connect.png' });
  // Pretend to be connected, with a watch's answers.
  await p.evaluate((tap) => {
    document.getElementById('controls').classList.remove('off');
    heard('patterns 0|Orbits|Plasma|Disco Ball|VU Meter|Analog VU|Star Field|Name Plinko|Tumble|Marble Maze|Warp Tunnel|Mandala');
    heard('status name=Jeff|crew=' + (tap ? 'TAP' : 'B14') + '|sync=0|pattern=10|bright=70|flight=WN 1234|wifi=0|sets=3|lockcode=1|locked=0|autolock=30');
    heard('alert ' + (tap ? 'Sam' : 'Molly') + ' NEEDS HELP - close');
    heard('alert Timer John: time is up!');
    const t = 1788053400;
    heard('bounce 0,' + t + ',754,1630,130,166,7,8,120,8,1,best one yet');
    heard('bounce 1,' + (t - 86400) + ',380,690,109,130,5,6,60,6,-1,');
    heard('bounce end');
    const set = (id, v) => { document.getElementById(id).value = v; };
    set('lostName', 'Jeff W');
    set('lostPhone', '208-555-0142');
    set('lostEmail', 'jeff@example.com');
    set('lostCamp', tap ? 'Camp TAP, 7:30 & D' : 'Camp Gate B14, 7:30 & D');
    set('lockCode', 'ABBA');
    set('timerName', 'John');
    set('meet', '9:00 & Esplanade');
    set('bdays', tap ? 'Sam 03-14\nJustin 07-02' : 'Molly 03-14\nJustin 07-02');
    set('sets', 'Sat 20:30 Opener @ Main Stage\nSat 22:00 Headliner @ Main Stage\nSat 23:30 Late DJ @ Tent');
  }, tap);
  await p.screenshot({ path: out + '/top.png' });
  const cards = await p.$$('.card');
  let i = 0;
  for (const c of cards) {
    // TAP's hidden cards keep their numbers, so card numbers match the B14 guide's.
    if (tap && (await c.evaluate((e) => e.classList.contains('notap')))) { i++; continue; }
    if (!(await c.isVisible())) continue;
    await c.screenshot({ path: out + '/card' + String(i).padStart(2, '0') + '.png' });
    i++;
  }
  await b.close();
})();
