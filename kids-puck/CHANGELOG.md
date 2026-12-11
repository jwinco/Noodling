# Kids Puck changes

Every update to the Kids Puck, newest first. It began as a copy of the
Boise B14 Party Puck at its update 31 (`../m5-stopwatch/CHANGELOG.md` has
what came before), built on Justin Belcher's Stopwatch firmware.

## Update 3 - 11 December 2026: you can see what it eats and drinks

**New**
- Pictures for every kind of care, so a child can follow it without reading:
  - **Food**: the food flies up from the apple button to Dusty's mouth and
    is eaten in three bites, with a crunch and crumbs flying at each bite,
    until it's gone. Fifteen foods, each drawn: strawberry, cookie,
    blueberry, pancakes, carrot (crunched from the point), moonbeam,
    snowflake, gingerbread man, honey pot, candy cane, noodle, grapes,
    cheese, star and sugar plum.
  - **Water**: a glass slides up from the water button, tips towards its
    mouth and drains, the water staying level as the glass tilts and a
    trickle of drops running in, with a gulp, then a second gulp, then the
    empty glass stands up again and fades.
  - **Full**: when it won't eat or drink any more it holds the food or the
    full glass up beside it and shakes it, "no thank you".
  - **Play**: a striped beach ball bounces on its head in time with the
    song, and music notes float up round it.
  - **Bedtime**: a patchwork quilt pulls up to its chin, and a moon and
    twinkling stars come out round the top of the screen.
  - **Waking up**: a smiling sun rises for a few seconds.
  - **Petting**: hearts float up.
  - Dusty watches the food and the glass arrive.
