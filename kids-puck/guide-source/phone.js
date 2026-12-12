// Screenshots of the grown-ups' phone page (web/phone/) for the guide, filled
// in with made-up readings as if a watch had answered. Run from here:
//   node phone.js
const { chromium } = require('playwright');
const path = require('path');
(async () => {
  const b = await chromium.launch();
  const p = await b.newPage({ viewport: { width: 400, height: 800 }, deviceScaleFactor: 2 });
  await p.goto('file://' + path.resolve(__dirname, '../web/phone/index.html'));
  await p.evaluate(() => {
    document.getElementById('controls').classList.remove('off');
    document.getElementById('status').textContent = 'Connected. Your PIN is set.';
    document.getElementById('pin').value = '2468';
    heard('parental pin=1|daily=60|used=25|bonus=0|left=35|quiet=19:30-7:00|restok=36,51|block=|rest=none|clock=1');
    heard('kidapps Clock|36:Clock');
    heard('kidapps Dusty|92:Dusty');
    heard('kidapps Learn|94:Picture Words|95:Numbers|96:Copy Me');
    heard('dusty stage=Moth|days=5.2|food=80|water=65|fun=90|energy=70|clean=100|asleep=0|tricks=4|book=8|lonely=0');
  });
  const shot = async (sel, file) => {
    const el = await p.$(sel);
    await el.screenshot({ path: path.join(__dirname, 'img', file) });
  };
  const cards = await p.$$('.card');
  await cards[0].screenshot({ path: path.join(__dirname, 'img', 'phone-connect.png') });
  await cards[2].screenshot({ path: path.join(__dirname, 'img', 'phone-today.png') });
  await cards[3].screenshot({ path: path.join(__dirname, 'img', 'phone-dusty.png') });
  await cards[4].screenshot({ path: path.join(__dirname, 'img', 'phone-time.png') });
  await cards[5].screenshot({ path: path.join(__dirname, 'img', 'phone-quiet.png') });
  await cards[6].screenshot({ path: path.join(__dirname, 'img', 'phone-apps.png') });
  await b.close();
})();
