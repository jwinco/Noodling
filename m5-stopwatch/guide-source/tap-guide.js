// The TAP guide (update 49; update 59's news): guide.html, retold for the TAP build. TAP has
// nothing of Boise, B14, Santa Rampage or Celeste, and its seasonal shows and
// apps sit in one Seasonal group. This loads guide.html, makes those changes
// in the page, then prints the PDF, so the two guides never drift apart.
//
//   node tap-guide.js "$PWD/guide.html" "$PWD/../TAP-Guide.pdf"
//
// Every change looks its target up by text and stops with an error if it is
// not there, so a rewrite of guide.html can't slip Boise into TAP's guide.
// At the end it lists any word TAP shouldn't have that is still on a page.
const { chromium } = require('playwright');

(async () => {
  const b = await chromium.launch();
  const p = await b.newPage();
  await p.goto('file://' + process.argv[2]);
  await p.waitForTimeout(500);
  const left = await p.evaluate(() => {
    const all = (sel) => Array.from(document.querySelectorAll(sel));
    const find = (sel, text) => {
      const el = all(sel).find((e) => e.textContent.includes(text));
      if (!el) throw new Error('TAP guide: no ' + sel + ' with "' + text + '"');
      return el;
    };
    const page = (heading) => find('.page', heading);
    const drop = (sel, text) => find(sel, text).remove();
    const set = (sel, text, html) => { find(sel, text).innerHTML = html; };

    // Cover: the champagne logo and TAP's name.
    const cover = document.querySelector('.cover');
    cover.querySelector('h1').innerHTML =
      '<svg viewBox="0 0 120 120" width="110" height="110" style="display:block;margin:0 auto 6px">' +
      '<g transform="rotate(-32 60 70)"><rect x="50" y="52" width="20" height="54" rx="7" fill="#1f6b3a"/>' +
      '<path d="M53 52 L56 34 L64 34 L67 52 Z" fill="#1f6b3a"/><rect x="54" y="30" width="12" height="9" fill="#e9c46a"/>' +
      '<rect x="51" y="70" width="18" height="16" fill="#f4e4b8"/></g>' +
      '<rect x="74" y="6" width="10" height="13" rx="3" fill="#d9a066" transform="rotate(28 79 12)"/>' +
      '<g fill="#ffe08a"><circle cx="70" cy="26" r="3"/><circle cx="62" cy="18" r="2.4"/><circle cx="80" cy="30" r="2.6"/>' +
      '<circle cx="88" cy="22" r="2"/><circle cx="66" cy="10" r="1.8"/></g></svg>TAP';
    cover.querySelector('.tag').textContent =
      'A beat-reactive light show you wear, with a crew radio, a clock and a pile of party tools';
    const gate = cover.querySelector('img[src="img/gate.png"]');
    if (gate) gate.setAttribute('src', 'img/burn.png');

    // What's new: TAP's own news.
    set('.page', "What's new in update", `
  <h2>What's new in update 68</h2>
  <p class="small">This is the guide for the <b>TAP</b> build. Every update is listed in <b>CHANGELOG.md</b> on GitHub
  (github.com/jwinco/Noodling, m5-stopwatch folder).</p>
  <h3>Update 68: a checks card</h3>
  <p class="small" style="margin:0 0 4px">The phone page has a new <b>Checking the watch</b> card that says which check
  to use when it restarts by itself, a show stutters, the battery runs down or taps land in the wrong place.</p>
  <h3>Update 67: starts where you left off, and a better watch log</h3>
  <p class="small" style="margin:0 0 4px">The watch now <b>starts on the last thing you had showing</b>, not the Clock
  (after a crash it starts on the Clock, to be safe). To start on the Clock again: Settings, Screen, Start with.
  <b>Settings, System checks</b> has every check in one place: the update the watch has, Watch log, a new <b>Speed check</b>
  (the slowest moments since it started), Battery and Touch check. On the phone page the Watch log card has a
  <b>Copy</b> button and always reads the log fresh, speed check included. Two crash-log fixes from the kids' watches.</p>
  <h3>Update 66: the Nutcracker Badge</h3>
  <div style="display:flex;gap:10px;margin:2px 0 4px;align-items:center">
    <div style="flex:0 0 1.1in;text-align:center"><img class="watch" src="img/nutcracker.png" style="width:100%"><div class="cap">Nutcracker Badge</div></div>
    <p class="small" style="margin:0">A new Christmas show in <b>Seasonal, Seasonal Lights</b>: a wooden nutcracker soldier in a gold
    badge, made as a 3D model and lit like a photo, so the lacquer shines and the beard looks like real fur. His jaw
    cracks down on every kick, his eyes glance about, a glint runs round the gold and snow falls behind him. Tap him and
    he chomps and looks your way.</p>
  </div>
  <h3>Update 65: it buzzes for messages and alerts, and keeps a log</h3>
  <p class="small" style="margin:0 0 4px"><b>Buzz for alerts</b>: the watch vibrates when a message, a meet-up or any
  alert pops up; a long buzz for a fall or the hot potato, three for a timer, a SHOUT or a call for help. Silent stops
  them, except a call for help; Settings, Sound and beat, Buzz for alerts turns them off. <b>Watch log</b> (Settings,
  System checks): what the watch did lately and the last crash, also on the phone page to download and send. First
  tried on the kids' watches: sleeping with both top buttons can no longer get stuck, and the buttons wake it reliably.</p>
  <h3>Update 64: Devin's Fun Meter in the visualizers build</h3>
  <p class="small" style="margin:0 0 4px">The <b>Visualizers only</b> install has Devin's Fun Meter too now, last in the list:
  press A once from the first show to reach it. Nothing else changed.</p>
  <h3>Update 63: Devin's Fun Meter, newest dial, now with the light shows</h3>
  <div style="display:flex;gap:10px;margin:2px 0 4px;align-items:center">
    <div style="flex:0 0 1.1in;text-align:center"><img class="watch" src="img/devin-meter.png" style="width:100%"><div class="cap">Devin's Fun Meter</div></div>
    <p class="small" style="margin:0">Devin's latest artwork for his meter: the glass window has straight edges now, as on a
    real panel meter. It was only in the Party group, so it was hard to find with the other visualizers: it is now in
    <b>Light Shows, Beat Shows</b> (and so in All Light Shows) as well as Party.</p>
  </div>
<div class="foot"><span>TAP</span><span>2</span></div>`);

    // What it is.
    find('th', 'B14 friend build').textContent = 'TAP build (full)';
    set('.hl div', 'Santa Rampage.', '<b>Seasonal.</b> North Pole cues for the whole crew, mistletoe, dares and a lump of ' +
      'coal; in Light Shows, quiet holiday pieces and fifteen Christmas light shows.');

    // The Rampage night is Boise's: gone. The apps, cues and shows stay, renamed.
    page('Santa Rampage: Saturday').remove();
    find('h2', 'The Santa Rampage apps').textContent = 'The Seasonal apps';
    const apps = page('The Seasonal apps');
    apps.querySelector('h2').insertAdjacentHTML('afterend', '<p>Five apps in the <b>Seasonal</b> group, all on the beat.</p>');
    find('.pfeat', 'Mistletoe').querySelector('div').innerHTML = '<h3>Mistletoe</h3>' +
      'Open it and hold it up. When someone in the crew also has Mistletoe open and comes right up close, it drops on both ' +
      'screens with floating hearts: "You and Molly. Kiss, hug or high five: your call. Ask first." Tap to wave it off with ' +
      'them for two minutes. Can be switched off: Settings, Extras, <b>Mistletoe</b>.';
    find('h2', 'North Pole Control: the Rampage cues').textContent = 'North Pole Control: the seasonal cues';
    find('.pfeat', 'On the phone page, for the DJ booth').querySelector('div').innerHTML =
      '<h3 style="margin-top:0">On the phone page, for the DJ booth</h3>' +
      'The <b>North Pole Control</b> card has the same six cues as big buttons, a word picker for Spell it out (HOHOHO, POP, ' +
      'NAUGHTY, SANTA, XMAS, SLEIGH, CHEERS, TAP), and <b>3, 2, 1, Snowstorm</b>: the countdown, then the snowstorm three ' +
      'seconds later, as the drop lands. Below them, buttons open each Seasonal app on your watch.' +
      '<p class="small" style="margin-top:8px">The phone talks to your own watch, and your watch passes the cue on by radio. ' +
      'It reaches tens of metres, less through a packed crowd, so watches far from yours may miss it. Spell it out uses the ' +
      'same fixed order on every watch: shuffle people until the word reads right, then keep that order.</p>';
    const cap9 = find('.cap', "Sleigh's leaving");
    cap9.innerHTML = "<b>Sleigh's leaving</b>: red and green, time to move on";
    find('h2', 'Christmas rave: fourteen').textContent = 'Seasonal light shows';
    page('Seasonal light shows').querySelector('p').textContent =
      'Christmas, but make it a rave: fourteen of them, after Snowman Globe in Seasonal, Seasonal Lights. Each one hits ' +
      'on the kick; in a quiet room they tick along on their own.';

    // The menu.
    find('tr', 'The Rampage\'s tools').innerHTML = '<td style="width:24%"><b>Seasonal</b></td><td>A folder at the bottom: ' +
      '<b>New Year</b>, <b>Seasonal Lights</b> (holiday pieces and the Christmas light shows) and <b>North Pole</b> (North ' +
      'Pole, Mistletoe, Naughty-o-meter, Naughty Dares, Lump of Coal)</td>';
    drop('tr', 'For Celeste');
    drop('tr', 'Rampage DJ and Santa Strip');  // update 54: the DJ booth is the B14 crew's
    drop('tr', 'his name in neon');  // update 62: the at-a-glance DJ Booth row
    drop('tr', 'phone can no longer switch or steer');
    drop('tr', 'Boise Arrivals (live flight tracker)');

    // The light shows page.
    find('.grid4 div', 'Gate B14').remove();
    find('li', 'Holiday Lights:').innerHTML = '<b>Seasonal Lights:</b> since update 62 in the <b>Seasonal</b> folder at ' +
      'the bottom of the home menu, not here: Holly, Candle, Ornament and Fireplace, quiet and ' +
      'realistic with no beat (they sway when you move); the Nutcracker Badge (his jaw cracks on the kick); then Snowman Globe and the fifteen Christmas light shows, on the kick.';
    find('li', 'Just for Fun:').innerHTML = '<b>Just for Fun:</b> The Burn (the fire builds on every beat until it blows), ' +
      'Banana (peels itself on the beat), Hot Dog, Eye, Hello My Name Is (your name on a name tag; tap to type it) and ' +
      'Turntable (a DJ\'s deck: a spinning record or a CD jog wheel).';
    find('tr', 'Mega Banana (secret code only)').innerHTML = '<td>&nbsp;&nbsp;<b>Just for Fun</b></td><td>The Burn (the Man ' +
      'burns on the beat) · Banana · Hot Dog · Eye · Hello My Name Is (tap to type your name) · Turntable · and, hidden, ' +
      'Mega Banana (secret code only)</td>';

    // Party games, Easter eggs, features.
    drop('.feat', 'Boise Arrivals');
    find('tr', '14:14').innerHTML = '<td style="width:30%"><b>14:14</b></td><td>The clock pops a cork: TAP, pop o\'clock.</td>';
    find('tr', 'Rampage cues').innerHTML = '<td>Seasonal cues</td><td>Friends\' seasonal cues (Ho Ho Ho, Snowstorm and the rest) ' +
      'stop playing on your watch (Crew)</td>';

    // Phone remote: no flights in TAP.
    const flights = find('.pfeat', 'Follow a flight into Boise');
    flights.remove();
    find('h2', 'flights and ear guard').textContent = 'The phone remote: ear guard';
    find('.box', 'flight following need').innerHTML = 'Everything you save on the phone page is kept on the watch, so it ' +
      'doesn\'t need the phone at the show. Only Find my watch and alerts need the page open.';

    // At a glance.
    find('tr', 'Naughty Dares · Lump of Coal').innerHTML = '<td>&nbsp;&nbsp;<b>North Pole</b></td><td>North Pole · Mistletoe · ' +
      'Naughty-o-meter · Naughty Dares · Lump of Coal</td>';
    find('tr', 'six Santa Rampage scenes').innerHTML = '<td>&nbsp;&nbsp;<b>Seasonal Lights</b></td><td>Holly · ' +
      'Candle · Ornament · Fireplace: quiet, realistic, no beat, sway when you move; <b>Nutcracker Badge</b> (his jaw ' +
      'cracks on the kick); then Snowman Globe and fifteen ' +
      'Christmas light shows</td>';
    drop('tr', 'an arrivals board that follows');
    drop('tr', 'Laser Piggy');
    find('tr', 'only Boise Arrivals uses it').innerHTML = '<td>Connections</td><td>Bluetooth (shows the name your phone ' +
      'lists) · Wi-Fi (nothing in TAP needs it; leave it off)</td>';
    drop('tr', 'Boise flight');

    // Getting it on your watch.
    find('li', 'Visualizers only, choose').innerHTML = 'Click <b>Install TAP</b>, choose the watch from the list and ' +
      'click Install. When it asks whether to erase the watch, leave <b>Erase device</b> unticked and click <b>Next</b>: ' +
      'that keeps its settings, name and crew.';
    find('ol li', 'Open jwinco.github.io/Noodling/install/').innerHTML =
      'Open <span class="link">jwinco.github.io/Noodling/tap/</span> in Chrome or Edge.';
    const sim = find('h3', 'Try it first');
    sim.nextElementSibling.remove();
    sim.remove();
    find('p', 'and Boise Arrivals using Wi-Fi').innerHTML = 'The battery is small (450 mAh). The biggest drains are high ' +
      'brightness and crew sync or crew messages (they keep the radio on). The battery saver dims the screen below 20%, ' +
      'and a warning shows at 10%.';
    find('tr', 'Phone remote').innerHTML = '<td>Phone remote</td><td><span class="link">jwinco.github.io/Noodling/phone/?tap</span></td>';
    find('tr', 'Installer').innerHTML = '<td>Installer</td><td><span class="link">jwinco.github.io/Noodling/tap/</span></td>';
    find('.box', 'Credits:').innerHTML = '<b>Credits:</b> TAP is built on <b>Justin Belcher\'s</b> Stopwatch firmware, which ' +
      'did the hard parts: the app, the simulator, the original nine patterns, Tumble\'s physics and Marble Maze. The rest ' +
      'comes from the Party Puck project. Open source under the MIT licence.';
    // The worn rendering shows Gate B14 on the screen: the side view instead, and no appendix page for it.
    page('Appendix: worn').remove();
    const worn = document.querySelector('img[src="../hardware/renders/party-puck-worn.jpg"]');
    worn.setAttribute('src', '../hardware/renders/party-puck-side.png');
    worn.style.objectFit = 'contain';
    worn.style.background = '#f3f0f7';
    worn.nextElementSibling.textContent = 'From the side';

    // TAP's own pictures: its home menu, 14:14 sign and fall alert, and the TAP phone remote.
    for (const name of ['home', 'egg1414', 'fell']) {
      const img = document.querySelector('img[src="img/' + name + '.png"]');
      if (!img) throw new Error('TAP guide: no picture img/' + name + '.png');
      img.setAttribute('src', 'img/tap/' + name + '.png');
    }
    all('img[src^="phone/"]').forEach((img) => img.setAttribute('src', img.getAttribute('src').replace('phone/', 'phone-tap/')));

    // Words, everywhere else: the watch is just "the watch", the name is TAP.
    const swaps = [
      [/Boise B14 Party Puck/g, 'TAP'], [/Party Puck/g, 'TAP'], [/^Puck$/, 'TAP'], [/Puck (?=[0-9A-F]{4})/g, 'TAP '],
      // Update 68: the guide says Puck throughout; at a sentence's start TAP's word is Watch.
      [/([.!?]\s+)Pucks\b/g, '$1Watches'], [/([.!?]\s+)Puck\b/g, '$1Watch'], [/^(\s+)Pucks\b/, '$1Watches'],
      [/Pucks/g, 'watches'], [/Puck/g, 'watch'],
      [/\bB14\b/g, 'TAP'], [/Rampage cues/g, 'Seasonal cues'], [/Holiday Lights/g, 'Seasonal Lights'],
    ];
    const walk = document.createTreeWalker(document.body, NodeFilter.SHOW_TEXT);
    for (let n = walk.nextNode(); n; n = walk.nextNode()) {
      let t = n.nodeValue;
      for (const [re, to] of swaps) t = t.replace(re, to);
      n.nodeValue = t;
    }
    document.title = 'TAP';

    // Number the pages again.
    all('.page').forEach((pg, i) => {
      const f = pg.querySelector('.foot span:last-child');
      if (f) f.textContent = String(i + 1);
    });

    // Anything left that TAP shouldn't have.
    const bad = /Boise|B14|Rampage|Celeste|Piggy|Puck/;
    return all('.page').flatMap((pg, i) => (bad.test(pg.innerText) ? [(i + 1) + ': ' +
      pg.innerText.split('\n').filter((l) => bad.test(l)).join(' | ')] : []));
  });
  if (left.length) console.log('Still in the TAP guide:\n' + left.join('\n'));
  await p.pdf({ path: process.argv[3], format: 'Letter', printBackground: true, margin: { top: 0, bottom: 0, left: 0, right: 0 } });
  if (process.argv[4]) await p.screenshot({ path: process.argv[4], fullPage: true });
  await b.close();
})();
