# Kids Puck

A Christmas present the owner is making for their children, **Bjorn (4)**
and **Artemis (7)**: the Boise B14 Party Puck made for kids, one M5Stack
StopWatch each (December 2026; the first watch arrived by 14 December and
the owner is trying the build on it). `README.md` is the
owner's guide; `CHANGELOG.md` lists every update.

The root `CLAUDE.md` rules all apply (plain English, no em dashes, GIFs for
visual work, push only when asked, credit Justin Belcher, report storage
after every firmware change). On top of them:

## How it is laid out (owner's plan, 11 December 2026)

- `kids-puck/` is the **master folder**: what both watches share. It was
  started as a copy of `m5-stopwatch/firmware/` at Party Puck update 31.
- Dusty the moth is the **initial model** for the pet. Once the owner is
  happy with it, each child gets a creature of their own, in a separate
  folder (`kids-puck/bjorn/`, `kids-puck/artemis/`) with its own **loading
  page** (a web installer like `kids-puck/web/install/`, published at
  `kids/` by the workflow since update 2). The kids' folders are not built yet:
  ask what each child loves before designing their creature. No characters
  from shows or films (originals only; the repo is public).
- The copy is independent: never change `m5-stopwatch/` for the Kids Puck,
  and never merge either way automatically. Something good here (the sound)
  can be offered to the owner for the Party Puck.

## Two separate projects (the owner, 22 December 2026)

