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
    heard('parental bdays=Grandma 03-14|Uncle Bob 12-27|Artemis 09-02');
    heard('parental counts=1:2027-01-06:First day of school|4:07-15:Beach week');
    heard('dusty stage=Moth|days=5.2|food=80|water=65|fun=90|energy=70|clean=100|asleep=0|tricks=4|book=8|lonely=0');
  });
  const shot = async (sel, file) => {
    const el = await p.$(sel);
    await el.screenshot({ path: path.join(__dirname, 'img', file) });
  };
  // Each card found by its title, so new cards don't shift the pictures.
  const card = async (title, file) => {
    for (const c of await p.$$('.card')) {
      const h = await c.$('h2');
      const text = h ? await h.textContent() : '';
      if ((title === '' && !h) || text === title) return c.screenshot({ path: path.join(__dirname, 'img', file) });
    }
    throw new Error('No card ' + title);
  };
  await card('', 'phone-connect.png');
  await card('Today', 'phone-today.png');
  await card('The pet', 'phone-dusty.png');
  await card('Screen time', 'phone-time.png');
  await card('Screen lock times', 'phone-quiet.png');
  await card('Apps', 'phone-apps.png');
  await card('Birthdays', 'phone-birthdays.png');  // update 23
  await card('Countdowns', 'phone-countdowns.png');
  await b.close();
})();