- A **Grown-ups** page in Settings, behind a quick sum (like "7 x 8?",
  four answers to pick from, so small children don't wander in): set
  Dusty's **stage** (egg, baby, moth, big moth), make it **a day older**,
  **fill up** all its needs, or start a **new egg** (tap twice). For
  putting Dusty back after the watch has been wiped, or getting a new egg
  ready for Christmas morning.
- Pictures: `previews/dusty/growing-up.png` (baby, moth, big moth),
  `previews/dusty/foods.png` (every food and the glass),
  `previews/menus/grown-ups-check.png` and `grown-ups-page.png`.

**Changed**
- The munches and gulps now come with the bites and sips instead of all at
  once.
- Dusty's mouth chews while it eats and opens to sip while it drinks.
- The welcome says "Kids Puck 3".
- The update 2 video and GIF are kept in `previews/dusty/update-2/`.

**Fixed**
- Pressing another button while Dusty sang cut the song off but the
  dancing carried on (it would have kept the ball bouncing into bedtime).
  Now any other care stops the song and its dance.

## Update 2 - 11 December 2026: bigger Dusty, easy buttons, a loading page

**New**
- A loading page for the Kids Puck: one button installs it on a watch from
  Chrome or Edge over USB. GitHub builds the firmware and publishes the
  page at jwinco.github.io/Noodling/kids/ (next to the Party Puck's
  installer), and the page shows which update it holds.
- GitHub's checks now test and build the Kids Puck too.
- A picture of the fully grown moth: `previews/dusty/dusty-grown-up.gif`.

**Changed**
- Dusty is bigger: about a quarter bigger as a moth, and the baby a bit
  more again, sitting higher on the screen to make room for the buttons.
- The four care buttons are always showing now, bigger, in an arc round
  the bottom, and each has its own colour that goes with its picture: red
  apple (food), blue water drop (drink), green music note (play: it sings),
  purple night with a yellow moon (bedtime; a sun to wake it).
- Each button has a ring round it in its colour showing how full that need
  is. They replace the thin meters round the top edge and their words. A
  button that's needed bounces and its ring flashes.
- Easier tapping: a tap counts for a button up to about half as far again
  outside the button as it looks; a tap anywhere else pets Dusty; a tap
  anywhere at all cracks the egg; stroking counts from further out.
- A button grows a little when pressed, so a child can see it worked.
- What Dusty says is a little higher up, clear of its antennae. The small
  "Dusty - Baby" title is gone.
- The update 1 video and GIF are kept in `previews/dusty/update-1/`.

**Fixed**
- Nothing broken was found in update 1.

## Update 1 - 11 December 2026: the Kids Puck begins, with Dusty

**New**
- The Kids Puck: its own folder, `kids-puck/`, with its own copy of the
  firmware, simulator, tools and previews, for Bjorn (4) and Artemis (7).
- Sound. The watch's speaker plays real sounds now, made from scratch on the
  watch (nothing recorded, nothing copied): chirp, hello, purr, giggle,
  munch, gulp, yawn, snore, boing, egg crack, hatch, whimper, dizzy, pop,
  sparkle, ta-da, uh-oh and tick, and four songs that belong to everyone:
  Jingle Bells, Twinkle Twinkle Little Star, Brahms' Lullaby and Happy
  Birthday.
- Creature babble: the pet says what it's thinking out loud in its own
  chirpy made-up language, rising at a question.
- Dusty, kids' edition (the moth from the Party Puck, made kind):
  - hatches from an egg (five taps) and says hello to the watch's owner
    by name;
  - purrs when stroked, giggles when tickled, munches, gulps, sings
    Jingle Bells or Twinkle Twinkle and dances to it when you play, hums
    the lullaby at bedtime and snores while it sleeps, gets dizzy when
    shaken, and chirps now and then;
  - picture buttons that need no reading: an apple (food), a water drop,
    a music note (play) and a moon (bedtime), or a sun to wake it; a
    button bounces when it's needed;
  - kind words and kid foods (strawberries, cookies, moonbeams,
    snowflakes, gingerbread men...).
- Settings, Features: **Sounds** (on or off) and **Loudness** (quiet,
  medium, loud).
- A welcome screen of its own: "Hello, friend!" and a pink Kids Puck sign.
- Kid fortunes on the clock ("You are awesome", "Dusty loves you"...).
- The home menu: Dusty, Games, Christmas, Dance Party, Pretty Lights,
  Silly, Bedtime, Grown-ups.
- Previews: Dusty's first day as a video with sound and as a GIF, every
  sound as an MP3, and GIFs of the welcome and the home menu.
- A Windows simulator of its own, with sound:
  `windows-simulator/Kids-Puck-Simulator-Windows.zip`.
- `tools/record-video.sh` records a video with sound from the simulator.

**Changed** (from the Party Puck)
- Only shows and apps that suit children are on the watch. Left out:
  Molly's adult and spiritual shows, Living Art, the Bardo and Faultline
  shows, The Burn, Gate B14, Eye, the Santa Rampage apps and grown-up shows
  (Dick in a Box, Krampus, Ho Ho Ho's, Leg Lamp, Grinch Heart), Mistletoe,
  dares, set times, flights, ear guard, messages, find, lighter and the
  rest of the party tools.
- Renamed for kids: Acid Rings is Rainbow Rings; Snow Globe Rave, Yule Log
  Inferno and Candy Cane Hypno are Snow Globe, Yule Log and Candy Cane;
  Unwrap Me is Unwrap, and its box says "OPEN IT!".
- Dusty's eyes match, nothing wanders or blinks sideways, it has a big
  smile with a pink tongue instead of the too-many-teeth grin, no third
  eye, it never bites, and when neglected it is lonely rather than feral.
- Rampage cues, Mistletoe and Spicy dares are always off, and their
  switches are gone. Follow the leader, the water reminder and
  the lost lock start off.
  Cues from a grown-up's Party Puck nearby are never shown.
- The Bluetooth name is "Kids Puck <name>".
- The crew radio's pattern numbers are the Party Puck's, so a Kids Puck
  and a Party Puck still understand each other; numbers for shows not on
  the Kids Puck show Orbits.

**Fixed**
- Nothing yet: this is the first update.