"Those are 2 separate projects I don't want mixed. Sometimes peeked at for
ideas but no co-work." This chat is the Kids Puck's: it works only in
`kids-puck/` (plus the Kids Puck steps of the shared website workflow).
The Party Puck has its own session (`m5-stopwatch/FROM-THE-KIDS-PUCK.md`
is its prompt) and never changes `kids-puck/`. **The one exception**
(the owner, 23 December 2026: "I want you to be able to update the from
the kids file"): this chat keeps `m5-stopwatch/FROM-THE-KIDS-PUCK.md` up
to date with every Kids Puck update (the one-line list of updates, the
28-onward table, Running diagnostics, the owner's requests for it). It
changes nothing else in `m5-stopwatch/`. Reading the Party Puck for
ideas is fine; copying from it needs the owner's yes; never change it.

## Rules for the kids' build

- **Nothing grown-up.** No Santa Rampage apps or adult shows, Mistletoe,
  dares, drinking or party references, Molly's yoni and spiritual shows,
  Living Art, Bardo, Gate B14, Eye. Rampage cues, Mistletoe and Spicy dares
  are forced off in `Party::setFeatureField`; `App::drawSwarmCue` drops
  Rampage cues. Their sources are deleted from this copy where nothing
  needed them (the Rampage show files remain for the kid-safe shows in
  them; Box, Krampus, Grinch Heart, Ho Ho Ho's and Leg Lamp deleted in update 12).
- **Pattern numbers match the Party Puck** (`allPatterns()` in
  `registry.cpp`), so the crew radio means the same on both; numbers not on
  this watch point at Orbits and are in no menu. Keep that when adding:
  new kid patterns go after 92 (next free: 117).
- **Bjorn can't read.** Anything he uses needs pictures, colours and sound,
  not words (Dusty's care buttons are an apple, a drop, a note, a moon).
- Kind, never scary: matching eyes, smiles, no biting, no creepiness.
  Dusty's Party Puck "off" touches are switched off with `if (false &&`
  so the code still lines up with the original.
- Every new pattern still reacts to the beat, as on the Party Puck.
- **Update 12 clean-up** (the owner: "make sure only appropriate things
  are on here"): Bounce Sesh (44), Triple Moon (17) and Healing Aura (19)
  are off (sources deleted, numbers point at Orbits); the unlisted Box,
  Krampus, Grinch Heart, Ho Ho Ho's and Leg Lamp code is deleted
  (`RampageShows3.cpp` gone). The kids' crew code is "KIDS"
  (`fx::kDefaultCrewCode`; `Party::begin` moves a saved "B14" over), so
  grown-ups' Party Pucks can't reach them. No "kiss", "naughty", drinks or
  dares in any text a child can see.
- Strong magnets are a swallowing danger for small children: suggest a
  wrist strap or lanyard, not the magnet base.

## Sound (new here)

- `fx/sound.h`: every sound made from scratch at 16 kHz (`renderSound`,
  `renderBabble`), tested in `test/test_sound`. Public-domain tunes only.
- `src/app/Sound.h`: `sound::play(fx::Sound::Giggle, pitch)` and
  `sound::say(text, pitch)`, one PSRAM buffer, one sound at a time.
- Platform: `soundPlay`, `soundBusy`, `soundStop`, `soundVolume`. On the
  watch it is M5Unified's `M5.Speaker` (M5Unified 0.2.29 knows this
  watch's speaker); mic and speaker share I2S port 0, so playing pauses the
  mic and `pollInput` restarts it when the sound ends. **Untested on a real
  watch.** Rendering a long song takes one long frame (unmeasured).
- Simulator: SDL output; `STOPWATCH_SOUND_OUT=<file.wav>` writes what played
  at its time, `STOPWATCH_SHOT_TIMES=<file>` each saved frame's time.
  `tools/record-video.sh <n> [seconds] [out]` makes an MP4 with sound and a
  GIF. The owner can't hear a GIF: give them the MP4 or MP3s for sound.
- Settings, Features: Sounds (key "sounds") and Loudness ("loud", 0 to 2).

## Dusty's layout (update 2, the owner: bigger, easy buttons, colour coded)

Body radius `0.37 R` (baby `0.88` of that), centred `0.1 R` above the
middle. Four buttons always showing, in an arc at `0.70 R` from the middle
(`kButtonAngle`), drawn `0.15 R` across, tappable to `0.26 R` (`0.32 R` off the pet since update 6); colours red
food, blue water, green play, purple sleep (`kButtonHue`), each with a ring
showing its need. Any other tap pets it; any tap cracks the egg.

## What it's given (update 3, the owner: "feed a carrot, have a carrot appear and crunch down")

`src/patterns/DustyProps.*` paints the props per pixel with signed
distances and keeps no state; `DustyPattern::runProp` and `drawProps` time
them (`prop_`, `propT_`): food bitten at 0.7, 1.3 and 1.9 s (a Munch each),
the glass drained with gulps at 1.0 and 1.7 s (its water level is found by
sampling, so the surface stays flat on the screen), "full" shakes the item,
the ball bounces while `singing_`, the quilt and night sky follow
`blanket_`, the sun `sunT_` after waking, hearts on Purr and Giggle. Food
numbers are the order of `kFoods` in `fx/critter.cpp`; add a drawing in
`paintFood` for any new food. Any care but Play and Purr ends `singing_`.

## Grown-ups page (update 3; Dusty's part moved to the phone in update 5)

Settings sat behind a random sum (update 3); since update 7 it is the code
**1983** (since update 36 only for its Grown-ups page) on a number pad (`os/CodePad`, `kCode`; `kGate` in `App.cpp`). Dusty's controls are on the phone page since update
5: `parent <PIN> dusty [age <days>|fill|egg]` in `Parental::obey` calls
`DustyPattern::setAgeDays`, `fillUp`, `newEgg` and answers with
`phoneStatus` ("dusty stage=...|days=...|..."). They load the pet if Dusty
hasn't shown yet, save at once, and set `phoneChanged` so a showing Dusty
drops its act. Installing from the loading page keeps settings (NVS is not
erased).

## Update 4: grown-ups' controls, picture menu, learning games

- **Parental controls**: `fx/parental.h` (tested: rules, today's count,
  quiet hours across midnight, save lines "parRules" and "parDay") and
  `src/app/Parental` (Party owns one; phone commands `parent <PIN> ...`,
  listed at the top of `Parental.h`; every reply is a `parental ...` line
  plus `kidapps <group>|n:name|...`). App: `selectPattern` refuses what
  isn't allowed (rest screen while resting, "uh oh" otherwise),
  `runParty` switches to Rest (93) or back to the Clock, `stepApp` skips.
  The Clock (36) and Rest (93) are always allowed. The parents' page is
  `web/phone/index.html`, published at `kids/phone/` by the workflow.
  Simulator: `STOPWATCH_PHONE="parent 1 lock"` (any PIN until one is set),
  `"parent 1 daily 1"` rests after a minute of play.
- **Picture menu**: `os/PictureHome` replaces the home list (bubbles with
  drawn icons; `homeIcon()` in `App.cpp` maps group names to pictures; add
  one for a new group). Groups open straight into their first allowed app
  (`App::openCategory`); A goes home from any app; Settings is behind the
  sum gate (`gateTo_`). Its bubbles in the simulator: centre (233, 233),
  ring radius 163 px from the top, clockwise, 11 bubbles.
- **Learn** (94 Picture Words, 95 Numbers, 96 Copy Me) in
  `src/patterns/learn/LearnGames`, questions in `fx/learn.h` (tested),
  pictures in `dustyprops::picture`. Not beat-reactive on purpose (told
  the owner), nor is Rest (93). Crew radio sends all four as the Clock.
- **Clock face**: `ClockPattern.cpp`, numbers 1-12 at 0.72 R, minutes at
  0.885 R, words at -0.2 R (clear of the 10 and the 2), digits at
  +0.33 R, status or hint at +0.52 R.
- **Baby care**: `Critter::clean`, `critterBottle`, `critterChange`,
  `critterBaby`, `CritterMood::Messy` (tested); the save line has `clean`
  on the end (old lines load with 1). Props `Prop::Bottle` (`glass(...,
  bottle)`) and `Prop::Diaper` (`dustyprops::diaper`). `glass()` tips
  with `a = -tilt` since update 4: positive tilt brings the rim left, to
  the mouth (update 3 had it pouring away).

## Update 5: two weeks to grow up, tricks, games, surprises, book

- Growth: baby (Grub) under 3 days, Moth to 14 days, then Elder
  (`kGrubUntil`, `kMothUntil` in `fx/critter.cpp`).
- `fx/dustylife.h` (tested): tricks by age (`kTrickDays`, days 1 to 14 of
  age), games (`kGameDays` 0, 2, 6), milestones (a bit each in
  `DustyLife::reached` and `celebrated`, the day of its life and the date
  in `ageDay`/`date`; `reachOn` backdates pages reached late), parties
  (`lifeNextParty`, oldest first; `lifeQuiet` marks all celebrated after
  the phone sets the age), a surprise a day (`surpriseReady`,
  `surpriseOpen`, 14 plus Christmas), save line "dustyLife".
- `DustyPattern`: `Act` (Trick, Game, Party, Surprise, Book), `startAct`,
  `runLife` (starts parties when idle), `lifeTouch` (book, star, present,
  game taps; runs before the care buttons), `runAct` (moves and sizes the
  body), `drawActBehind/Front`, `drawLifeButtons`, `drawBook`, `drawDusty`.
  Star (top right, 0.6 R, -0.55 R), book (top left), present (0.5 R,
  0.1 R). Play alternates song and game (`songNext_`), games in turn
  (`nextGame_`). Hide-and-seek bushes at x -0.52, 0, +0.52 R, y +0.02 R.
- In the simulator: star (373, 105), book (93, 105), present (350, 256),
  book's close X (233, 401), bushes (112, 238), (233, 238), (354, 238).
  `STOPWATCH_PHONE="parent 1 dusty age 9;parent 1 dusty fill"` sets it up.
  Press times are in the simulator's own seconds, like the frame times in
  `STOPWATCH_SHOT_TIMES`.

## Update 6: touch on the real watch, Banana off

- The owner, first try on a real watch: taps near the bottom (Dusty's
  buttons, the word answers) were hard to land. Cause not measured. What
  changed, all in one place where it could be: `App` runs every touch
  through `fx::TouchSmoother` (`fx/touchfix.h`, tested: bridges drop-outs
  up to 0.07 s, keeps the landing point until the finger moves 18 px) and
  then `touchfix::current()` (`src/app/TouchFix`, saved as "touchCal").
  `os::Touches` takes moves up to 48 px (was 24) and counts a long press
  as a tap unless `longPressIsTap` is false (Timers, Bounce Sesh);
  PictureHome's drag limit 40 px (was 14), MenuScreen's 20 (was 10); the
  quiz takes anything below its answer row; Dusty's buttons reach 0.32 R
  off the pet.
- **Touch check** (97, `TouchCheckPattern`, in no menu): Settings, Touch
  check. Five dots (middle, top, right, bottom, left at 0.7 R), each press
  averaged; `touchCalFit` (least squares per axis, refuses stretches past a
  third or shifts past 0.6 R) is chained onto the current fix
  (`touchCalThen`). Then a try-out with Dusty's four button spots, "again"
  and "undo". Phone: `parent <PIN> touchreset` ("Undo the touch fix").
  Crew radio sends it as the Clock. Ask the owner what "... was N px off"
  it says: that is the first measurement of the real touch.
- Banana (27) and Mega Banana (47) are gone (sources deleted, numbers point
  at Orbits, the secret code is `if (false &&`).

## Update 7: code 1983, Sleepy Sheep, flashlight bubble, no hot dog

- Settings code 1983 (`os/CodePad`: phone-style pad, keys 1-9, rub out,
  0; four dots; wrong shakes and clears). In the simulator, after the gear
  (128, 93): 1 (149, 163), 9 (317, 289), 8 (233, 289), 3 (317, 163).
- Hot Dog (28) gone (sources deleted, number points at Orbits);
  `drawHotDogRain` returns at once. Its group, at the same place in
  `allCategories()` so the saved "hideCats" bits line up, is now
  **Flashlight** ({51}, `PictureHome::Torch`).
- **Sleepy Sheep** (98, `SleepySheepPattern`, `kSleepySheepApp`), first in
  Bedtime (98, 37): sheep hop a fence and are counted, lullaby on open, a
  tap is a shooting star, dims to 45% and slows over 180 s. Not
  beat-reactive on purpose (told the owner). Crew radio sends it as 36.

## Update 8: pet visits, radio fixes

- The Party Puck's radio fixes (its updates 37, 38, 40) are in
  `platform_device_party.cpp` (`keepListening`, `keepCrewChannel`, the
  receive buffer `fx::kCrewPacketMax` = 128). Before them the kids'
  watches could never hear each other.
- `fx/petlink.h` (tested, `test_petlink`): `PetBeacon` (magic 'K','P',
  its own packet next to the crew message, which is unchanged), and
  `PetLink`: friend close by smoothed RSSI (-72 in, -80 out) and on its
  pet screen; `visit()`, `callHome()`, `bump()` (two within 1.2 s match;
  the pet with fewer visits goes, lower id on a tie, and never both),
  `sendSticker`, `careForGuest`; states `Mine` (Home, Leaving, Away,
  Returning) and `Guest` (None, Arriving, Here, Leaving), 1.6 s flights,
  6 s for the host to take it in, 180 s visits, 8 s unheard ends one,
  a heart per visit of 20 s ("petHearts"). `me` is this watch's pet
  (stage, hue, asleep, canVisit), set by DustyPattern.
- `Party` owns it (`PartyInfo::pets`), runs it every frame, sends beacons
  every 0.3 s while active (and at once on changes), keeps the crew radio
  on while active, and turns a shake over 1.3 g on the pet screen into
  `bump()`.
- `DustyPattern` (bottom of the .cpp, "visits"): `runVisits`,
  `visitTouch`, `placeForVisit`, `drawNest`, `drawVisitFront`,
  `drawOtherPet` (swaps in a stand-in critter and `heartHue_`; hue 0 =
  Dusty's amber, a guest with the same hue is drawn rose). Friend bubble
  at (-0.78 R, -0.06 R), simulator (51, 219); picker's go button
  (233, 168), stickers at y +0.24 R; nest (233, 280); guest at +0.36 R
  (about (316, 215)).
- Simulator: `STOPWATCH_SIBLING=Artemis` (a second `PetLink` in
  `platform_sim_party.cpp`), `STOPWATCH_SIBLING_EVENTS="visit@3,home@20,
  bump@5,sticker:2@9,care:0@12,away@30"`, `STOPWATCH_SIBLING_HUE`;
  `STOPWATCH_SHAKE=5-5.5` is this watch's bump. Works with
  `STOPWATCH_CREW=off`.
- Untested on two real watches: the bump threshold, the RSSI distances and
  the frame time with two pets drawn.

## Update 9: together

- Pet beacon version 2 (`dancing`, `dancePhase`, `onSheep`, `sheep`,
  `sheepPhase`, `sheepSettle`); `PetLink::me` gains the same, set by
  DustyPattern (dancing) and SleepySheepPattern (sheep); Party clears them
  when those aren't showing. `active()` includes `me.onSheep`.
- `friendFellAsleep()` (both on pet screens): DustyPattern puts its pet to
  bed. `danceLead()` (both dancing, close; the lower id leads, period
  `kDancePeriod` 2.856 s): DustyPattern's sway clock `danceT_` eases onto
  it; `together_` widens the sway, notes by the friend bubble.
  `sheepLead()` (both on Sleepy Sheep, any range; more counted leads, lower
  id on a tie): the follower copies count, phase (jumps if over 0.3 off)
  and settling.
- `critterSleep` caps energy at 0.9: a nap of about 12 minutes at least.
- Simulator sibling events `sleep`, `wake`, `dance`, `still`, `sheep:N`.

## Update 10: buzzes, side socket off

- `fx/buzz.h` (tested, `test_buzz`): `BuzzPlayer` plays `fx::Buzz` Tap,
  Twice, Long, Alarm as on/off steps. `src/app/Buzz` (`buzz::play`,
  `service` once a frame from `App::update`, `setOn`; strength 150 of 255,
  untested on a watch). Platform `vibrate(level)`: the watch calls
  M5Unified's `M5.Power.setVibration` (M5IOE1 PWM); the simulator logs,
  `STOPWATCH_BUZZ_LOG=<file>` writes "<seconds> on|off".
- Hooks: Dusty's needs going under 0.3 (re-armed over 0.4; not asleep,
  away or on first sight) Twice; guest arriving Twice; friend close and
  sticker Tap; Hot Potato BOOM Long (`Party`); timer done Alarm (`Party`).
  Settings, Features, Buzz (key "buzz").
- `platform::begin` sets `cfg.output_power = false`: the Grove 5 V stays
  off (M5Unified turns it on by default).

## Update 11: Brush Teeth, Fish Tank, battery on the clock

- **Brush Teeth** (99, `BrushTeethPattern`, `kBrushApp`), first in Bedtime
  (99, 98, 37). `fx/brush.h` (tested): `BrushTimer`, 4 zones of 30 s (top
  left, top right, bottom right, bottom left), `scrub()` from a ShakeMeter
  over `kBrushMoving` 0.12 g (a guess), `still()`. Runs whether or not the
  watch moves. Dusty is drawn simply in the pattern (`drawMoth`), not
  `DustyPattern::drawDusty`. Stars saved with `platform::saveSetting`
  ("brushStars"). Twinkle loops; Chirp and `buzz` Tap per corner; Tada and
  Twice at the end. Not beat-reactive (told the owner). Start button at
  (233, 315) in the simulator; `STOPWATCH_SHAKE` makes the foam.
- **Fish Tank** (100, `FishTankPattern`, `kFishTankApp`), first in Pretty
  Lights. `fx/fishtank.h` (tested): tank units (radius 1), surface
  `kTankSurface` tipped by a spring toward `gravity.x`, sand `kTankFloor`,
  6 fish, 12 flakes, a tap drops 3; hungry fish aim their mouths and dip
  to the sand. Beat: bubble streams, glow, surface ripple. Crew radio 53.
  Simulator: `STOPWATCH_SWAY` or `STOPWATCH_TURN` tips the water.
- **Battery** on the clock (`ClockPattern.cpp`, cy - 0.46 R, 0.3 R wide):
  green > 50, orange > 20, red blinking, bolt when charging. Simulator
  `STOPWATCH_BATTERY=<pct>[c]`.

## Update 12: clean-up, speed, six shows from the Party Puck

- From the Party Puck (copied from origin/main, unchanged; their tests
  too: `test_snowglobe`, `test_sway`, `test_slosh`, `test_jar`,
  `test_koi`): Snowman Globe 101, Holly 102, Candle 103 (Christmas; Holly
  and Candle calm, no beat), Liquid Light 104, Firefly Jar 105, Koi Pond
  106 (Pretty Lights). Crew radio 7, 62, 60, 1, 53, 5.
- Name on the clock (`ClockPattern.cpp`, the status line's place, colour
  from a hash of the name) when `FrameInfo::name` isn't the default.
- Settings, Turn off (`kRowTurnOff`, `offArmed_`, `platform::powerOff`).
- Speed: `dustyprops::pictureCached` (4 PSRAM slots, 200 px max) for
  every picture drawn often; Dusty's fur and wings in 2 x 2 squares;
  `sound::warm()` makes every sound at pitch 1 on the second core at start
  (`platform::runInBackground`), other pitches kept up to 1.5 MB.
  `STOPWATCH_BENCH=<file>` in the simulator writes per-pattern first, avg
  and worst frame times (`platform::benchFrame`, `micros`); single-shot
  screenshots exit with `_Exit`, so use `STOPWATCH_SHOT_COUNT=1`.
  Computer times after: Dusty 1.7 ms average, Holly 3.1 ms the heaviest.
  Watch times unmeasured.
- Copy Me: each note plays once whatever the frame time (`played_`),
  taps ignored 0.25 s after the tune (`quiet_`), nearest pad wins.

## Update 13: top-button power, fast charge, backgrounds, bedtime, pet name

- **Power**: holding both top buttons 4 s (`kOffHold` in `App.cpp`;
  `drawTurningOff`, a ring from 1 s) sets `offHeld_`; on release
  `platform::powerOff()` turns the screen off and deep-sleeps with an
  EXT1 wake on GPIO2 (A) and GPIO1 (B), both read directly, low when
  pressed (`platform_device.cpp`). `begin()` goes back to sleep unless
  both are held together 1 s within 2.5 s of waking. The power button is
  untouched (the grip case covers it). Help (both buttons) now fires on
  release between 2 and 4 s. Simulator: `STOPWATCH_PRESS="AB<seconds>"`.
  Untested on a watch.
- **Fast charge** from the Party Puck: `fx/fastcharge.h` (tested),
  feature "fFast" off by default, brightness capped at 40 while it charges,
  `platform::setFastCharge` (M5PM1 gpio3). Untested on a watch.
- **Background and Colours** from Molly's build: `os/Looks.h` (6 colours, 7
  pictures from the Party Puck's living art: Moon, Jellyfish, Moon Jelly,
  Ornament, Disco Ball, Crystal Egg, Fireplace), `ArtPattern` copied,
  kids' `ArtShows.cpp` has only `backdropRecipe()`. `themeFor(info)`,
  `theme.painted` skips fills, `tintOr` colours the clock and menu titles.
  Keys "backdrop", "palette". `STOPWATCH_SETTING_<key>=<n>` forces a saved
  setting in the simulator. Kid pictures to come from ChatGPT into
  `kids-puck/art/originals/` (its README holds the prompt); each costs
  about 90 KB of flash.
- **Bedtime**: `ParentalRules::bedFrom/bedTo` (-1 follows the screen lock
  times, which the phone page now calls what quiet hours were), save line
  "p2,..." (p1 still read), `parentalBedtime`, phone `bedtime HH:MM HH:MM
  | off`, `PartyInfo::bedtime`. The clock draws night blue, stars, a
  sleepy moon, Zzz and "Sleepy time"; `DustyPattern::runBedtime` puts the
  pet to sleep (again 25 s after waking) and wakes it with the sun.
- **Pet name**: saved as "petName" (empty means "Dusty"),
  `DustyPattern::petName/setPetName/wantsName/askForName`. 5 s after the
  hatch (when unnamed) App opens `NameEditScreen` with the prompt "Name
  your pet" (`showPetNameEditor`, `namingPet_`). Settings, Pet name;
  phone `parent <PIN> dusty name <text>` and the pet card's Name box; the
  status line ends `|name=...`. `newEgg()` clears it.
- Meditate (38) is back in Bedtime, "Namaste" now "Well done!".
- `CREATURE-QUESTIONS.md`: the kids' questions for their own pets.

## Update 14: no help button

The owner: the kids don't need the help call, and it could be confused
with turning off. `Party::setFeatureField` forces `helpButton` off (like
the Rampage switches), its Features row is gone, App's both-buttons hold
only turns off, and `info.toggleHelp` is ignored unless `helpButton`.

## Update 15: restart rescue, child's name from the phone

- The owner's watch restarted every second after installing update 13
  (from update 5; 6 to 13 never ran on a watch before). Cause unknown;
  ask what the start screen says ("Last restart: ...", "Last start
  stopped at ..."). Taken out or guarded: the EXT1 wake re-sleep check
  (now just starts), the wake hold turning it off again
  (`bothUpSinceStart_`), `sound::warm()` at start (code kept, not called),
  `cfg.output_power = false` (now `M5.Power.setExtOutput(false)` after
  `M5.begin`, as the Party Puck), buzz off in a safe start. Fast charge
  touches the M5PM1 only when switched on.
- Since then: the top buttons can't turn it off in the first 15 s
  (`kNoOffBeforeMs`); the start screen always shows "Last restart: <reason>"
  and, after a turn-off, "Last time: turned off by ..." (saved as "offBy",
  1 both buttons, 2 Settings). The welcome shows its last four lines. The
  owner's photos of update 13 showed no crash line, so the restart was
  "power on", "restart", "woke from sleep" or "USB reset". The Party Puck
  build ran fine on the same watch (owner, 21 December), so the watch is
  fine and the cause is in Kids Puck code.
- Recovery when a watch loops: USB plugged in, hold the power button until
  the green light blinks (download mode, M5Stack's docs), then install.
  The grip case covers that button.
- Child's name: `parent <PIN> name <text>` (`Parental::takeName`, Party
  hands it to App as `asks_.name`); `Party::nameBluetooth` makes "Kids Puck
  <name>" (or "Kids Puck") and calls `platform::phoneRename` whenever the
  name changes; `PartyInfo::kidName`, status `|name=`. Phone card
  "Child's name". The clock shows the name from the start, 18 pt when it
  fits in 1.05 R.

## Update 16: Paws, level water, clearer bedtime apps, "yes!" sounds

- **Paws** (Artemis's pet; her answers and concept pictures in `artemis/`,
  never edited). `DustyPattern::creature()/setCreature()` ("creature": 0
  Dusty, 1 Paws), Settings row Pet, phone `parent <PIN> dusty kind
  paws|dusty`; the pet beacon's `kind` byte (`fx::kPetKindPaws` = 1) so a
  visiting friend's pet is drawn as its own kind. Paws's own drawing is
  `src/patterns/PawsPaint.inc`, included at the end of `DustyPattern.cpp`.
  Foods 15 to 17 (pineapple, pepperoni, cat food hoagie) in `DustyProps`.
  Find the Yarn Ball is the hide-and-seek game with Paws.
- **Sprites and rigs**: `tools/paws_sprites.py` (run from `kids-puck/`)
  cuts the drawings out and writes `src/patterns/paws/PawsSprites.*`:
  egg, baby, kitten (only for the yarn pounce), adult, fly (+2 wings),
  curl (asleep on the lap pillow). The baby and adult have a **rig**: soft
  weight maps at half size for head (0-255) and one other part (ears, jaw,
  tail, wings). `blitRigged` bends the picture per pixel by `PawsPose`
  (head tilt toward `gazeX_`, beat bob, ear twitches, tail swish, wing
  flutter, jaw for chewing, lean when dancing). Eyelids (`eyelid`) slide
  down for blinks, close in a "^" when happy, shut asleep. The middle stage
  is the baby picture, bigger, with longer whiskers drawn on. Region shapes
  are in `RIGS` in the tool; `RIG_PREVIEW=<folder>` writes pictures of them.
  The owner's direction: "not too literal", smooth and lively. Computer
  frame time 2.1 ms (Dusty 3.4 ms); watch unmeasured.
- Bedtime for Paws: flaps, flies off top right, then curled on the lap
  (`drawPawsBedtime`, `flyT_`), purr at 3.6 s.
- **Fish Tank**: `fx::FishTank::step(dt, gx, gy)`; `angle()` is the water's
  down (0 upright), surface square to gravity at `kTankSurface` from the
  middle, spring slosh, held while lying flat (pull along the screen under
  0.3 g). `depth()`, `surfacePoint()`. The old version tipped the wrong way.
- Sounds: `Tada` rebuilt (bells up to a high ring), new `Ding` ("yes":
  two bells up). Ding on app open, each Brush Teeth corner, each sheep.
- Sleepy Sheep: 2.6 s a sheep, tap hurries it over with a hop
  (`hurry_`), "tap me" ring until the first tap (`tapped_`), number swells
  (`popT_`). Brush Teeth: a big brush always scrubs at the current corner.
- Asleep (top buttons): `platform::powerOff` turns off the PM1 LED
  (`M5.Power.M5pm1.setLedEnLevel(false)`), speaker, mic, IMU, socket.
  M5.begin turns the LED back on. Untested on a watch; sleep current
  unmeasured. A full PM1 power-off would stop the drain but then only the
  power button (under the grip case) wakes it.

## Update 17: play together, disco party, egg swipes, kids' pictures

- **Play together** (`fx::kPetPlays` 4: hug, catch, dance, bubbles): pet
  beacon version 3 (`plays`, `play`), `PetLink::playTogether(kind)`,
  `togetherStarted(&kind)`, `visitOn()` (guest here, or mine away and
  taken in); tested in `test_petlink`. `DustyPattern`: `startPlay`,
  `playShowing`, `drawPlayButtons` (row at cy - 0.64 R, 0.28 R apart,
  0.095 R; simulator taps (135, 84), (200, 84), (266, 84), (331, 84)),
  `playTouch` (first in `visitTouch`), `playOffsets` (each pet's move as a
  share of the gap, hop as a share of its body), `drawPlayFx`; 4.5 s each.
  Host: both pets (offsets in `placeForVisit` and `guestAt`); away: in the
  thought bubble (`drawNest`, now at cy - 0.17 R, 0.33 R). Starting one
  counts as play for both (`careForGuest`). Simulator `play:N@t` sibling
  event, `STOPWATCH_SIBLING_KIND=1`.
- **Disco party**: `party_`, `runParty` (loudness from `frame.audio.rms()`
  in dB, -52 to -22 dB as 0 to 1; a voice with no beat for 1.2 s is
  singing: `singAlong_` opens Dusty's mouth and Paws's jaw and floats
  notes), `drawDisco` (spots behind the pet, ball and its button in front;
  button at (cx, cy - 0.63 R), simulator (233, 86)), `hop_` on each beat.
  Chirps and babble are held while it's on (a sound pauses the mic). Off by
  tap, or 90 s quiet, or when the pet sleeps, visits or hosts. Loudness
  scale unmeasured on a watch.
- **Egg**: swipes count, a crack per 80 px of finger travel (`eggStroke_`,
  0.3 s apart).
- **Backgrounds**: the 16 kids' pictures are `art/assets/kid_*.h` (made by
  `tools/art_to_header.py <png> kid_<name> 85` from `kids-puck/`), recipes
  `kKidPieces` in `ArtShows.cpp` (calm and dimmed in the recipe itself, so
  they stay in flash: a static copy cost 0.6% of RAM), backdrop art numbers
  7 to 22 (`kBackdropPieces` 23); in `os::kBackdrops` after the colours.
  "Forest"/"Night Sky" colours renamed Leafy/Midnight. About 800 KB.

## Update 18: built-in touch fix

`touchfix::baseline()` (`kBaseline` in `src/app/TouchFix.cpp`) is the fix
every watch uses until its own Touch check saves one; "Undo the touch fix"
(`touchreset`) saves an empty "touchCal" and goes back to it. A watch's own
fix already includes the baseline (the Touch check chains onto the current
fix), so never apply both. Read a fix: phone `parent <PIN> touch` answers
`parental touch=t1,<sx>,<ox>,<sy>,<oy>|own=0|1` (phone page button "Show
the touch fix"), and the Touch check's result screen shows the same line.
When the owner sends one from a real watch, put it in `kBaseline`
({sx, ox, sy, oy}). Still empty as of update 18.

## Update 19: battery

- The crew radio was on all the time (`info_.crewAlerts`, default on).
  Now Features, "Radio always on" (key "crewAlr2", default off); the radio
  runs only for `pets_.active()` (pet screen, Sleepy Sheep, visits), crew
  apps (`usesCrew`), help, lost, leader, potato, `radioFor_`.
  `Pattern::radioOverride()` forces it either way (Party).
- `Pattern::calmFrameMs()` (default 16): App uses it once no touch or
  button for 1 s; Clock and Rest 50 ms, menus `kCalmFrameMs` 50 ms.
- **Battery test** (107, `BatteryTestPattern`, Settings, tap Battery):
  `fx/battest.h` (tested): 5 stages of `kBattStageSeconds` 20 min, first
  2 min not counted, least-squares fit of mV and % every 5 s; charging
  restarts a stage. `platform::batteryMilliVolts()` (M5PM1 through
  `M5.Power.getBatteryVoltage`; sim falls 2 mV/s, 3 with radio).
  `Pattern::brightnessOverride()`: dark stages 0 (40 while a tap shows
  progress), bright 100. Pet stages draw `allPatterns()[kDustyApp]`. Mic
  and motion on in every stage. Saved "battTest" ("bt1;i:min x10,mV/h
  x10,%/h x10,startMv,endMv,startPct,endPct"); phone `parent <PIN>
  battery` answers `parental battery=<line>`, phone card "Battery test".
  Parental screen-lock times can still switch it to Rest. Results from a
  real watch: none yet. To check in the simulator, shorten the stage
  constants for a run and put them back.

## Update 20: Lady, roomier visits, phone page errors

- **Lady** (Bjorn's pet; his answers and six sheets in `bjorn/`, never
  edited): creature 2, `fx::kPetKindLady`, phone `dusty kind lady`,
  Settings Pet cycles Dusty, Paws, Lady (`(creature() + 1) % 3`).
  `tools/lady_sprites.py` (run from `kids-puck/`) writes
  `src/patterns/lady/LadySprites.*`: 30 poses, each with its own 255-colour
  palette and only each row's visible run (`lady::pick`), about 0.8 MB;
  rigs for `kKitten` and `kAdult` (head, ears, jaw, tail) as Paws's.
  `LADY_PREVIEW=<folder>` writes each cut-out and the rig maps.
  `PawsPaint.inc`'s `blitSprite`, `blitRigged`, `spriteColour` and
  `rigPoint` are templates over the sprite type (via `pick`), and take a
  dither range `[lo, hi)` (`bayer`) for dissolves. Lady's drawing is
  `src/patterns/LadyPaint.inc` (after PawsPaint; update 21 below changed
  her pictures and the tool): `ladyPoseNow()` picks a
  pose from what she's doing (prop, trick, play together, song, disco,
  dance, stroke, doze, idle groom/stretch/look about every 14 to 24 s),
  `drawLady` dissolves the old pose into the new over 0.2 s, rigged when
  sitting (eyes, lids and blush only then). Baby uses the kitten sheet,
  growing and grown the adult ones (2.45, 2.5, 2.75 rb tall). Rug in place
  of the egg (`drawLadyRug`), toy-mouse pounce (`drawLadyPounce`, in the
  hide-and-seek game), bedtime jump to the quilt (`drawLadyBedtime`).
  Foods 18 cat food, 19 fish treat (`dustyprops::kLadyFood0`); eating and
  drinking poses have their own bowl (`ladyBowl_`), so the prop only flies
  in. `drawingGuest_`: a visiting Lady takes the play-together pose, no
  fades. `cat()` is Paws or Lady; `voiced()` turns Chirp and Giggle into
  `Sound::Meow` and Hello into `Sound::MeowHello` for her (the owner: two
  meows, "standard and hello").
- All nine host/guest pairings checked in the simulator
  (`previews/lady/every-pet-visiting-every-pet.png`;
  `STOPWATCH_SIBLING_KIND=0|1|2`). An older watch shows a Lady guest as
  Dusty.
- Visits: the play buttons take the care buttons' place (`buttonAt`,
  same size and reach), pets bigger (`kHostShrink`, `kHostX`, `kGuestX`),
  disco on with a guest, guest hop.
- Phone page: version line (status `|ver=`), error box, busy and tick on
  buttons; a `parental error=` reply is no longer overwritten.
- Computer frame time with Lady about 16 ms (62 fps); watch unmeasured.

## Update 21: Timber, stylized Lady

- **Timber** (the family's dog; the owner's brief `timber/TIMBER.md`, six
  sheets and `poses/sheet-5-listening-howl-and-rumpus.png` with its motion
  notes, never edited): creature 3, `fx::kPetKindTimber`, phone `dusty
  kind timber`, Settings Pet cycles `% 4`. Drawing in
  `src/patterns/TimberPaint.inc` (after LadyPaint): `timberPoseNow()`,
  `drawTimber`, `drawTimberBox` (box in place of the egg, peek dissolving
  to pop halfway), `drawTimberFetch` (the hide-and-seek ball),
  `drawTimberBedtime` (grown: fades onto his grey bed then curls; puppy
  trots in onto a drawn bed). Listening (`listenT_`, `kListenFor` 2.6 s,
  when music starts and as an idle): grown uses sheet 5's three keys
  (relaxed is the rigged `kAdult`, then `kPerk`, `kTilt`), the puppy bends
  its rig (ears up, then head to the viewer's right). Howl: `kTHush` 0.7 s
  then `kTHowl` (sheet 5), as trick 2 (plays `Sound::Howl`) and when
  `singAlong_`. Foods 20 dog food, 21 bone biscuit, 22 carrot
  (`dustyprops::kTimberFood0`); eat, drink, carrot and snack poses have
  their own item (`spDish_`), the puppy eats at its mouth. Sounds
  `Woof`, `Ruff`, `Howl` (`voiced()`: Hello to Woof, Chirp and Giggle to
  Ruff). His sheets are black on black: the tool lifts his darkest fur and
  adds a faint rim (`lift_and_rim`, `dark_below=8`).
- **Lady stylized** (the owner, update 21): `lady-growth-stylized.png` and
  `poses/sheet-5-bedtime-and-affection-stylized.png` only, 10 pictures;
  the realistic sheets stay in `bjorn/`, unused. `ladySprite` maps every
  pose onto those (kiss for ask, catch, meow; young crouch for leaps and
  pounces; rub for purr and walk; curl for rest and naps); eating and
  drinking are the rigged sit with food at her mouth. Ask the owner for
  stylized care, play, jumping and kitten sheets (done in update 37).
- One tool, `tools/pet_sprites.py lady|timber` (`PET_PREVIEW=<folder>`),
  one format `src/patterns/SheetSprite.h` (`sheet::Sprite`, `pick`).
  Lady's and Timber's pose state is shared: `spPose_`, `spFrom_`,
  `spFade_`, `spIdle*`, `spDish*`. `spritePet()` (Paws, Lady, Timber) is
  what `cat()` used to mean for hide and seek, mouth food and labels;
  `cat()` remains only for the bedtime purr.
- All 16 host/guest pairings checked (`previews/timber/every-pet-visiting-every-pet.png`).
  Not checked in the simulator: Timber's fetch game (as with Lady's
  pounce). Flash 82.8%: about 1.1 MB left.

## Update 22: Woodies, smaller Paws, pet backgrounds

- **Woodies** (the family's black cat; the owner's brief
  `woodies/WOODIES.md` and seven sheets, never edited): creature 4,
  `fx::kPetKindWoodies`, phone `dusty kind woodies`, Settings Pet `% 5`.
  `tools/pet_sprites.py woodies` (31 pictures, about 1 MB, rigs for the
  kitten and the adult sit; `fade` darkens the edges of pictures cut at the
  sheet's edge, couch, sink, leg; `pink` brightens the blep's tongue).
  Drawing in `src/patterns/WoodiesPaint.inc` (after TimberPaint):
  `woodiesPoseNow()`, idle routines (`kIdles`: blep 6.4 s, couch nap, slow
  blink, groom, meow, stretch, stand; every 12 to 20 s, the kitten blinks
  in place of the blep), `drawWoodiesBox` (peek, paws, hop), canned food
  23 (eat, eat eyes shut, lick) two times in three, fish treat 24
  (`paintFood(19)`), faucet drink for water, bedtime on the pillow.
  Simulator `STOPWATCH_SETTING_woodIdle=<n>` starts the idles from
  `kIdles[n]` at 3 s (2: blink, groom, meow, blep).
- `DustyPattern::petSays` skips Dusty's wing, fly and moonbeam lines for
  pets without wings.
- **Paws** now uses the palette and row-run format (`tools/paws_sprites.py`
  `pack()`): 793 KB to 287 KB.
- **Backgrounds**: 6 colours, then Rainbow, Unicorn, Butterfly, Mermaid
  Shell, the five pets, Garbage Truck, Fire Engine, Digger, Rocket, Moon
  (`kBackdropPieces` 14). Pet pictures: `tools/make_pet_backdrops.py`
  (cut from each pet's sheet; Dusty's from a simulator picture with the
  buttons hidden, `art/updated/pets/dusty-from-the-simulator.png`; dark
  pets get lifted shadows and a soft glow) into `art/updated/pets/`, then
  `art_to_header.py ... kid_pet_<pet> 85`. Removed: Fairy, Kitten, Puppy,
  Dinosaur, Owl (the owner), Castle, Forest, Night Sky, and six Party
  Puck pictures. A saved removed background is clamped by Party.cpp.
- All 25 visit pairings checked (`previews/woodies/every-pet-visiting-every-pet.png`).
  Flash 81.2%: about 1.2 MB left.

## Update 23: Holidays, Countdown, birthdays, spoken time

- `fx/holiday.h` (tested, `test_holiday`): 10 holidays (`fx::Holiday`,
  Easter by the Meeus algorithm, US Mother's, Father's and Thanksgiving),
  `holidayOn`, `sleepsToHoliday`, `sleepsToYearly`, `countdownList`
  (holidays, birthdays, grown-ups' dates, soonest first, kept in order so a
  short list holds the soonest), `birthdayAdd`, `countdownAdd`,
  `listRemove`, `birthdaySoon`. Birthdays "Name MM-DD|..." (key "bdays",
  up to 24); dates "pic:YYYY-MM-DD:Name|..." or "pic:MM-DD:Name" (key
  "counts", up to 12; `fx::CountPicture`). Both lists live in `Parental`
  now (phone `bday ...` and `count ...`, replies `parental bdays=` and
  `parental counts=`); Party's old crew `bdays` command calls
  `setBirthdays`. `PartyInfo::holiday`, `birthdaySoon`, `soonSleeps`,
  `birthdays`, `countdowns`; `Party::runSky` sets them each minute (and at
  once after a phone command) and pops up the holiday's greeting.
- Drawing: `src/patterns/holiday/HolidayArt.*` (`holidayart::icon`,
  `floater`, `picture`, `cake`, `star`, `burst`; not `bit`, an Arduino
  macro). Apps: `KidHolidays.*`, Countdown 108 (`kCountdownApp`, crew 36)
  and Holidays 109 (`kHolidaysApp`, crew 12); taps on the outer 0.42 R
  sides step, the middle plays. Both beat-reactive. The Christmas group
  is renamed Holidays (same place, so the saved menu bits line up).
- Clock: holiday icon in the sun's place, the greeting or the birthday
  reminder take turns with the name (5 s each); battery at (cx + 0.42 R,
  cy), 0.22 R wide. `fx::timeInWords` reads the time out ("three oh five").
- Phone page: Birthdays and Countdowns cards; asks `bday list` and `count
  list` on connect. `guide-source/phone.js` finds cards by title.
- Simulator: `STOPWATCH_PHONE="time <epoch> -420;parent 1 bday add 12-24
  Grandma;parent 1 count add 2027-01-06 school First day"`.
- Untested on a watch. Flash 81.6%.

## Update 24: phone replies arrive

`platform::phoneWrite` (device) sent each 20-byte piece with
`uartTx->setValue()` then `notify()`; with no value, NimBLE's `notify()`
only marks the characteristic changed (`ble_gatts_chr_updated`) and the
host task sends the value later, so a burst of pieces collapsed into a
few: the owner's "No answer from the watch". Now `notify(data, n,
handle)` (its own mbuf, sent at once), pieces of MTU - 3 up to 180 bytes,
retried every 5 ms up to 0.5 s when the 12 mbufs are full. The Party Puck
(`m5-stopwatch/`) has the same old code: offer the owner the fix there.
Untested on a watch.

## Update 25: Timber's visit size, built-in touch fix, first battery numbers

- `drawTimber`: `visitBig` 1.12 on a visit (`drawingGuest_ || hosting()`),
  1.08 at home; the hug is `kTSit` and catch `kTDisc` in both `kPlays` and
  `kGuestPlays` (the standing `kPawsUp`, 199 x 338, looked skinny).
  Picture: `previews/timber/update-25-visit-size.png`.
- `kBaseline` in `src/app/TouchFix.cpp` is the average of the owner's
  two fixes (puck 1 0.8376, 29.03, 0.8709, 12.65; puck 2 0.8590, 25.90,
  0.8862, 13.14): {0.8483, 27.47, 0.8786, 12.90}, on the watch only
  (`#ifdef ARDUINO`).
- Phone page: `loadAll()` (status, dusty, `bday list`, `count list`) on
  connect and on Use PIN; a "Wrong PIN" reply explains that the cards
  stay empty without the watch's PIN (the watch answers nothing else
  then); the PIN card is first; `quiet=off` clears the times.
- The first real battery test (puck 1, line `bt1;0:180,1421,177,4092,4054,
  99,94;1:180,1151,147,4050,4014,93,89;2:180,2990,375,3990,3906,86,75;3:180,
  814,100,3924,3900,78,75;4:180,997,125,3892,3866,74,70`): dark, radio on
  17.7 %/h (5.6 h); dark, radio off 14.7 %/h (6.8 h); bright 37.5 %/h
  (2.7 h); pet, radio on 10.0 %/h (10 h); pet, radio off 12.5 %/h (8 h).
  Puck 2 (`bt1;0:180,3251,406,4054,3968,94,83;1:180,1151,147,3974,3944,
  84,80;2:180,2096,261,3922,3844,77,68;3:180,1648,209,3848,3800,68,62;4:180,
  759,98,3808,3786,63,60`): 40.6, 14.7, 26.1, 20.9, 9.8 %/h (2.5, 6.8, 3.8,
  4.8, 10.2 h). Radio off agrees across the two; radio on doesn't.
  18-minute stages at 3 to 11% each, so rough.

## Update 26: the reveal, the naming question, sounds on the second core

- **Reveal** (`src/patterns/HiddenStart.inc`, included after WoodiesPaint):
  `drawHiddenStart` draws Lady's rug and Timber's and Woodies's boxes from
  `reveal::kLady/kTimber/kWoodies` (4 frames: rest, wiggle, peek, out) made
  by `tools/reveal_sprites.py` from the owner's `*/poses/hatching-reveal.png`
  (never edited). Each frame is scaled so its base matches frame 0's and
  stands on `k<Pet>Anchor` (the middle of the base; `Sprite::x/y` can't be
  used, `blitSprite` treats them as offsets). Cracks 0 to 2: rest, the
  wiggle frame while `wobble_` > 0.12; 3 peek; 4 out, then it hatches by
  itself after `kComeOutFor` 1.6 s. The old `kRug`, `kBoxPeek`, `kBoxPop`,
  `kBoxPaws`, `kBoxHop` and drawLadyRug/drawTimberBox/drawWoodiesBox are
  deleted. Dusty and Paws keep their eggs.
- **Naming**: 2.5 s after the hatch (unnamed) `nameQuestion` shows
  `drawNameQuestion` (tick at cx - 0.3 R, cross at cx + 0.3 R, cy + 0.55 R;
  simulator (163, 361) and (303, 361)); it takes every tap while up. Yes sets
  `askNameNow` (App opens the name screen); no just closes. Only the Hatch
  sets it, so it asks once. `name_` is "friend" while the child's name is
  the default.
- **Sounds** (`src/app/Sound.cpp`): a sound not kept is made with
  `platform::runInBackground` on the other core and played from
  `sound::service()` (App, once a frame); one at a time, newest queued.
  `sound::prepare(s)` makes one silently; `runVisits` prepares the pet
  screen's common sounds. `sound::warm()` is still not called (update 15).
- **Speed check**: `fx/slow.h` (`noteSlow`, `slowLine`) records frame,
  draw, sound making, Speaker begin/end and Mic end/start times; phone
  `parent <PIN> speed` answers `parental speed=name:worst/newest/over,...`
  (card "Speed check"). Ask the owner for that line: it says whether the
  lag is the speaker/mic switching (untouched so far) or drawing.
- Pet beacon owner is `info_.kidName` (was the frame name, "Name"); a
  received "Name" is blanked in `decodePet`.
- Home group "Dusty" renamed "Pet" (same place), paw-print icon.
- Brush Teeth: `kBrushZoneSeconds` 15, starts after 1 s, crumbs per tooth
  (`popped_`, `popT_`, `toothAt`), tap pops one.
- Timber's catch on visits is `kTSit` with a hop (the ball picture looked odd).
- Owner's ideas from then, built in update 27 (below), except keeping the
  speaker and microphone from switching for every sound (still waiting).

## Update 27: bedtime routine, clock pages, auto turn-off, wake scene

- **Bedtime routine** (`src/patterns/RoutinePaint.inc`, included after
  HiddenStart): `Act::Routine`, steps in `actWhich_` 0 bath (8 bubbles at
  `bubbleU/V` shares of rb, tap pops the nearest, ends at all popped or
  `kBathMax` 12 s), 1 brush (toothbrush at `mouthX_/mouthY_` for sprite
  pets; `scrubbed` grows 1/s while rubbing (`brushRub_`) or wiggling
  (`moved_`, shake over 0.25), 0.5/s otherwise; `kBrushNeeds` 4 s, max 8 s;
  five stars), 2 story (`drawStory` over everything, 3 pages, 4 s or a tap),
  3 bed (`react(critterSleep)`, the pet's own bedtime, 6 s), then
  `wantsSheep()` and App opens Sleepy Sheep. The routine takes every touch
  (`routineTouch`), hides the care and disco buttons, and its words stay
  at the top. Pattern 112 (`kRoutineApp`) and 99 (`kBrushApp`, brushing
  only) are both the Dusty object; `App::selectPattern` calls
  `DustyPattern::startRoutine(brushOnly)`. `BrushTeethPattern` is no
  longer linked in (its file stays). Shaking doesn't make the pet dizzy
  during the routine. Crew 36.
- **Picture prompts**: `BEDTIME-PROMPTS.md` (each pet's bedtime sheet,
  Lady's four stylized sheets; all say to match the original growth art).
- **Clock pages** (`ClockPages.*`: `DigitalClockPattern` 110,
  `CalendarPattern` 111): category `kClockCategory` 9 {36, 110, 111, 42,
  45}, last in `allCategories()`, skipped on home and Show in menu; home
  row 0 opens it. `App::clockSwipe` (±1 swipe over 80 px, 2 a tap on
  lift; `swipeArmed_` off after a switch until the finger lifts); dots at
  cy + 0.94 R. Grown-ups is now {39}. Simulator `W<x0>/<y0>/<x1>/<y1>`
  in `STOPWATCH_PRESS` is one 0.3 s swipe.
- **Buttons**: B click next, A click previous after `kDoubleWindow`
  0.35 s (`aPending_`); a second A or a hold goes home.
- **Auto turn-off**: `fx/autooff.h` (tested): Awake, Warning (last
  `kAutoOffWarn` 20 s) or TurnOff; movement is 0.08 g off a 0.5 s average.
  `App::runAutoOff` (kept on by non-pattern screens, the battery test, a
  sound except during the warning, both buttons, visits, running timers),
  2 min while resting, `drawAutoOff`, "offBy" 3. While resting,
  `runPower` caps brightness at 20 (40 for 5 s after input, `stillFor_`). Parental "autoOff" (10,
  0 = never), phone `autooff <min>|off`, status `|autooff=`, card "Turns
  itself off".
- **Wake scene**: DustyPattern `wakeScene`, "wakeDay" (year*400 +
  month*32 + day); first open of a day after 5 am shows it asleep 2.8 s,
  then "*yawn* good morning!", Yawn and the sun.
- **Clock code**: `PartyInfo::puckCode` (two last MAC bytes), Bluetooth
  "Kids Puck <code>" until named; the clock draws the name or the code
  left of the middle; no name under the time, no status line.
- **Valentine's**: `holidayart` `cachedHeart` (10 PSRAM canvases by radius
  and hue): 5.7 ms to 0.2 ms (Countdown), 6.6 to 0.4 ms (Holidays).

## Update 28: Settings by topic, no crew switches, Updates page

- **Settings pages** (`App.cpp`): `SettingItem` (every row), `SettingPage`
  and the `kPages` table (title, the row's second line on the top page,
  hue, items); a row whose item is `kItPage + n` opens page n. One menu
  kind, `kSettings`, with `settingsPage_` (App.h) saying which page;
  `fillSettings`, `menuPicked` and `menuBack` work from the table;
  `rowOf(page, item)` finds a row (hold A goes back to the row you came
  from). `pagesFit()` checks every page against `MenuScreen::kMaxItems`.
  Pages: Screen, Sound, Pet, Safety, Battery and power, Connections,
  Extras, System checks (the owner's name for them). A new setting goes on
  its topic's page; add an item, a `case` in both switches and a place in
  `kPages`. Saved keys and phone commands unchanged.
- **No crew things** (the owner): `Party::setFeatureField` keeps swarm
  cues, follow the leader and the water reminder off; `setSync` and the
  `sync` command keep crew sync off; a fall no longer calls `crew_.fell()`
  (the Lost screen's clock and the phone alert still run). Pet visits,
  Fireflies, Bees, Mood Ring and Hot Potato are kids' things and stay.
- **Updates page**: `tools/make-updates-page.py` (a copy of the Party
  Puck's, Kids Puck words and buttons; also shows notes like "Install
  pages - date: title" with their own name) reads `CHANGELOG.md`. The
  website job's step "Make the Kids Puck's Updates page" writes it to
  `m5-stopwatch/web/kids/updates/index.html` (published at
  `kids/updates/`; not committed). Keep changelog headings as
  `## Update N - date: title`. Linked from the loading page and the phone
  page.

## Update 29: crash fix, Watch log, turning off, deeper bath

- The owner's watch froze ("Last restart: froze (watchdog)") popping bath
  bubbles. Likely cause: `platform::soundStop` ended the speaker and
  restarted the mic, then the next sound ended the mic and began the
  speaker again, within milliseconds, for every pop. Now `soundStop` only
  stops; `serviceSpeaker` ends the speaker after `kSpeakerLingerMs` 600 ms
  of quiet, then restarts the mic. `Sound.cpp`'s `find` ignores extra
  pitches not made yet. Not proven: read the Watch log after the next one.
- **Watch log**: `fx/trail.h` (tested, `test_trail`): 24 lines of 36
  characters with times. `platform::trail(fmt, ...)` adds one (main core
  only; on events, not every frame); on the watch the trail is
  `RTC_NOINIT` (survives a crash or watchdog, not a power-off), and
  `begin()` reads the previous run's (`lastTrail()`) and the core dump's
  summary (`crashDump()`: task, pc, cause, address, up to 16 calls;
  the coredump partition, ELF format, erased once read). Decode the
  addresses with `xtensa-esp32s3-elf-addr2line -e firmware.elf` from a
  build of the same commit (the log's `ver=`). `App::beginWelcome` saves
  "crashLog" (`ver=|why=|crashes so far=|dump=|before it:;<trail>`) after a
  crash, freeze or brownout, counts "crashes". Logged: pattern opens,
  `sound` and `make sound` (number and pitch x 1000), speaker and mic,
  `bath pop`, both-button off and each `off:` step, long frames, "ok"
  every 20 s with free fast RAM. Its buffers are in PSRAM (static ones
  cost 3.4% of RAM).
- `WatchLogPattern` (113, `kWatchLogApp`, crew 36): Settings, System
  checks, Watch log; tap swaps Now and Last crash, drag scrolls.
- Phone `parent <PIN> log` answers `parental crashlog=<saved>` and
  `parental trail=<now>|ver=|up=<s>`; `log clear` forgets the crash. Card
  "Watch log": Show, Download (`kids-puck-log-<date>.txt`), Forget.
- Simulator: `STOPWATCH_CRASH=<dump text>` pretends the last run crashed
  (screenshots don't keep settings, so the saved log only shows in a
  normal run).
- Turning off: `sleepUntilButton` waits at most 3 s for the buttons to be
  let go and keeps `ESP_PD_DOMAIN_RTC_PERIPH` on while asleep so the
  pull-ups hold. Untested on a watch.
- Bath: sprite pets' tub from by + 0.45 rb to by + 1.55 rb (their feet are
  at by + 1.4 rb), bubbles 0.15 rb lower (`kTallBubbleDrop`); Dusty's to
  by + 1.3 rb. `previews/watch-log/update-29-bath-and-watch-log.png`.

## Update 30: one big program area, bigger bubbles

- `firmware/partitions-kids.csv` (`board_build.partitions` in
  `platformio.ini`'s stopwatch env): nvs 0x9000 0x5000 and otadata 0xE000
  0x2000 exactly as `default_16MB.csv`, then one `ota_0` app at 0x10000 of
  0xDE0000 (13.9 MB), `spare` (data, spiffs subtype, unused) at 0xDF0000 of
  2 MB kept free for later (the owner), and coredump at 0xFF0000 0x10000
  (the Watch log reads it). app1 and spiffs are gone (nothing used them). The installers write
  bootloader 0x0, partitions 0x8000, boot_app0 0xE000 and firmware
  0x10000, never 0x9000, so NVS survives an install without "Erase
  device". Flash 37.4% after (83.0% before). Keep nvs and otadata as they
  are in any later change. Limit to remember: on the S3 the program's
  read-only data and the 8 MB PSRAM share one 32 MB address window, so
  the program can grow to about 20 MB of data at most; far off.
  Untested on a watch: if one won't start after this install, the
  rescue is download mode (update 15's notes) and an install with Erase.
- Bath bubbles `rb * (0.26 + 0.04 * (i % 3))` (were 0.16 + 0.03), tap reach
  0.36 R (was 0.3 R). `previews/watch-log/update-30-bigger-bubbles.png`.

## Update 31: the watchdog crash, System checks in one place, Speed page, log Copy

- **The crash** (update 30's Watch log, `froze (watchdog)`, `task background
  pc 4215885e`, decoded with addr2line on a build of 8d7038e:
  `__kernel_rem_pio2f` < `sinf` < `wave`/`tone` < `renderSound` (playTune) <
  `makeInBackground` < `runBackground`). `runInBackground`'s task ran at
  priority 1 on core 0, and a long render kept IDLE0 (priority 0, the only
  task the task watchdog watches) from running for 5 s. Now
  `tskIDLE_PRIORITY`, so they share the core. `fx/sound.cpp`'s `wsin()` wraps
  angles to 0..2 pi before `std::sin` (newlib's sinf is slow past about 200;
  overtones reach thousands); output within 2 of 32767 of before. On the
  computer it is slower (glibc's sinf has no slow path), on the watch
  unmeasured: the Speed check's "Making a sound" will say.
- Trail kept twice: `rtcTrail` (RTC_NOINIT) and `ramTrail` (`__NOINIT_ATTR`,
  1 KB of fast RAM, 25.9% to 26.2%); `startTrail` reads the RAM copy first.
  The owner's crash record had an empty trail; which copy survives on the
  watch is unknown.

- The owner's watch answered `log` with "Unknown parent command", which
  only updates before 29 say: that watch wasn't on 29 or 30 (check its
  start screen's version before chasing a crash). The phone page's
  `needs` now has `logShow`, `logSave`, `logCopy`, `logClear` at 29.
- System checks page: `kItVersion` (shows `PARTY_PUCK_UPDATE_TEXT`),
  `kItWatchLog`, `kItSpeed`, `kItBatteryNow` (also on Battery and power),
  `kItBatteryTest`, `kItTouch`, `kItAbout`.
- `WatchLogPattern`: 3 pages (`kPages`), page 2 Speed from `fx::slowStats()`;
  `WatchLogPattern::openOn(page)` picks the page the next open shows
  (System checks' Speed check row). The simulator never calls `noteSlow`,
  so its Speed page shows zeros.
- Phone page: `freshLog(then)` sends `speed` then `log` and runs `then` when
  the trail arrives (`logThen`); Copy uses `navigator.clipboard`, falling
  back to "press and hold the log"; the text file has the speed lines.
  `previews/watch-log/update-31-system-checks.png`.

## Update 32: the time in capitals

`fx::timeInWords` capitalises each word, and after a hyphen or apostrophe
("Six Forty-Five", "Seven O'Clock"); `test_learn` updated. Only the
clock face uses it. `previews/clock/update-32-time-in-capitals.png`.

## Update 33: no guilt (the owner's rule)

The owner, 23 December 2026: "I really don't like anything that creates
emotional attachment and guilt in order to keep kids engaged. None of
that." **Never add** lines or behaviour that plead, guilt, say the pet
missed or needs the child, ask them to stay, or punish time away; no
"come back" nudges (buzzes, pop-ups) to pull a child back to the pet.
- `fx::critterFeral` always returns false (`neglect` is still counted and
  saved, so save lines are unchanged); `test_critter`'s neglect test checks
  it stays false.
- `kFeral` lines are plain greetings (the mood is never reached); "love
  you", "best friend", "forever", "please" lines replaced in `kContent`,
  `kHungry`, `kThirsty`, `kBored`, `kMessy`, and `dustylife.cpp`'s
  Christmas surprise.
- `DustyPattern::begin`: time away can't take a need below 0.45 (or where
  it already was), above the 0.3 "low" mark; greeting is "hi %s!".
- The need-low buzz is off (`(void)newlyLow`); Settings' Buzz row says
  "for timers and visits".
- Phone page: "Checking the puck" card (which check for what) before
  Watch log, Touch, Battery test, Speed check.
  `previews/watch-log/update-33-phone-checks.png`.

## Update 34: Kind Words, in the owner's voice

- Pattern 114 (`kKindWordsApp`, crew 36), category "Kind Words" after
  Grown-ups (so the saved Show in menu bits line up; `kClockCategory` is now
  10), home icon `PictureHome::Sun`. Next free pattern: 115.
- `fx/kindwords.h` (tested, `test_kindwords`): 52 `KindLine`s in the order
  the owner recorded them (text with '|' row breaks, at most 3 rows of 22,
  `KindPicture`, `KindKind` Say/Do/MyTurn, `KindWho`, hue). `kindWhoFor`
  picks Artemis or Bjorn from the child's name (any other name or none sees
  every line); `KindDeck` shuffles, each once a round, never twice running.
  Line i is voice clip i: change both together.
- The owner's voice: `kids-puck/voice/kind-words/NN-*.mp3` (cut from their
  memo; the memo itself is not kept, its file name was an address), packed
  by `tools/voice_to_header.py` (ffmpeg: 16 kHz, high-pass 140 Hz,
  loudnorm -15 LUFS, ends trimmed) as IMA ADPCM (`fx/adpcm.*`, tested) into
  `src/patterns/kind/KindVoice.cpp` (generated, 854 KB). `sound::playVoice`
  unpacks into its own PSRAM buffer (`kLongestSamples`, 6 s) and plays it;
  a sound finished on the other core after it doesn't cut it off.
- `KindPictures.cpp` draws every picture with fastdraw (no per-pixel
  painting except `dustyprops::heart`); `breath()` is 4 s in, 4 s out.
- `KindWordsPattern`: voice 0.35 s after a card comes up; tap anywhere for
  the next (after 0.5 s), the speaker at (cx, cy + 0.8 R) to hear it again;
  MyTurn cards show a star there after the voice (Ding), tap for Tada and a
  burst. Nothing saved. Buttons are not captured (hold A still goes home).
  Simulator: `STOPWATCH_KIND=<n>` starts on line n.
  `previews/kind-words/` (MP4 with the voice, every card, the home bubble).
- Not built: grown-ups adding their own lines from the phone, kind words
  at the wake-up or bedtime (asked the owner). Untested on a puck.

## Update 35: "O'Clock" over the hands

The owner read "Five Oh Clock": on the hour the minute hand covered the
apostrophe. `ClockPattern` now draws the time in words after the hands
(`wordsOnTop`), edged in black (8 offset copies). The words themselves
were already right. `previews/clock/update-35-oclock-over-the-hands.png`.

## Update 36: the child's Settings, A twice everywhere

- `kPages`: `kPgTop` is the child's page ("Settings": Brightness,
  Background, Colours, Theme, Loudness, Pet name, then `kItPage +
  kPgGrown`); `kPgGrown` ("Grown-ups") holds the topic pages. The home gear
  opens `kPgTop` with no code; picking Grown-ups opens `kGate`, and the code
  opens `kPgGrown`. `menuBack`: a topic page goes to Grown-ups, Grown-ups and
  the gate to the child's page (at the Grown-ups row), that to home. A
  new kid-safe setting goes on `kPgTop`, anything else on a topic page.
- Menus: A pressed twice within `kDoubleWindow` is `menuBack()`; one press
  is up a row after the window (`aStep`). `openMenu` clears `aPending_`.
- Buttons on the puck: an `esp_timer` (`watchPresses`, every 5 ms, two
  looks alike make a change) counts presses; `fx::PressLatch` (tested,
  `test_presslatch`) reports one that came and went between frames as down
  for one frame. Before, `M5.BtnA.isPressed()` once a frame missed quick
  presses on slow frames (the pet). `sleepUntilButton` stops the timer.
  Untested on a puck.
- The welcome (`os/Welcome.cpp`) says "YOU ARE LOVED" (was "HELLO,
  FRIEND!"), the owner's wish.
- `previews/settings/update-36-kids-and-grown-ups.gif`,
  `previews/welcome/update-36-you-are-loved.png`.

## Update 37: bedtime in each pet's pictures, Lady's new poses

- The owner's eight sheets from `BEDTIME-PROMPTS.md` (never edited):
  `*/poses/sheet-6-bedtime-routine*.png` for Lady (bjorn, stylized), Paws
  (artemis), Timber and Woodies, each six cells left to right, top to
  bottom: bath, toothbrush, towel, story, yawn, asleep; and Lady's
  `bjorn/poses/sheet-1-care-stylized.png` to `sheet-4-kitten-stylized.png`.
- `tools/pet_sprites.py`: `cell_box(img, i)` finds drawing i of a 3 x 2
  sheet (the big patch whose middle is in cell i, plus small bits like
  bubbles and balls; it may reach past the cell's edge; specks under 150
  pixels dropped; needs scipy). `bed_config()` (`pet_sprites.py bed`)
  writes all four pets' bedtime sprites to `src/patterns/bed/BedSprites.*`
  (namespace `bed`, `k<Pet><Bath|Brush|Towel|Story|Yawn|Sleep>`), each
  sheet scaled so its yawn (a sit) is 280 tall, as tall as the pet's own
  sitting picture; Timber and Woodies lifted and rimmed as before. A
  picture's tuple may carry its own options (dark_below, rim).
  `lady_config()` adds 23 poses, each sheet scaled by its plain sit
  (adult 280, kitten as `kitten`): eat, drink, content, yawn, ask, groom,
  leap, pounce, catch, batL, batR, meow, crouch, spring, land, walk,
  stretch, kWalk, kMilk, kYarn, kJump, kCurl, kHappy.
- `RoutinePaint.inc`: `routinePose()` (0 bath, 2 towel for `kTowelFor` 2 s
  after the bath (`towelAt_`), 1 brush, 3 story for `kStoryIntro` 2.2 s
  before the pages, 4 yawn for `kYawnFor` 2.4 s, 5 asleep; -1 for Dusty,
  guests, eggs) and `drawBedPose` (scale `kTall[pet][stage]` / 280, the
  same heights as each pet's Paint file; 0.2 s dissolves; soft z's asleep).
  DustyPattern draws it in place of the pet (`bedArt`); the pets' own tub
  and brush replace the drawn ones; bubbles and stars stay. The story
  branch no longer calls `runAct` twice in a frame (`actRan`).
- `LadyPaint.inc`: `ladySprite` gives every pose its picture; `ladyDish`
  has the bowls; the pounce and bedtime jump use crouch, spring, land;
  idles groom, stretch, rest, yawn. `STOPWATCH_SETTING_ladyPoses=1` shows
  every pose in turn (1.6 s each from 2 s; never saved on a puck).
- Previews: `previews/bedtime/<pet>-bedtime-routine.*` (update 27's in
  `previews/bedtime/update-27/`), `previews/lady/update-37-every-pose.*`
  and `update-37-kitten-every-pose.*`. Untested on a puck. Flash 54.8%.

## Update 38: the clock without the time, clean clock pages

- The owner's puck (on update 34) lost its time after the battery ran flat;
  the clock then hid the name and battery. `ClockPattern`'s
  `drawWhoAndBattery` lambda draws them in both cases; "Ask a grown-up to
  set the time" moved to cy + 0.24 R and + 0.38 R.
- `App` draws the picture background (`drawBackdrop`) for 110 and 111 as
  well as 36: they skip `fillScreen` when `theme.painted`, so with a
  picture background they drew over the last frame (the owner's photos:
  "Timers" with "Calendar" and "connect the phone" piled on top).
- `clockNow` (device) writes "clock chip: not found" or "clock chip:
  YYYY-MM-DD HH:MM" to the Puck log once per start: whether the RTC kept
  the time through a flat battery is unknown until a log shows it. The
  phone page sends the time on every connect.
- Simulator `STOPWATCH_NO_TIME=1`: no time until the phone sends one.
  `previews/clock/update-38-*`.

## Update 39: the pets' radio in the Puck log

The owner's two pucks didn't find each other for a visit (one was on
update 34). `Party` now trails: "radio on" / "radio would not start" /
"radio off: sent N, heard N" (`runCrew`), "pet radio: heard a friend
<dBm>" (first pet packet), "pet radio: friend close|gone"
(`friendHere()` changes), and once a minute (first 10 s after it starts)
`logRadio`: "radio tx<sent> rx<heard> <rssi>dB close|offpet|far|none",
or with `e` send refusals, `d` packets dropped from the full queue, `b`
packets neither crew nor pet, `c` channel when any is odd
(`platform::crewStats`, new; channel should be 1). One line a minute so
the 24-line trail isn't flooded. Simulator `STOPWATCH_TRAIL_ECHO=1`
prints each trail line. Read both pucks' logs together: tx with no rx on
both means nothing arrives; rx with "far" means the distance numbers
(-72 in, -80 out) are too strict for real pucks.

## Update 40: Fire (for Bjorn)

- The owner: "Bjorn really likes fire ... a lighter and a candle visual -
  not crew mode just visual ... good quality and flame tilts like the
  water. Tap to blow out and light." Group "Fire" {115 Fire Candle, 116
  Lighter} after Kind Words (saved Show in menu bits line up;
  `kClockCategory` 11), home icon `PictureHome::Flame`. Crew 60 (Yule Log).
- `fx/flame.h` (tested, `test_flame`): `FlameTilt` points the flame up
  against gravity all the way round (upside down too, short way round,
  `wrapAngle`), spring 30/s^2, damping 5.5/s, a sideways jolt swings it,
  lying flat (pull under 0.3 g) keeps the last way. `speed()` makes the
  tip trail.
- `src/patterns/fire/FirePattern` (one class, `Kind::Candle|Lighter`):
  body painted per pixel twice at `begin()` (lit by its flame, and dark)
  into PSRAM members (300 x 340 each), mixed per frame by the flame's
  brightness. Flame drawn per pixel in its own turned frame (`drawFlame`,
  candle or lighter colours; dimmed inside the lighter's chimney). States
  Lit, Blowing (0.26 s, bends away from the finger, `blowDir_`), Out
  (wick ember, curling smoke `Puff`s rising the flame's way), Lighting
  (candle: a match 0 to 1.3 s, lights at 0.4 s; lighter: wheel spin, 16
  sparks falling with gravity, catches at 0.1 s with a 1.35 whoomp). Beat:
  flare and an ember. Gusts every 7 to 16 s. Taps 0.35 s apart.
- Sounds `Puff` and `Flick` (`fx/sound.cpp`, names "puff", "flick").
- `sq` is an Arduino macro: the file uses `sqr`.
- Computer frame time 1.8 ms (candle), 2.8 ms (lighter), as Candle 103's
  2.0 ms; puck unmeasured. Previews `previews/fire/`.

## Update 41: faster fire, A twice everywhere, seconds dot

- `FirePattern`: bodies painted once with `platform::runInBackground`
  (`painted_` 0/1/2, `paintJob`), kept across opens, faded in
  (`bodyFade_`); dark glow in 4 x 4 blocks from `glowLut_`
  (`drawBigGlow`); body mix by the 565 spread-multiply trick; the flame's
  bend and width from 96-step tables per frame. Computer 0.6 ms candle,
  1.0 ms lighter (were 1.8, 2.8). `FlameTilt` stiffness 60, damping 8.
- `runInBackground` (device) passes each job with its task (`new
  Background`, deleted after): the one shared slot could be overwritten.
- App: `kDoubleWindow` 0.45 s, and the A window doesn't run out while A
  is down (`!input.buttonA`): on slow frames the latch shows each press
  over two frames, so the window expired between them. Hold A goes home
  from `capturesButtons()` apps (Timers) too.
- Settings Grown-ups row says "Ask a grown-up" (it showed the code).
- `ClockPattern`: the seconds dot's fraction counts from when `t.second`
  changed (was `timeMs % 1000`, out of phase, so it jumped back).
- Phone page `connect()`: up to 5 tries (0.6 s more each, 0.3 s settle)
  for Windows Chrome's "GATT Server is disconnected".

## Update 42: Molly's second recording

- 21 lines (`kindLine` 52 to 72, all `W::Everyone`, `kKindLineCount` 73)
  in the order she said them; clips `voice/kind-words/53-*.mp3` to
  `73-*.mp3` cut from her memo (not kept; its file name was an address),
  `tools/voice_to_header.py` expects 73, `KindVoice.h` `kClipCount` 73 and
  `kLongestSamples` 12 s (Twinkle is 10.1 s). Voice data 1.5 MB.
- Transcribed with faster-whisper small.en (pip, model from huggingface;
  medium needs cas-server.xethub.hf.co, not allowed). Line 64's ending
  heard as "and are loved"; written "and adored" (best guess, told the
  owner). A trailing "Yeah" after line 60 and a lone "You" at the end left
  out.
- New pictures `KindPicture::Sunshine`, `Universe`, `Island`.
  `test_kindwords`: each child's deck is 69.
  `previews/kind-words/update-42/`.

## Update 43: off at 3%

- The owner, 30 December 2026: "I want battery protection for kid
  pucks." The clock chip's backup is a 10 uF capacitor (M5Unified's
  `RTC_Class.inl`), so a flat battery loses the time.
- `fx/lowbatt.h` (tested, `test_lowbatt`): `LowBattery` warns after
  `kLowBattHold` 20 s at or under `kLowBattPct` 3% (not charging, reading
  known, switch on), then `TurnOff` after `kLowBattWarn` 10 s more; any
  reading above, or charging, starts again.
- App: `runLowBattery` (after `runAutoOff`), `drawLowBattery` ("Charge
  me!", empty battery and plug, a ring of dots), Yawn at the start; off
  with "offBy" 4 and a trail line "off: battery N% NmV". Switch
  `kItLowOff` on Battery and power, key "lowOff", default on
  (`lowBattOn_`).
- Simulator `STOPWATCH_BATTERY=3` turns it off about 30 s in (the sim
  quits). `tools/record-video.sh` now carries on if the program quits
  early. Preview `previews/battery/update-43-off-at-3-percent.mp4`.
- Untested on a puck: how long the clock lasts on what's left, and what
  voltage 3% is.

## Update 44: New Year from the Party Puck, for kids

- The owner, 31 December 2026: "Pull the nye build from the party puck
  and make it kid appropriate." Copied from the Party Puck's update 72
  (never shared): `patterns/newyear/NewYearScenes.*` as they were, plus
  the cork pop and picture turns in `NewYearDraw.cpp` and the dimmed clock
  in `NewYearPattern.cpp`.
- `NewYearArt.h` is the Party Puck's header with `kStill0` and `kGrid1_*`
  (the champagne glasses, still and animated) taken out: their table
  entries are `nullptr` and size 0, and `drawStill`/`drawGrid` return
  false for them. Never show them. No midnight kiss: its turn is
  `hugs()` (hearts, HUGS ALL ROUND); `drawLips` is gone. The bubbly bottle
  and cork pop stay (unlabelled, fine as sparkling cider).
- `Party` skips the "Happy New Year!" holiday pop-up when the New Year
  countdown is on, so it doesn't cover the pop.
- Not copied: the Party Puck's New Year row on the home menu, the clock's
  "to 2027" line and the 11:50 pm auto-open (the kids' home is pictures).
- Preview `previews/new-year/update-44-midnight.mp4` (GIF beside it):
  `STOPWATCH_PHONE="time 1798786785 -420"` on pattern 78, 90 s.

## Update 45: the canvas is 480 on a puck

- M5GFX's `Panel_StopWatch` is 480 x 480 (`panel_width`, `memory_width`),
  so `display.width()` and the App's canvas are 480 on a puck; the
  simulator's `kPanelSize` is 466. Code that walks the canvas buffer must
  use `c.width()` as the row length, never 466. `NewYearScenes.cpp` (copied
  from the Party Puck, which has the same fault) used 466: on the puck every
  picture sheared into stripes. Now `at(c)` gives the top left of a 466
  square centred in the canvas and sets `gW`, the row length.
- To check such code, set `kPanelSize` to 480 in
  `src/platform/sim/platform_sim.cpp` for a run, then put it back.
  `previews/new-year/update-45/`.

## It's a puck, not a watch (the owner, 23 December 2026)

"It's called a puck for my project not watch." In anything people read
(screens, phone page, install page, guide, README, changelog) call it the
**puck** (pucks). Only the hardware's name, M5Stack StopWatch, and the verb
("watch me") keep the word. Code names (`WatchLogPattern`, `watchLog`,
`kWatchLogApp`) stay as they are. On screen the Watch log is "Puck log".

## Install pages ask before erasing (22 December 2026)

With `new_install_prompt_erase: false` ESP Web Tools erases every watch that
has no Improv Serial (ours), without asking (checked in its source,
`install-dialog.js`). So until this date every install wiped the watch's
settings. The workflow now writes `true` for all five install lists: the
installer shows an "Erase device" tick box, left unticked to keep settings.

## Recording Dusty

The simulator very rarely (about one run in twenty) crashes as it quits
after a recording; the recording is already written. Not seen on the
watch, which never quits. Unexplained so far.

Any tap cracks the egg. The learning games' answers are at about
(96, 329), (231, 329), (373, 329) for words and (109, 342), (233, 342),
(354, 342) for numbers. The buttons' middles are about (101, 329) food,
(183, 388) water, (283, 388) play and (365, 329) sleep.
`STOPWATCH_CREW=off` keeps the pretend crew's pop-ups out of the picture,
and `STOPWATCH_NAME=Artemis` sets the name it greets. Screenshot mode runs
at about 64 frames a second of real time, so ask record-video.sh for about
a third more seconds than the script needs.

## Records

With each update: a new entry at the top of `CHANGELOG.md` (New, Changed,
Fixed; leave nothing out), bump `firmware/src/app/Version.h`, rebuild the
Windows zip (`tools/build-windows-sim.sh`) and the previews, and add a row
to the storage table in `README.md`.
Guide page 9 is the case to print: the M5Stack StopWatch Magnetic Grip
Case by yetzt on Printables (printables.com/model/1747065), the owner's
choice: a hand grip with the watch on top and a wrist cord. Credit yetzt.
Its photos are yetzt's: link, don't copy. Our pictures and drawing of it
are made from the owner's download of its 3MF (not kept in the repo):
`tools/case/`. Not
the Party Puck's own magnet base. Printables blocks automated fetches.

Since update 5, also refresh the guide (`guide-source/`, see its README:
the "What's new" page, the cover's update number, `shoot-all.sh` and
`phone.js` for pictures if they changed) and save `Kids-Puck-Guide.pdf`
plus `guide-history/Kids-Puck-Guide-update-N.pdf`. The website serves it at
`kids/Kids-Puck-Guide.pdf`.

## Storage log (`pio run -e stopwatch` in `firmware/`)

| Date | Change | RAM | Flash |
|---|---|---|---|
| 2026-12-11 | Update 1: the Kids Puck begins, sound, kids' Dusty | 22.9% | 27.8% |
| 2026-12-11 | Update 2: bigger Dusty, always-on colour buttons, loading page | 22.9% | 27.7% |
| 2026-12-11 | Update 3: pictures for food, water, play, bed; Grown-ups page | 22.9% | 28.1% |
| 2026-12-11 | Update 4: parental controls, picture menu, Learn games, kids' clock, bottle and diaper | 22.9% | 28.6% |
| 2026-12-12 | Update 5: two weeks to grow, tricks, games, surprises, book, Dusty on the phone | 22.9% | 28.8% |
| 2026-12-14 | Update 6: easier taps, Touch check, Banana off | 22.9% | 28.8% |
| 2026-12-14 | Update 7: code 1983, Sleepy Sheep, flashlight bubble, no hot dog | 22.9% | 28.9% |
| 2026-12-14 | Update 8: pet visits, the Party Puck's radio fixes | 23.2% | 29.1% |
| 2026-12-14 | Update 9: dance, goodnight and sheep together; rested pets nap | 23.2% | 29.1% |
| 2026-12-17 | Update 10: gentle buzzes, side socket power off | 23.3% | 29.1% |
| 2026-12-17 | Update 11: Brush Teeth, Fish Tank, battery on the clock | 23.3% | 29.3% |
| 2026-12-21 | Update 12: kids-only clean-up, speed, six Party Puck shows, name on clock, Turn off | 23.7% | 29.9% |
| 2026-12-21 | Update 13: top-button power, fast charge, backgrounds and colours (7 pictures), bedtime, pet name | 25.9% | 35.2% |
| 2026-12-21 | Update 14: no help button | 25.9% | 35.2% |
| 2026-12-21 | Update 15: restart rescue, child's name from the phone | 25.9% | 35.2% |
| 2026-12-21 | Update 16: Paws (pictures and rigs, ~860 KB), level water, clearer bedtime apps, "yes" sounds, LED off asleep | 25.9% | 48.8% |
| 2026-12-21 | Update 17: play together on visits, disco party, egg swipes, 16 kids' backgrounds (~800 KB) | 25.9% | 61.1% |
| 2026-12-21 | Update 18: read a watch's touch fix, built-in touch fix | 25.9% | 61.1% |
| 2026-12-21 | Update 19: radio only when needed, calm screens at 20 fps, battery test | 25.9% | 61.2% |
| 2026-12-22 | Update 20: Lady (30 poses, ~0.8 MB), roomier visits, two meows, phone page errors | 25.9% | 74.4% |
| 2026-12-22 | Update 21: Timber (30 poses, ~1 MB), stylized Lady (10 poses, ~0.3 MB), woof, ruff, howl | 25.9% | 82.8% |
| 2026-12-22 | Update 22: Woodies (31 poses, ~1 MB), Paws packed (-0.5 MB), backgrounds trimmed, one of each pet | 25.7% | 81.2% |
| 2026-12-22 | Update 23: Holidays and Countdown apps, birthdays and countdown dates, spoken time, battery moved | 25.7% | 81.6% |
| 2026-12-22 | Update 24: phone page replies sent whole | 25.7% | 81.6% |
| 2026-12-22 | Update 25: Timber the right size on visits, both watches' touch fixes averaged in | 25.7% | 81.6% |
| 2026-12-22 | Update 26: reveal sheets (~200 KB, old rug and boxes gone), naming question, sounds on the second core, speed check | 25.8% | 82.9% |
| 2026-12-22 | Update 27: bedtime routine, clock pages (digital clock, calendar), turns itself off, good morning, code on the clock, faster Valentine's | 25.9% | 82.9% |
| 2026-12-22 | Update 28: Settings grouped by topic, crew switches kept off, Updates page | 25.9% | 82.9% |
| 2026-12-22 | Update 29: Watch log (crash trail, core dump summary), speaker stays on between sounds, turning off fixes, deeper bath | 25.9% | 83.0% |
| 2026-12-22 | Update 30: one 13.9 MB program area (was 6.25 MB) and 2 MB spare, settings area unchanged; bigger bath bubbles | 25.9% | 37.4% |
| 2026-12-23 | Update 31: watchdog crash fixed (background sounds at idle priority), every check under System checks, Speed page, log Copy | 26.2% | 37.4% |
| 2026-12-23 | Update 32: the time in capitals | 26.2% | 37.4% |
| 2026-12-23 | Update 33: no guilt or pleading from the pet, checks guide on the phone page | 26.2% | 37.4% |
| 2026-12-24 | Update 34: Kind Words, 52 lines with pictures and the owner's voice (~850 KB) | 26.2% | 43.6% |
| 2026-12-24 | Update 35: the clock's words over the hands ("O'Clock" clear) | 26.2% | 43.6% |
| 2026-12-24 | Update 36: the child's own Settings page, Grown-ups behind the code, A twice goes back everywhere, buttons watched every 5 ms | 26.2% | 43.6% |
| 2026-12-31 | Update 45: New Year pictures the right shape on a puck (480 across) | 26.7% | 65.2% |
| 2026-12-31 | Update 44: New Year cork pop and pictures, for kids (~2.9 MB) | 26.7% | 65.2% |
| 2026-12-30 | Update 43: off at 3% so the clock keeps the time | 26.3% | 59.7% |
| 2026-12-25 | Update 42: 21 more Kind Words in Molly's voice (~0.7 MB) | 26.3% | 59.6% |
| 2026-12-25 | Update 41: faster fire, A twice everywhere, code hidden, smooth seconds | 26.3% | 54.9% |
| 2026-12-25 | Update 40: Fire, a candle and a lighter | 26.3% | 54.9% |
| 2026-12-24 | Update 39: the pets' radio in the Puck log | 26.2% | 54.8% |
| 2026-12-24 | Update 38: name and battery before the time is set, clock pages over a picture, clock chip in the log | 26.2% | 54.8% |
| 2026-12-24 | Update 37: bedtime in each pet's own pictures (24, ~0.9 MB), Lady's 23 new poses (~0.7 MB) | 26.2% | 54.8% |
