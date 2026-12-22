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
  <h2>What's new in update 59</h2>
  <p class="small">This is the guide for the <b>TAP</b> build. Every update is listed in <b>CHANGELOG.md</b> on GitHub
  (github.com/jwinco/Noodling, m5-stopwatch folder).</p>
  <h3>Update 59: the phone page hears the whole answer</h3>
  <p class="small" style="margin:0 0 4px">Long answers from the watch to the phone page could arrive with pieces missing,
  or not at all. Each piece is now sent as soon as it is made. Nothing to change on your side.</p>
  <h3>Update 58: Fast charge</h3>
  <p class="small" style="margin:0 0 4px"><b>Fast charge</b>, in Settings, Features (off unless you turn it on): while the
  watch is plugged in and under 80%, it charges at 425 mA, more than twice the normal 185 mA, so a top-up before you go
  out takes about half as long. Above 80% it slows back down, and the screen dims while it fast charges, both to keep the
  battery cool. Charging every night? Leave it off: the normal rate is gentlest on the battery.</p>
  <h3>Update 57: the Turntable</h3>
  <div style="display:flex;gap:10px;margin:2px 0 4px;align-items:center">
    <div style="flex:0 0 1.25in;text-align:center"><img class="watch" src="img/tap/turntable.png" style="width:100%"><div class="cap">Turntable</div></div>
    <p class="small" style="margin:0"><b>Turntable</b>, in Light Shows, Just for Fun: a DJ's deck from above, the record turning
    at a steady 33 1/3, its label reading DJ, strobe dots round the platter and the tone arm working inward. The grooves
    already played glow with the music and every kick sends a ring of light out from the needle. Every 32 beats it changes:
    black vinyl, see-through coloured vinyl lit by the bass, mids and highs, and a CD deck's jog wheel showing the tempo.</p>
  </div>
  <h3>Update 56: your name on the clock, easier taps, ear guard at 98</h3>
  <div style="display:flex;gap:10px;margin:2px 0 4px;align-items:center">
    <div style="flex:0 0 1.1in;text-align:center"><img class="watch" src="img/tap/clockname.png" style="width:100%"><div class="cap">Your name</div></div>
    <div style="flex:0 0 1.1in;text-align:center"><img class="watch" src="img/touchcheck.png" style="width:100%"><div class="cap">Touch check</div></div>
    <p class="small" style="margin:0"><b>Your watch's name on the clock</b>, under the battery, so you can tell whose is whose
    ("TAP Justin"). It is the name the phone page lists; until you set one it shows a code like "TAP 3F7A". Turn it off in
    Settings, Features, <b>Name on clock</b>. <b>Easier taps</b>, near the bottom edge most of all: a wobble or a slow press
    still counts, and Gizmoth's care buttons can be hit from further away. <b>Settings, Touch check</b>: tap five dots and
    the watch fixes where its taps land, then try it on four bubbles (<b>undo</b> puts it back). <b>Ear Guard</b> now starts
    at 98, which matched a phone's sound meter, and <b>Ear warnings</b> can be turned on in Settings, Features.</p>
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
      'them for two minutes. Can be switched off: Settings, Features, <b>Mistletoe</b>.';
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
      'Christmas, but make it a rave: fourteen of them, after Snowman Globe in Light Shows, Seasonal Lights. Each one hits ' +
      'on the kick; in a quiet room they tick along on their own.';

    // The menu.
    find('tr', 'The Rampage\'s tools').innerHTML = '<td style="width:24%"><b>Seasonal</b></td><td>North Pole, Mistletoe, ' +
      'Naughty-o-meter, Naughty Dares, Lump of Coal (the holiday light shows are in Light Shows, Seasonal Lights)</td>';
    drop('tr', 'For Celeste');
    drop('tr', 'Rampage DJ and Santa Strip');  // update 54: the DJ booth is the B14 crew's
    drop('tr', 'Rampage DJ: six');
    drop('tr', 'the DJ\'s phone can switch');
    drop('tr', 'Boise Arrivals (live flight tracker)');

    // The light shows page.
    find('.grid4 div', 'Gate B14').remove();
    find('li', 'Holiday Lights:').innerHTML = '<b>Seasonal Lights:</b> Holly, Candle, Ornament and Fireplace, quiet and ' +
      'realistic with no beat (they sway when you move); then Snowman Globe and the fifteen Christmas light shows, on the kick.';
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
      'stop playing on your watch</td>';

    // Phone remote: no flights in TAP.
    const flights = find('.pfeat', 'Follow a flight into Boise');
    flights.remove();
    find('h2', 'flights and ear guard').textContent = 'The phone remote: ear guard';
    find('.box', 'flight following need').innerHTML = 'Everything you save on the phone page is kept on the watch, so it ' +
      'doesn\'t need the phone at the show. Only Find my watch and alerts need the page open.';

    // At a glance.
    find('tr', 'Naughty Dares · Lump of Coal (pages').innerHTML = '<td><b>Seasonal</b></td><td>North Pole · Mistletoe · ' +
      'Naughty-o-meter · Naughty Dares · Lump of Coal</td>';
    find('tr', 'fourteen Christmas rave shows (pages').innerHTML = '<td>&nbsp;&nbsp;<b>Seasonal Lights</b></td><td>Holly · ' +
      'Candle · Ornament · Fireplace: quiet, realistic, no beat, sway when you move; then Snowman Globe and fifteen ' +
      'Christmas light shows</td>';
    drop('tr', 'an arrivals board that follows');
    drop('tr', 'Laser Piggy');
    find('tr', 'only Boise Arrivals uses it').innerHTML = '<td>Wi-Fi</td><td>Allows Wi-Fi (nothing in TAP needs it; leave it off)</td>';
    drop('tr', 'Boise flight');

    // Getting it on your watch.
    find('li', 'Visualizers only, choose').innerHTML = 'Click <b>Install TAP</b>, choose the watch from the list and ' +
      'click Install.';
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
