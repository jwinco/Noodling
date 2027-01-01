# Boise B14 Party Puck: every update

Everything that has changed, newest first. Each update lists what is
**new**, what **changed** and what was **fixed**, and links the guide (PDF)
as it was at that update (on the project's Releases page since update 54).
The guide's second page always shows the latest update.

The Boise B14 Party Puck (called Totem OS until update 15) is built on Justin Belcher's
[Stopwatch firmware](https://github.com/jkbelcher/Stopwatch) (MIT).

Up to update 35 nothing had been tried on a real watch: everything was
checked in the simulator and by the automatic tests. On 11 December 2026
the owner installed update 35 on their watch and reported everything
working. Changes since are still checked in the simulator and tests first.

---

## Update 74 - 31 December 2026: New Year pictures the right shape on a Puck

Guide: [Party-Puck-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-74/Party-Puck-Guide.pdf)

The owner tried update 72's New Year pictures on the Kids Puck (which
copied them) and they "were skewed". The Kids Puck's chat found why
(its update 45): a Puck's drawing area is 480 pixels across, the
simulator's 466, and the pictures were copied as if every row were 466
long, so each row slid further than the last.

**Fixed**
- **The New Year pictures on a real Puck**: the champagne bottle and cork
  pop, the animations, the still pictures, the gold clock behind the
  countdown and the sparkles are now copied at the Puck's own width, in
  the middle of the screen.
- The Nutcracker Badge stays off the menus (archived in update 71). Its
  stored code had the same fault (it drew nothing on a 480 screen), so
  that is fixed too, in case it is ever brought back.

**Not known yet**
- Checked in the simulator set to the Puck's 480 size, not yet on a Puck.

---

## Update 73 - 31 December 2026: three of Celeste's shows set aside

Guide: [Party-Puck-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-73/Party-Puck-Guide.pdf)

The owner: "Also remove 66 67 and 68 from visualizers" (the numbers in the
light show PDF).

**Changed**
- **Dragon Piggy, Team Celeste and Piggy Badge archived**: off the menus,
  not deleted, like update 71's 25 (`archive/light-shows/` has their
  pictures and how to bring them back). The Dragon Piggy group keeps
  Celeste Letters, Piggy Letters and her four photos. B14 and Molly's
  builds only; TAP and the visualizers build never had them.
- Both guides: page 2 and the menu tables.

---

## Update 72 - 31 December 2026: New Year's Eve, with a champagne pop

Guide: [Party-Puck-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-72/Party-Puck-Guide.pdf)

From the owner: "I want the nye countdown to be easily accessible", "we can
have a more complex nye scene for midnight", "the champagne cork for both"
builds, and pictures from ChatGPT as animation ("multiple images for an
animated gif ... each gif frame can have a bit of living art added"). The
pictures are ChatGPT's, from our prompts (`art/originals/new-year/`).

**New**
- **New Year's Eve on the home menu** on 31 December and 1 January, just
  under the Clock. The rest of the year it stays in Seasonal.
- **The Clock counts down** from noon on the 31st ("3:00:12 to 2027", in
  gold, "tap for the countdown"). A tap opens the home menu with New
  Year's Eve already picked, so two taps get there.
- **New Year at 11:50** (Settings, Crew, on): at 11:50 pm on the 31st
  every Puck opens the countdown by itself, unless it's locked, lost or
  Silent.
- **The champagne pop**: through the last ten seconds a champagne bottle
  shakes harder and harder and its cork eases up; at midnight the cork
  flies off spinning ("POP!"), foam bursts from the mouth and spray flies
  out, then the bottle sinks away under HAPPY NEW YEAR and the year. Both
  builds, TAP too.
- **Midnight show**: then ChatGPT's pictures take turns, about 7 seconds
  each, with the year: animated fireworks, confetti and a toast (16
  frames each, a little brighter and quicker on the beat), and still
  pictures (clinking flutes, a mirror ball, confetti, a gold midnight
  clock, fireworks, balloons, a popping bottle, and on B14 builds a
  glowing potato, for Boise's potato drop) with glints that twinkle on
  the beat and gold sparkles. The midnight kiss is still in the turn.
- The countdown shows ChatGPT's gold clock, dimmed, behind the time.

**Changed**
- The last ten seconds show the number up on the left and the year down
  on the right, either side of the bottle.
- Both guides: page 2, the menu table and the switches table.

**Not known yet**
- Untested on a Puck. The pictures open the first time they're needed
  (the bottle at ten seconds to go, each animation when its turn comes),
  which may pause the screen for a moment. If PSRAM can't be had, the
  update 21 drawings show instead.

---

## Update 71 - 31 December 2026: fewer, better light shows, Games, a new Banana

Guide: [Party-Puck-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-71/Party-Puck-Guide.pdf)

From the owner, after a PDF of every light show: "Don't delete - archive
and set aside with the pdf so we can find later", a list of 29 to remove,
"38, 37, 36, 28, 26, 27 are all interactive games of sorts and can stay but
out of the visualizers and into games", "I REALLY like 65 name one and it
should default to your name that you assign yourself on the webpage", the
keypad is "too sensitive", and the banana "should be a slow peel", then
"just more phallic and suggestive since it's already a banana", rising as
it peels, then "vibrate and explode into confetti", with a smooth tip.

**New**
- **Games** on the home menu: Marble Maze, Tumble, Name Plinko, Liquid
  Light, Firefly Jar and Koi Pond, the toys you tilt, shake or touch.
- **Banana**, redrawn: under a warm spotlight it starts drooped and slowly
  rises, nearly upright, as its peel slides down, with a little boing on
  every kick and the odd coy slip back. Then it stands tall for 16 beats,
  swelling on every kick and vibrating harder and harder, explodes into
  confetti and little hearts, and a fresh one grows in. A whole routine
  is about 60 beats. With no music it keeps going at a slow tempo of its own.

**Changed**
- **25 light shows archived**, off the menus but not deleted: Rose Bloom
  (Molly's), Acid Rings, Orbits, Star Field, Painted Kundalini, Painted
  Disco Ball, Alien Glow, Serpent, The Man, Flip Lighter, Honeybee, Mirror
  Ball, The Burn, Holly, Candle, Ornament, Fireplace, Nutcracker Badge,
  Yule Log Inferno, Candy Cane Hypno, Grinch Heart, Ugly Sweater, Santa's
  Belly, Unwrap Me and Rampage DJ. The code, paintings and previews stay;
  `archive/light-shows/` has the PDF of all 98 shows, a picture of each
  archived one and how to bring any back.
- The visualizers-only build has 15 shows (was 22): the archived ones and
  the three games are out of it.
- **Hello My Name Is** shows the Bluetooth name set on the phone page when
  no name has been typed on the Puck. The name typed on the Puck, or the
  Crew card's "Your name", still comes first.
- On Hello My Name Is and Name Plinko, **hold a finger for a second** to
  open the keypad (a ring fills while you hold). A tap only says "Hold to
  change the name", so the slightest touch no longer opens it.
- The saved "Show in menu" choices start fresh, as the Games group moved
  the groups along.
- Both guides: page 2, the light shows pages, the menu tables and the
  Christmas rave page.

**Not known yet**
- Untested on a Puck. The Banana's confetti is 48 pieces; if it stutters
  on a Puck, fewer would do.
- The phone page's show list still lists the archived shows.

---

## Update 70 - 30 December 2026: off at 3% to keep the time

Guide: [Party-Puck-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-70/Party-Puck-Guide.pdf)

From the owner: "build and push battery protection for party pucks", then
"copy the kids puck battery protection now". Copied from the Kids Puck's
update 43. The Puck's clock has no backup battery of its own, only a tiny
one that lasts seconds, so a Puck that runs completely flat forgets the
time (the clock, birthdays, set times and the New Year countdown are then
wrong until the phone page sets it again).

**New**
- **Off at 3%** (Settings, Battery and power; on to start): when the
  battery stays at 3% or less for 20 seconds and the Puck isn't plugged in,
  it shows a "Charge me!" picture (an empty red battery with a plug sliding
  toward it, a ring of dots running out) for 10 seconds with a double buzz,
  then turns itself off. The little charge left keeps the clock running
  while it's off. Plugging it in during the picture stops it. In every full
  build (B14, Molly's and TAP); the visualizers build has no Settings or
  clock to keep, so it's not there.
- The start screen afterwards says "Last time: turned off by itself
  (battery low, to keep the time)", and the Puck log notes the battery
  level it turned off at.

**Changed**
- The Battery and power page's description lists "off at 3%".
- The simulator's pretend battery can start below 5%
  (`STOPWATCH_BATTERY=2`), to try it.
- The guide's page 2 drops updates 63 and 64 to make room.

**Not known yet**
- How long the clock keeps going on what's left at 3%: probably days, not
  hours, but not measured. A Puck left flat for a long time could still
  lose the time.
- Whether 3% on the Puck's battery reading is really near empty, and
  whether Turn off fully cuts the power on this watch (C-028). Untested on
  a Puck.

---

## Update 69 - 24 December 2026: more room, longer battery, Party night

Guide: [Party-Puck-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-69/Party-Puck-Guide.pdf)

From the owner: "work on queued stuff - everything except gizmoth needs
you pop up" (the ideas list saved the same day).

**New**
- **Party night** (Settings, Crew, first row; off to start): one switch
  for a night out. It turns Silent off and the fall alert, crew messages,
  Buzz for alerts, the battery saver and party mode auto-lock on (the
  auto-lock still needs a lock code to lock). Turning it off puts each one
  back as it was before. Untested on a Puck.
- **Calm screens** (Settings, Battery and power; on to start): the Clock,
  Breathe, Meditate, the Flashlight, If Lost, the Puck log, Holly and
  Candle draw 30 times a second instead of 60 when nothing pops up over
  them and no finger is on the screen, to save battery. Nothing on them
  moves fast enough to show the difference. Off puts them back to 60.
  How much battery it saves is unmeasured.

**Changed**
- **Much more room** (the Kids Puck's update 30 layout, which has worked
  on its pucks): the Puck's 16 MB of storage had two 6.25 MB program areas
  (the second only for updates over the air, never used) and an unused
  3.4 MB file area. Now there is one 13.9 MB program area plus 2 MB kept
  free for later. The B14 build uses 30.4% of it (it was 67.5% of the old
  one). The saved settings, name, Gizmoth and lock code stay where they
  were, so installing with **Erase device** unticked keeps them.
- The guide's page 2 is shorter: a few lines per update.

**Fixed**
- Nothing new; the check of everything (all 430 simulator runs, tests,
  links) found no faults.

---

## Update 68 - 24 December 2026: it's a Puck, and a checks card

Guide: [Party-Puck-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-68/Party-Puck-Guide.pdf)
· TAP's: [TAP-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-68/TAP-Guide.pdf)

The owner, on what was left to take from the Kids Puck: yes to a checks
card and to saying Puck, Gizmoth keeps its grown-up sulking, and the Party
Puck stays a Puck for adults: take only what helps it, not kids' things.

**New**
- **Checking the Puck** card on the phone page: which check to use when
  the Puck restarts or freezes by itself, when a show stutters, when the
  battery runs down fast, or when taps land in the wrong place, and to
  look at Settings, System checks, This Puck has first.

**Changed**
- **It's called a Puck**, as the owner calls it: on the Puck's screens
  (Puck log, This Puck has, Find's PUCK LOST, the Crew and Swarm apps, the
  welcome screen), on the phone page, in the guide and in FRIENDS.md. TAP
  keeps saying watch, on its watches, its phone page and its guide. The
  M5Stack StopWatch is still called a watch where the guide describes the
  hardware.
- The Watch log is the **Puck log** (Watch log in TAP), and the phone
  page's log file is "Party Puck log".
- The phone page's Touch card points to Settings, System checks, Touch
  check.

**Fixed**
- **Keeping your settings when installing**, added the same day: since
  22 December the installers ask whether to erase the Puck instead of
  always wiping it, but nothing said what to pick. Every install page (B14
  friend build and visualizers, Molly's, TAP), the guide and FRIENDS.md now
  say: leave **Erase device** unticked and click **Next**, which keeps the
  settings, name, crew and Gizmoth.
- The install pages, the website's home page and the computer-only notice
  said watch: they say Puck now (TAP's still say watch).
- A safety net for the crew radio, from a check of everything the same
  day: a show added later without its crew number goes out as the Clock,
  never as its own number (which means another show on other Pucks). Every
  show has its number today, so nothing changes on the radio.

---

## Update 67 - 24 December 2026: starts where you left off, a better watch log

Guide: [Party-Puck-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-67/Party-Puck-Guide.pdf)
· TAP's: [TAP-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-67/TAP-Guide.pdf)

The owner asked for "the setting for last screen used on by default", the
crash report brought up to date with the Kids Puck (its update 31),
website included, and anything else worth taking from it. Kids Puck code
is copied, never shared.

**New**
- **Speed check**: the watch keeps the slowest moments since it started
  (a whole frame, the show's drawing, making a Gizmoth sound, the speaker
  and microphone switching on and off): the worst time, the latest and how
  often each went over 50 ms, a visible hitch. It is the Watch log's third
  page (tap to go round: now, last crash, speed) and has its own row,
  Settings, System checks, Speed check. The phone reads it with `speed`.
- **System checks** now has every check in one place: **This watch has**
  (the update number), Watch log, Speed check, Battery, Touch check and
  About.
- **Phone page, Watch log card**: a **Copy** button (for phones where
  Download does nothing: paste it into a message), and Show, Download and
  Copy now read the speed check and the log fresh from the watch first, so
  the file is never out of date. The file has the speed check at the end.
  A watch older than update 65 gets a plain "this watch's update is too
  old" message instead of nothing. TAP's file is named tap-log.

**Changed**
- **Start with: the last app** is now on by default (Settings, Screen,
  Start with). The watch opens on whatever was showing when it was turned
  off. Set it to The Clock to start on the clock as before. After a crash,
  a freeze or a start that stopped part way it starts on the Clock instead,
  so a show that crashed the watch can't do it again at every start.
  Touch check and the Watch log are never started on. The last app is
  saved only when it changes, to spare the flash.

**Fixed**
- **Crash logs with nothing in them** (the Kids Puck's first real crash
  log had an empty trail): the watch log is now kept in two kinds of
  memory that a restart leaves alone, and the next start reads whichever
  survived.
- **Long sounds could take far too long to make**: the watch's sine maths
  slows right down for large angles, which long notes reach; on the Kids
  Puck it set off the watchdog. Gizmoth's and the meditation bell's sounds
  now bring the angle back first. Same sound, quicker.
- Checked against the Kids Puck's other update 31 fix (a background job
  starving the watchdog): ours runs Tumble's job at the app's own priority
  and waits for it every frame, so that freeze can't happen here.

---

## Update 66 - 23 December 2026: the Nutcracker Badge

Guide: [Party-Puck-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-66/Party-Puck-Guide.pdf)
· TAP's: [TAP-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-66/TAP-Guide.pdf)

The owner asked for "a nutcracker badge but make sure it's well rendered and
life like".

**New**
- **Nutcracker Badge** (135, Seasonal, Holiday Lights; TAP: Seasonal
  Lights; Molly's edition too): a wooden nutcracker soldier in a gold badge.
  He is a 3D model (his shako with its star plate and cords, the plume, the
  painted face, a fur beard, moustache and eyebrows, the red coat with gold
  frogging and epaulettes), lit like a studio photo with soft shadows and
  reflections, so the lacquer shines and the beard looks like real fur. The
  model and the script that makes the pictures are in `art/nutcracker/`.
  On the watch:
  - his jaw cracks down on every kick, and now and then by itself in quiet
    music;
  - his painted eyes glance from side to side every few seconds;
  - a glint runs steadily round the gold rim, brighter on the beat, and the
    star on his hat flashes every fourth beat;
  - snow falls behind him, brighter on the beat;
  - a tap makes him chomp and look your way.
  Preview: [previews/holiday/135-nutcracker-badge.gif](previews/holiday/135-nutcracker-badge.gif).
  He takes about 143 KB of flash and, once opened, 1.1 MB of the watch's
  big memory (kept for next time). Untested on a watch: if he stutters,
  tell us.

**Changed**
- The guide's page 2 now starts at update 62 (update 61 is still in this
  changelog).

---

## Update 65 - 22 December 2026: it buzzes for messages and alerts, and keeps a log

Guide: [Party-Puck-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-65/Party-Puck-Guide.pdf)
· TAP's: [TAP-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-65/TAP-Guide.pdf)

The owner said yes to vibration ("use vibration for if you get a message or
alert") and to bringing over the Kids Puck's update 29 fixes. The Kids Puck's
code is copied, never shared. In every full build (B14, Molly's and TAP); the
sleep fix is in the visualizers build too.

**New**
- **Buzz for alerts** (Settings, Sound and beat; on to start, key "fBuzz"):
  the watch's vibration motor buzzes when something pops up. Two buzzes for
  a message, a meet-up or any other pop-up; a long buzz for a crew member's
  fall, the hot potato or someone looking for the crew; three buzzes for a
  timer, a SHOUT from Find or a call for help. Silent stops them, except a
  call for help. Turning it on gives a sample. Holding both top buttons
  gives a long buzz when the watch will sleep on letting go. About 85%
  strength (the Kids Puck's is 60%); untested on a Party Puck.
- **Watch log** (Settings, System checks): what the watch has done since it
  started (apps opened, pop-ups, slow frames, free memory every 20
  seconds), newest first, and with a tap the last crash it saved. After a
  crash or a freeze the start screen says "Saved: Settings, System checks,
  Watch log". It is kept in memory that a crash doesn't wipe, plus the
  chip's own crash report. Preview:
  [previews/totem-os/134-watch-log.gif](previews/totem-os/134-watch-log.gif).
- **Phone page, Watch log card**: Show, Download (a text file to send
  Claude) and Forget the crash. Phone command `log` (`log clear`).
- The magnets' exact Amazon page (from the owner) in the guide, the
  hardware notes and FRIENDS.md: https://www.amazon.com/dp/B093G7WYY9

**Fixed**
- **Sleeping with both top buttons can't get stuck** (from the Kids Puck's
  update 29): the watch waits at most 3 seconds for the buttons to be let go
  before it sleeps, and keeps the buttons' wake pins powered while asleep,
  so a floating pin can't wake it straight away.

**Changed**
- Simulator: `STOPWATCH_CRASH=<text>` pretends the last run crashed;
  `STOPWATCH_BUZZ_LOG=<file>` writes when the motor would be on.

---

## Update 64 - 22 December 2026: Devin's Fun Meter in the visualizers build

Guide: [Party-Puck-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-64/Party-Puck-Guide.pdf)
· TAP's: [TAP-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-64/TAP-Guide.pdf)

The owner asked for Devin Throngard's Fun Meter in the visualizers-only
build as well.

**New**
- **Devin's Fun Meter in the Visualizers only install**, last in the list
  (number 21 there), so every other show keeps its place. Press A once from
  the first show to reach it. It needs about 470 KB more space in that
  build (12.9% to 20.2% of the room for programs).

**Changed**
- Guides and README: the visualizers build lists Devin's Fun Meter.

**Fixed**
- Nothing this time.

---

## Update 63 - 22 December 2026: Devin's Fun Meter, newest dial, with the light shows

Guide: [Party-Puck-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-63/Party-Puck-Guide.pdf)
· TAP's: [TAP-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-63/TAP-Guide.pdf)

The owner's friend Devin Throngard has been refining his analog Fun Meter
and gave permission to pull his latest. In every full build (B14, Molly's
and TAP).

**New**
- **Devin's Fun Meter in Light Shows, Beat Shows** (and so in All Light
  Shows), after Koi Pond. It stays in Party too. It was hard to find among
  the visualizers at the party.

**Changed**
- **Devin's newest dial** (his commit of 18 December, "Straighten Fun
  Meter bezel"): the glass window has straight edges. His meter's code and
  logic were already the latest. The update 55 artwork and preview are kept
  (`art/originals/devin-fun-meter/update-55/`,
  `previews/party-tools/update-55/`).
- New preview: [previews/party-tools/131-devins-fun-meter.gif](previews/party-tools/131-devins-fun-meter.gif).

**Fixed**
- Nothing this time.

---

## Update 62 - 22 December 2026: the holidays get their own folder

Guide: [Party-Puck-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-62/Party-Puck-Guide.pdf)
· TAP's: [TAP-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-62/TAP-Guide.pdf)

Santa Rampage is over, so the owner asked for menus made for any night out,
with the seasonal things kept together out of the way. Nothing was taken
off the watch. In every full build (B14, Molly's and TAP).

**New**
- **Seasonal folder**, at the bottom of the home menu just above Settings:
  **New Year**, **Holiday Lights** (Holly, Candle, Ornament, Fireplace,
  Snowman Globe, the fourteen Rampage light shows, Rampage DJ and Santa
  Strip) and **Santa Rampage** (Rampage, North Pole, Mistletoe,
  Naughty-o-meter, Naughty Dares, Lump of Coal). In TAP: New Year,
  Seasonal Lights and North Pole.
- Menu walk: [previews/totem-os/62-seasonal-folder.gif](previews/totem-os/62-seasonal-folder.gif).

**Changed**
- Home menu: Clock, Light Shows, Crew, Party, Tools, Wellness, Seasonal,
  Settings (For Molly first in Molly's edition).
- **All Light Shows** no longer steps through the Christmas shows.
- Light Shows: Holiday Lights left the folder; DJ Booth is now **N2N and
  the Turntable** (N2N and Turntable; Rampage DJ and Santa Strip moved to
  Holiday Lights).
- Party: New Year moved to Seasonal.
- **Settings, Screen, Show in menu starts fresh**: the groups moved, so
  any group you had hidden shows again. Hide it once more if you like
  (saved under new names: "hideCats7", "hideCatsM4", "hideCatsT3").
- Guides: the four Santa Rampage pages moved to the back, before the
  pictures; the menu tables, the light shows page and At a glance show the
  Seasonal folder. TAP's guide matches.

**Fixed**
- Nothing this time.

---

## Update 61 - 22 December 2026: top buttons to sleep, a built-in touch fix, why it restarted

Guide: [Party-Puck-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-61/Party-Puck-Guide.pdf)
· TAP's: [TAP-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-61/TAP-Guide.pdf)

Items 1 to 3 from the Kids Puck's list for the Party Puck, which the owner
said yes to, copied from the Kids Puck (its updates 13 to 18 and 25). In
every full build (B14, Molly's and TAP); the built-in touch fix and "Last
restart" are in the visualizers build too.

**New**
- **Top buttons to sleep.** Hold both top buttons for 4 seconds and let
  go: the watch goes into its deepest sleep, and a press of either top
  button wakes it (it then starts afresh, with the welcome). So it can be
  put away without reaching the power button. A ring fills round the
  edge while you hold, grey, then orange ("Let go: call for help"), then
  blue ("Let go to sleep"). Never while the watch is locked, in its first
  15 seconds, or before both buttons have been let go once since it
  started (so the press that woke it can't send it back to sleep).
  Before sleeping it turns off the screen, speaker, microphone, motion
  sensor, accessory port and the power chip's green light. How much
  battery the sleep uses is unmeasured; Settings, Turn off and the power
  button are still a true power-off.
- **Top buttons sleep** switch (Settings, Battery and power; on to start,
  saved as "fTopOff"). Off, holding both buttons only asks for help, at 2
  seconds while held, as before.
- **Built-in touch fix.** Every watch starts with a touch correction
  measured on two of the owner's watches (the average of their Touch
  checks), so taps land where you aim before any Touch check is done. A
  watch's own Touch check still replaces it, and "undo" (on the watch or
  the phone page's "Undo the touch fix") goes back to the built-in fix,
  not to none. On the watch only; the simulator's mouse needs no fix.
- **Why it last restarted**, always on the welcome screen ("Last restart:
  power on", "woke from sleep", "crash"...; orange when it was trouble),
  and **how it was turned off** last time ("Last time: turned off by both
  top buttons" or "by Settings"), shown once.
- Simulator: `STOPWATCH_PRESS` takes `AB<seconds>` (for example `AB5.5`)
  for a longer hold of both buttons, `STOPWATCH_RESET=<text>` pretends a
  restart reason, and `STOPWATCH_SETTING_<key>=<n>` a saved setting.

**Changed**
- **Help** (holding A and B) is asked for when you let go between 2 and 4
  seconds, while Top buttons sleep is on (it was the moment 2 seconds
  passed). With the switch off, locked, or in the first 15 seconds, it
  still comes at 2 seconds while held.
- Settings, System checks, **Touch check** says "Built-in fix" or "Own
  fix"; the Touch check's undo says "Back to the built-in fix".
- The welcome screen shows its last four lines (was three).
- Battery and power's description: "Saver, fast charge, sleep, off".
- Guide: page 2 for update 61 (update 57 moved off it), the cover says
  how to sleep, and the help wording, button tables, switch table and
  every-row page now include the 4 second hold.
- Docs: README (buttons, Settings, switch table, Touch check), FRIENDS.md
  and the phone page's Touch card.

**Fixed**
- Guide page 10 ("Using the watch") ran a line past the bottom of the page
  since update 60; its Settings paragraph is shorter now.

---

## Update 60 - 22 December 2026: Settings sorted into pages

Guide: [Party-Puck-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-60/Party-Puck-Guide.pdf)
· TAP's: [TAP-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-60/TAP-Guide.pdf)

The first item from the Kids Puck's list for the Party Puck, which the
owner said yes to: Settings grouped by topic, copied from the Kids Puck's
update 28. In every full build (B14, Molly's and TAP); the visualizers
build has no Settings.

**New**
- **Settings pages.** Settings is now ten rows: **Brightness**, then a page
  for each topic:
  - **Screen**: Theme, Background, Colours (Molly's edition), Clock, Name
    on clock, Start with, Show in menu
  - **Sound and beat**: Beat sensitivity, Deep bass mic, Keep time, Pet
    sounds, Meditation bell (Molly's edition), Ear warnings
  - **Crew**: Silent, Crew sync, Crew messages, Swarm cues, Follow the
    leader, DJ booth, Rampage cues (Seasonal cues in TAP), New Year
    countdown
  - **Safety**: Help button, Fall alert, Lost screen, Lost lock, Party
    mode auto-lock, Water reminder
  - **Battery and power**: Battery, Battery saver, Fast charge, Port
    power, Turn off
  - **Connections**: Bluetooth, Wi-Fi
  - **Gizmoth**: Stage, Fill up, New egg
  - **Extras**: Easter eggs, Flashlight shortcut, Mistletoe, Spicy dares
  - **System checks**: Touch check, About
- Hold A on a page goes back to Settings, on the row you came from.
- A GIF of a walk through every page:
  [previews/totem-os/60-settings-pages.gif](previews/totem-os/60-settings-pages.gif).

**Changed**
- The **Features** page and the separate **Beat** page are gone; their
  rows are on the pages above. Every switch is saved as before and does
  the same thing, the phone commands are unchanged, and a watch updated
  from 59 keeps every setting it had.
- The **Beat** page's "Sensitivity" row is now called **Beat sensitivity**,
  since it shares a page with other sound rows.
- Each page can hold up to 24 rows (the fullest has 8), so new switches
  have room. Molly's Features page had reached 24, the most a list can
  show.
- Both guides: page 2 has update 60 (update 56 moved off it), the cover
  says update 60, and every "Settings, Features" now names the right page.
  The Settings pages are pictured (`guide-source/img/settings.png`,
  `settings-crew.png`, `settings-safety.png`, `settings-sound.png`,
  `settings-power.png`), and "Settings, every row" is listed by page.
- README and the friends' guide (FRIENDS.md): the Settings section lists
  the pages, and each switch says which page it is on.
- Phone page: the DJ booth and cue cards say the switches are in
  Settings, Crew.

**Fixed**
- **Guide: "Settings, every row" ran off the bottom of page 25** (it was
  cut off after "Start with" since before this update). It has a page of
  its own now, so the guide is 35 pages (TAP's 33) and the pages after it
  moved up one.

---

## Update 59 - 22 December 2026: phone answers arrive whole

Guide: [Party-Puck-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-59/Party-Puck-Guide.pdf)
· TAP's: [TAP-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-59/TAP-Guide.pdf)

The owner said yes to bringing over the Kids Puck's phone fix (its update
24). In every full build (B14, Molly's and TAP) and the visualizers build.

**New**
- Nothing this time.

**Changed**
- Answers to the phone page go out in pieces as big as the phone's link
  allows (up to 180 bytes, 20 on the oldest phones), so long answers
  arrive faster.
- Both guides: page 2 has update 59.

**Fixed**
- **Long answers from the watch could go missing on the phone page.**
  Each piece of an answer was put in the Bluetooth characteristic and
  "notified", but the Bluetooth stack sends that kind of notification a
  moment later, reading the characteristic then; by that time the next
  pieces had replaced it, so the phone got a few pieces of the end and
  never a whole line. Each piece now goes out with its own copy, and a
  piece the stack has no room for yet is tried again for up to half a
  second. Found on the Kids Puck, where the owner saw "No answer from the
  watch".

Untested on a real watch: connect the phone page and check the status
and crew cards fill in.

## Install pages - 22 December 2026: they ask before erasing

No new firmware. **Fixed**: every install page (B14 friend build, TAP,
Molly's, visualizers, and the Kids Puck) erased the watch on every install,
because the install list said `new_install_prompt_erase: false`, which in
ESP Web Tools means "erase without asking". Now they show an **Erase device**
tick box; leave it unticked to keep the watch's settings, crew name, pet and
saved results.

## Update 58 - 19 December 2026: Fast charge

Guide: [Party-Puck-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-58/Party-Puck-Guide.pdf)
· TAP's: [TAP-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-58/TAP-Guide.pdf)

The owner asked about charging faster, and whether it would hurt the
watches. In every full build (B14, Molly's and TAP); the visualizers build
has no Settings and charges as before.

**New**
- **Fast charge**, in Settings, Features, **off unless you turn it on**.
  On, the watch charges at 425 mA instead of the normal 185 mA (both are
  M5Stack's own settings for this watch), so a top-up takes about half as
  long. To go easy on the battery:
  - it only charges fast while plugged in and under 80%, then goes back
    to the normal rate for the last stretch;
  - it waits 10 seconds before believing the charging signal, which
    flickers on some watches;
  - the screen dims to 40% at most while it fast charges, to keep the
    watch cool (the Flashlight still goes to full);
  - a restart or turning the watch off always puts it back to normal.
  Settings, Battery says "fast charging" while it is.
  Best for a quick top-up before going out; leave it off for everyday
  charging, which is gentlest on the battery.

**Changed**
- The simulator can start its pretend battery at any level
  (`STOPWATCH_BATTERY=<percent>`), to try Fast charge.
- Both guides: page 2 and the Features table.

**Fixed**
- Nothing this time.

Untested on a real watch: feel the back near the end of a fast charge. If
it gets too hot to hold comfortably, turn Fast charge off.

Built on Justin Belcher's Stopwatch firmware (MIT).

---

## Update 57 - 19 December 2026: Turntable, and the DJ steers every show

Guide: [Party-Puck-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-57/Party-Puck-Guide.pdf)
· TAP's: [TAP-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-57/TAP-Guide.pdf)

The owner asked for the DJ to be able to steer Celeste's piggy shows and
other fun ones too, and for a spinning turntable show that makes it clear
it's a DJ setup.

**New**
- **Turntable** (133), a light show: a DJ deck seen from above, spinning at
  a steady 33 1/3. Three scenes the DJ can pick, or that change by
  themselves every 32 beats:
  - a black record whose played grooves glow with the music, while the
    needle slowly creeps inward;
  - a see-through coloured record with rings for the bass, mids and highs;
  - a CDJ-style jog wheel: a ring of lights, the tempo in BPM, DECK 1,
    PLAY and CUE.
  The tone arm, strobe dots, pitch fader, START and 33/45 buttons, and a
  "DJ" label that turns with the record ("TAP RECORDS" on TAP watches).
  Kicks flash the grooves and send rings out. In Light Shows, DJ Booth
  (second, after N2N) and in Just for Fun (TAP too).
- **The DJ steers every show.** DROP, Strobe, Breakdown and the colour
  buttons on the phone page's DJ Booth card now work over any show, not
  only the DJ shows: DROP is a white flash with rings, Strobe a three
  second strobe, Breakdown dims the show until the next command, and a
  colour puts a fading ring of it round the edge. Scenes still only change
  the DJ shows (N2N, Turntable, Rampage DJ, Santa Strip). Off with the
  same switch as the rest of the DJ booth (Settings, Features, DJ booth).
- **More shows on the DJ Booth card**, in three rows: the DJ shows,
  Celeste's piggy shows (Dragon Piggy, Piggy Badge, Team Celeste, her four
  pictures and the two letterings), and party picks (Snow Globe Rave, Ho
  Ho Ho's, Disco Ornament, Light Strand, Leg Lamp, Dick in a Box, Gate
  B14, Mirror Ball, Warp Tunnel, Beat Fireworks, Laser Fan, Liquid Light,
  Hello My Name Is, Devin's Fun Meter).
- **A little picture of each show on the DJ Booth buttons**, so the DJ
  can tell them apart at a glance in the dark. All 27 come in one small
  picture (65 KB) that the phone page keeps for use with no signal.

**Changed**
- DJ Booth group: N2N, Turntable, Rampage DJ, Santa Strip.
- TAP's Just for Fun gains Turntable.
- Crew radio: Turntable goes out as Disco Ball (2), the other show that
  spins.
- Both guides: page 2, the DJ booth page and the menu tables.

**Fixed**
- Nothing this time.

Built on Justin Belcher's Stopwatch firmware (MIT).

---

## Update 56 - 19 December 2026: your name on the clock, easier taps, ear guard at 98

Guide: [Party-Puck-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-56/Party-Puck-Guide.pdf)
· TAP's: [TAP-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-56/TAP-Guide.pdf)

Three things the owner asked for after trying the watches. In every full
build (B14, Molly's and TAP). The visualizers build only gets the steadier
touch (it has no clock or Settings).

**New**
- **Your watch's name on the clock**, just under the battery, so it's easy
  to see whose watch is whose: "Puck Justin", "Puck Molly", or "TAP ..." on
  TAP watches. It is the watch's Bluetooth name, the one the phone page
  lists. A watch with no name set yet shows a short code ("Puck 3F7A"):
  type a name on the watch or set one on the phone page's Bluetooth name
  card. Settings, Features, **Name on clock** turns it off.
- **Touch check** in Settings (from the Kids Puck's update 6): tap five
  dots as they appear (middle, top, right, bottom, left). The watch works
  out how far off its touch is, fixes it, and says which dot was furthest
  off ("bottom was 25 px off"). Then four bubbles where Gizmoth's buttons
  are let you try it, with **again** and **undo**. The fix is saved.
- **Undo the touch fix** on the phone page (a new Touch box), in case the
  fix ever makes things worse (phone command `touchreset`).

**Changed**
- **Taps are more forgiving everywhere**, the bottom edge most of all (from
  the Kids Puck):
  - a press stays one press when the touch screen loses the finger for a
    moment;
  - a finger that wobbles or slides a little (up to about 48 pixels, was
    24) still taps, and the point stays where it landed;
  - a long press counts as a tap, except in apps where holding does
    something (Timers, Tally, Bounce Sesh, Naughty Dares and Gizmoth);
  - the menus don't take a small slide for a scroll (20 pixels, was 10).
- **Gizmoth's care buttons are easier to hit**: off the pet a tap counts
  for a button from further away (about a third of the radius, was a
  quarter), and a slow press on a button now presses it. Holding a finger
  on the empty space round Gizmoth is still the camera flash.
- **Ear Guard reads 98 by default** (was 120, a guess): the owner found 98
  matched a sound-meter app on their phone, on a real watch. The phone
  page's ear guard box starts at 98 too.
- **Ear warnings can be turned on in Settings, Features** without the phone
  page first. They still start off.
- Crew radio: the Touch check goes out as the Clock (36).
- Both guides: page 2, the ear guard steps and Settings.

**Fixed**
- Taps near the bottom of the screen (Gizmoth's buttons) were hard to land
  on the watches. The exact cause isn't measured yet; the Touch check will
  show how far off each watch is.

Built on Justin Belcher's Stopwatch firmware (MIT).

---

## Update 55 - 18 December 2026: Devin's Fun Meter

Guide: [Party-Puck-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-55/Party-Puck-Guide.pdf)
· TAP's: [TAP-Guide.pdf](https://github.com/jwinco/Noodling/releases/download/update-55/TAP-Guide.pdf)

Our friend Devin Throngard's Fun Meter, from his PartyPack branch of
Justin's Stopwatch (github.com/deeveaux/Stopwatch), brought in as he wrote
it at the owner's request. In every full build (B14, Molly's and TAP); the
visualizers build is unchanged.

**New**
- **Devin's Fun Meter** (131, Party, next to our Fun Meter): an old-style
  dial that measures the fun around you, 0 to 100. LAUGH lights for bursts
  of laughter, BEAT for a steady beat and MOVE for dancing in a steady
  rhythm; dancing in time with the music scores extra. Tap the dial to
  switch between the best 3-second average, live, and the all-time peak.
  It listens on the watch only and records nothing. Devin's 20 tests come
  with it.
- Simulator: hold **D** to dance (a steady bounce, Devin's key), or
  `STOPWATCH_DANCE=<from>-<to>` for previews.

**Changed**
- The watch now hands patterns every 16 ms slice of microphone sound as it
  arrives (Devin's change), so his meter catches short sounds like laughs.
  Other patterns see the sound exactly as before.
- Crew radio: Devin's Fun Meter goes out as our Fun Meter (43).
- Flash use is up about 7% (to 64.8%): the dial is a full-size picture.
- Both guides: page 2, the Party lists and the at-a-glance table.

**Fixed**
- The TAP guide's page 2 ran past the bottom of the page (since update
  54); its pictures are smaller now.

Built on Justin Belcher's Stopwatch firmware (MIT). Devin's Fun Meter by
Devin Throngard.

---

## Update 54 - 17 December 2026: DJ booth, N2N, Rampage DJ, Santa Strip, Hello My Name Is, Radiance, faster shows

Guide: [Party-Puck-Guide-update-54.pdf](https://github.com/jwinco/Noodling/releases/download/update-54/Party-Puck-Guide.pdf)
· TAP's: [TAP-Guide-update-54.pdf](https://github.com/jwinco/Noodling/releases/download/update-54/TAP-Guide.pdf)

For the Hot Santa Rave: a DJ booth so the DJ (N2N is headlining) can steer
every Puck from a phone, three shows made for it, a name tag sticker, and
a show just for Molly. Speed fixes for the shows that were slow to start.

**New**
- **DJ booth** (B14 and Molly's builds, not TAP): a new DJ Booth card on
  the phone page. One tap puts every crew Puck in range on the same show
  (N2N, Rampage DJ, Santa Strip, Hello My Name Is, or Celeste's piggy
  shows), and live controls steer the DJ shows: six scenes, eight colours,
  DROP, Strobe and Breakdown. Two new crew cues carry it (Show 13 and DJ
  14; phone commands `swarm show <number>` and `swarm dj <number>`). A
  Puck ignores them if its new **DJ booth** switch (Settings, Features,
  on to start) is off, or in lost mode.
- **N2N** (126, new DJ Booth group): made for N2N's headline set. Four
  scenes that change every 32 beats: his name in neon tubes over a
  heartbeat trace that follows the kicks, a beating heart with "DANCE
  THERAPY" (his label's name), a striped retro sunset with neon palms, and
  a tunnel of neon frames. Original lettering, not his logo.
- **Rampage DJ** (127, DJ Booth): six Santa Rampage scenes, every 16
  beats: the sleigh across the moon, HO HO HO, a candy cane spiral, a
  snowstorm, presents, and SANTA RAMPAGE in lights.
- **Santa Strip** (128, DJ Booth): Santa at a pole losing a piece every
  two bars (hat, coat, trousers) down to heart boxers and stripy socks,
  then a NAUGHTY bar and a HO HO HOT finale. Goofy, nothing shown.
- **Hello My Name Is** (129, Just for Fun, every full build including
  TAP): your name on a name tag sticker that hops on the kick, with
  doodles, an underline scribble and glitter. Tap it to type your name.
- **Radiance** (130, For Molly, her edition only): an oval of grooves
  that gather to a glowing centre, with light flowing inward on every
  kick and the centre blooming when it arrives. Gold, rose and teal.

**Changed**
- **Faster**: Candle now paints its wax once and reuses it, Holly paints
  its leaves in 2 x 2 squares, and the painted shows (Ornament, Fireplace,
  Gallery, Celeste's pictures and the rest) skip maths they don't need
  when they open, with a quicker angle sum. Same look.
- Crew radio: N2N, Rampage DJ, Santa Strip, Hello My Name Is and Radiance
  go out as 14, 76, 76, 12 and 22.
- Show in menu: the new DJ Booth group moved the saved hidden groups, so
  they reset once ("hideCats6", Molly's "hideCatsM3"; TAP unchanged).
- The North Pole app's buttons stop at the Rampage cues, so the new DJ
  cues don't show up there.
- Both guides: page 2, the menu table, Just for Fun, the phone page and
  the Features table.
- **Downloads move to the Releases page** (Justin's suggestion): the
  guides (PDF) and the Windows simulators are no longer saved in the
  project. GitHub makes them on every update and posts them on the
  project's Releases page (github.com/jwinco/Noodling/releases), one
  release per update with its changelog. Every older guide copy is on the
  "guide-history" release. A PDF or zip is a whole new copy each time,
  and git keeps every one for good (the zips alone took about 3.9 GB);
  text files like this changelog and the guide's source store only the
  changed lines, and their history can be read line by line.

**Fixed**
- Candle, Holly and the painted shows took several seconds to start and
  ignored the buttons meanwhile (the owner's report). Untested on a watch.
- The installer pages' build box said update 51 since update 52 (the
  update number GitHub reads hadn't been bumped).

Built on Justin Belcher's Stopwatch firmware (MIT).

---

## Update 53 - 17 December 2026: Liquid Light, Firefly Jar, Koi Pond, battery timer

Guide: [Party-Puck-Guide-update-53.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-53.pdf)
· TAP's: [TAP-Guide-update-53.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/TAP-Guide-update-53.pdf)

What the owner picked from the research file's review. In every full build
(B14, Molly's and TAP); the visualizers build is unchanged.

**New**
- **Liquid Light** (123, Beat Shows): glowing liquid that stays level as
  the watch tilts, lags behind a quick turn and sloshes back, with waves
  across it. Each kick throws up a wave, a burst of bubbles and a brighter
  glow; colours step every eight beats; a shake splashes it.
- **Firefly Jar** (124, Beat Shows): fireflies in a glass jar that wander
  and twinkle on their own, then fall into step with the music until the
  whole jar flashes on every other kick. A shake scatters them and knocks
  them out of step. New colour every 16 kicks.
- **Koi Pond** (125, Beat Shows): four koi circling under lily pads at a
  steady pace. Each kick drops a ripple and flicks their tails; touch the
  water and they come to your finger.
- **Battery timer** (Settings, Battery): how long since the watch came off
  the charger ("2h 40m off charger"), and while charging how long the last
  full run lasted. It carries on across a restart if the clock is set.
- **Port power** (Settings, Features, off to start): powers the accessory
  (Grove) port for an add-on.

**Changed**
- The watch switches the accessory port's 5 V off at start to save
  battery; nothing used it. M5Stack's circuit diagram shows that power
  feeds only the port (the speaker runs from the battery), so sound is not
  affected. Untested on a real watch.
- Settings refreshes its Battery row every 5 seconds while open.
- Crew radio: Liquid Light goes out as Plasma, Firefly Jar as Fireflies,
  Koi Pond as Star Field.
- Both guides: page 2, the light shows list, the Features table, Settings
  and the battery tips.

**Fixed**
- Nothing broken this time.

Built on Justin Belcher's Stopwatch firmware (MIT).

---

## Update 52 - 16 December 2026: simpler menus

Guide: [Party-Puck-Guide-update-52.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-52.pdf)
· TAP's: [TAP-Guide-update-52.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/TAP-Guide-update-52.pdf)

The owner found the menus on every adult Puck annoying: light shows spread
over too many groups and Settings not at the end. The home menu is now
short, the light shows live in one folder, and similar groups are merged.
Same in the B14 friend build, Molly's edition and TAP.

**New**
- **Light Shows folder** on the home menu. Inside: All Light Shows, Beat
  Shows, Living Art, Holiday Lights (TAP: Seasonal Lights), Just for Fun
  and Dragon Piggy (not in TAP).
- **All Light Shows**: every light show in one long list, so B and A just
  scroll through them all. Groups hidden in Show in menu are left out of
  it too. In Molly's edition her shows come first.
- A "menu N, row N" line in the USB log each time a menu opens, for
  checking menus.

**Changed**
- Groups merged: Beat Shows now includes Justin's originals (0 to 8);
  Living Art includes the Gallery pieces; Holiday and Naughty Lights are
  one group, Holiday Lights; Swarm joined Crew; Party Games and Festival are
  one group, Party; Utilities is now Tools and has Boise Arrivals; Gate
  B14 is in Just for Fun. The Boise group is gone.
- Home menu (B14 friend build): Clock, Light Shows, Crew, Party, Santa
  Rampage, Tools, Wellness, Settings. Molly's edition has For Molly first.
  TAP has its Seasonal apps group in place of Santa Rampage.
- **Settings is always the last row**, and lists no longer wrap round from
  the top to the bottom.
- Holding A goes back one level: from a show to its group, from a group
  to the Light Shows folder, then to home.
- Show in menu lists every group and says which are inside Light Shows.
  Everyone's hidden groups are reset to all shown, because the groups
  changed (saved as "hideCats5", "hideCatsM2" and "hideCatsT2").
- The guides (both) describe the new menus, with new pictures; the old
  pictures are kept in guide-source/img/versions/.

**Fixed**
- "Settings isn't the last row": pressing A at the top of the home menu
  wrapped round to Settings at the bottom. Lists stop at the ends now.

Also brought in: update 51 (Molly's Meditate), made in another chat on
branch claude/intelligent-newton-boxz50, merged into main here.

Built on Justin Belcher's Stopwatch firmware (MIT).

---

## Update 51 - 16 December 2026: Molly's own Meditate

Guide: [Party-Puck-Guide-update-51.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-51.pdf)
· TAP's: [TAP-Guide-update-51.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/TAP-Guide-update-51.pdf)

The Meditate that was planned for Molly since update 45. It is in Molly's
edition only; the B14 friend build and TAP keep the original Meditate.

**New**
- **Molly's Meditate** (app 38 in her edition, Wellness): tap the left or
  right to choose from 1 to 60 minutes (every minute up to 10, then every
  5; it remembers the last length), the middle to begin.
- **Living art that glows 60 times a minute** while she sits: her chosen
  Background painting (the Moon if she picked a plain colour), calm, with
  a soft breath of light every second. A ring round the edge shows the
  time left, lit teal to lilac, and fades as the time goes.
- **A prompt on screen**: after the first few seconds a gentle line fades
  in at the bottom, a new one every 45 seconds ("Breathe in light", "Feel
  the earth hold you", "Open like a lotus", "Moonlight on still water", 13
  in all).
- **Tap to pause, hold to finish**: a tap pauses and another goes on;
  holding a finger down for 2 seconds (a gold ring fills as you hold)
  finishes early and still records the time sat.
- **A singing bowl**: a soft bell at the start and a full one at the end,
  made from four slowly beating tones (no recordings). Hear them in
  `previews/sounds/meditate/`. A new **Meditation bell** switch in
  Settings, Features (her edition) turns them off; Silent stops them too.
- **The end**: the ring swells with light and settles, a lotus opens over
  the painting, and it says Namaste with how long she sat.
- **Streak and minutes**: sittings of 30 seconds or more are saved: days in
  a row, her best run, and minutes in all, shown on the choosing screen
  ("3 days in a row", "145 min in all") and at the end. A day missed
  starts the streak again. With the watch's date unknown, minutes still
  count but the streak waits. Tested in `fx/meditation.h`.
- **The timer keeps going** if she leaves for the menus mid-sitting and
  comes back.

**Changed**
- The welcome screen says Update 51.

**Fixed**
- Nothing this time.

---

## Update 50 - 12 December 2026: Gizmoth's big buttons, Bluetooth names, Turn off

Guide: [Party-Puck-Guide-update-50.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-50.pdf)
· TAP's: [TAP-Guide-update-50.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/TAP-Guide-update-50.pdf)

The owner asked what from the Kids Puck's moth (kids-puck/, its updates 3
and 4) was worth bringing to the grown-up Gizmoth ("bigger touch areas and
stuff like that ... since the screen is just so small"), and for a way to
tell several watches apart on Bluetooth. Their watches also kept blinking
green with the screen off until the battery died: that is download mode,
from holding the power button. Molly's Meditate moves to update 51.

**New**
- **Gizmoth's care buttons are always there**: four round picture buttons
  in an arc round the bottom, each its own colour: a burrito (feed), a
  water drop, a beach ball (play), a moon on the night (sleep), or a sun to
  wake it. A ring round each shows how full that need is (in place of the
  thin meters round the top); a button that's needed bounces and its ring
  flashes. After midnight the feed button turns red with "?!".
- **Easier to hit**: a tap counts for a button anywhere within a quarter of
  the screen's radius of it, the button grows a little when pressed, and a
  tap anywhere else pets it.
- **You see it cared for**: its snack (from its 15 party snacks, now each
  drawn: burrito, Clif bar, bacon, sequin, pickle, cold ramen, glow stick,
  grilled cheese, electrolyte tab, playa dust, pierogi, lost earring,
  frozen grape, jerky, mystery gummy) flies up from the button and is
  eaten in three bites with crumbs flying, with the munch on the first
  bite; the glass of water slides up, tips to its mouth and drains with a
  slurp; when full it shakes the food or glass "no"; a beach ball bounces
  on its head for 3 seconds when you play; a patchwork quilt, moon and
  stars at bedtime; the sun comes up when it wakes; three hearts float up
  when you pet it, however new you are. Fed after midnight it still turns
  gremlin, and eats the snack in one go. The props are painted per pixel
  (`src/patterns/GizmothProps.*`, from the Kids Puck's `DustyProps`, with
  our own snacks).
- **Settings, Gizmoth**: its stage (tap for the next: egg, Grub, Dust Moth,
  Elder, back to Grub), Fill up (all needs full, not sulking) and New egg
  (tap twice). For after a wipe, or to skip ahead.
- **Bluetooth names**: each watch advertises as `Puck` (TAP: `TAP`) and
  either the name chosen on the phone page, the name typed on the watch if
  it isn't the default, or a code from its radio address, like
  `Puck 3F7A`, so no two are alike. `fx/btname.h` (tested). The phone
  remote has a **Bluetooth name** card (up to 16 letters, or Use the
  default) that renames it at once, no restart (`btname <text>`, saved as
  "btName"); `platform::phoneRename`. Phones may cache the old name until
  their Bluetooth is turned off and on; the card says so. Settings,
  Bluetooth shows the name. The status line sends `btname` and `bt`.
- **Settings, Turn off** (tap twice): `platform::powerOff`, M5Unified's
  power off, then the deepest sleep if the watch is still on (a press of
  the power button starts it again). Not yet tried on a watch.
- **How to turn it off**, on the cover of both guides and every install
  page: double-click the power button; holding it puts the watch in
  download mode (blinking green light) and the battery keeps draining.

**Changed**
- Gizmoth is bigger (0.35 of the screen's radius, was 0.3) and sits higher,
  above the buttons. What it says moved up to the top edge; its stage and
  bond show there just after a touch when it has nothing to say.
- Phone remote: the connect note says the watch shows as Puck and its own
  code or name.

**Fixed**
- Playing stops when another button is pressed: the ball goes away (the
  Kids Puck's fix for its song, brought over).
- Watches all showed as "Puck Name" on Bluetooth until a name was typed,
  and a new name only showed after a restart.

---

## Update 49 - 11 December 2026: TAP's Seasonal group and guide

Guide: [Party-Puck-Guide-update-49.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-49.pdf)
· TAP's: [TAP-Guide-update-49.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/TAP-Guide-update-49.pdf)

The owner: "We can remove the rampage heading and anything rampage and
just have a seasonal section for tap. That way you can use all the
seasonal work you did for rampage for tap." Molly's Meditate moves to
update 50.

**New**
- **TAP: one Seasonal group**, first in its menu, in place of Holiday and
  Naughty Lights: North Pole, Mistletoe, Naughty-o-meter, Naughty Dares
  and Lump of Coal (back in TAP), Holly, Candle, Ornament, Fireplace,
  Snowman Globe and the fourteen Christmas light shows. 24 rows, a full
  menu. The Rampage route app (Boise's bar crawl) stays out.
- **The TAP guide** (`TAP-Guide.pdf`): the friends' guide in TAP's words
  and pictures (its home menu, its 14:14 sign, its phone remote), without
  Boise, B14, Rampage or Celeste. Made by `guide-source/tap-guide.js`,
  which stops if a page it changes has moved and lists any word TAP
  shouldn't have.
- **Every web page links its guide**: the B14 installer, Molly's page and
  the phone remote link the Party Puck guide; the TAP page, its build box
  and `phone/?tap` link the TAP guide. The website's build copies both
  PDFs to `/guide/`.

- **Phone notices on the web pages** (added the same day, website only,
  after the owner opened an install page on their phone and saw no
  buttons): on a phone, tablet, Safari or Firefox, the B14, TAP and
  Molly install pages show a big "Install from a computer" box in place
  of the install buttons (Chrome or Edge on a computer, USB-C), with a
  button to copy or send the link and links to the phone remote and the
  guide (`web/desktop-only.js`). The phone remote shows "Open this in
  Bluefy" on an iPhone or iPad (Safari has no Bluetooth), or "Open this
  in Chrome or Edge" elsewhere, with a Copy this link button. Computers
  in Chrome or Edge see the pages as before.

**Changed**
- In TAP, "Rampage cues" is **Seasonal cues** (Features, the North Pole
  app), the North Pole app says "watches", and Spell it out's words are
  HOHOHO, POP, NAUGHTY, SANTA, XMAS, SLEIGH, CHEERS and TAP.
- `phone/?tap` shows the North Pole Control card again, in TAP's words,
  with TAP's spell words and no Rampage button.
- `guide-source/phone.js` takes `tap` to photograph the TAP remote.

**Fixed**
- At 14:14 the clock's sign (GATE B14, or TAP) no longer runs into the
  "tap for apps" hint for the first seconds.
- The website's build step that adds the guides and build details (new in
  update 45) ran in the firmware folder and couldn't find the PDFs, so the
  site didn't publish; it runs from the top of the project now.

---

## Update 48 - 11 December 2026: TAP is all TAP

Guide: [Party-Puck-Guide-update-48.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-48.pdf)

The owner: "Tap build shouldnt have Celeste, piggy, Boise or b14 stuff.
Make startup and branding all tap." TAP stands for Team Ass Pop (a
champagne cork popped at someone), so a popping champagne bottle, and
"just capital TAP for the name". Molly's Meditate moves to update 49.

**New**
- **TAP's own startup**: a champagne bottle trembles, its cork pops with
  a "POP!" burst, foam sprays out and bubbles rise round the edge, over a
  big gold **TAP** and the update number.
- **TAP's installer page** (`web/tap/`) is all TAP: a champagne bottle
  logo, gold on black, "Install TAP", when the firmware was built, and no
  Party Puck guide or change list.
- **The phone remote as TAP**: `phone/?tap` (linked from TAP's page) says
  "TAP remote" and hides the North Pole Control and Boise flight cards.

**Changed**
- The TAP build leaves out the Boise group (Boise Arrivals, Gate B14),
  the Santa Rampage group (Boise's bar crawl: Rampage, North Pole,
  Mistletoe, Naughty-o-meter, Naughty Dares, Lump of Coal) and the Dragon
  Piggy group (Celeste). Their numbers hold similar shows, so the crew
  radio still lines up.
- TAP's branding: the home menu is called TAP, About says "TAP, on
  Justin's Stopwatch", the watch calls itself a "watch" instead of a Puck
  (on screen and in phone alerts), its Bluetooth name is "TAP" and the
  wearer's name, and its crew code starts as TAP, so TAP watches are a
  crew of their own.
- TAP's clock: the 14:14 sign says TAP, "pop o'clock", and the "Gate B14
  awaits" fortune is "Pop the cork". The Snow Globe Rave base says TAP,
  not BOISE.
- TAP's page no longer offers the visualizers build (its welcome and its
  Gate B14 show are Boise's).
- The B14 friend build and Molly's edition are unchanged.
- Storage: B14 friend build 26.0% RAM (85,196 bytes), 56.2% flash
  (3,680,207 bytes); TAP 25.9% (84,924 bytes) and 48.7% (3,194,603 bytes),
  smaller now it leaves Celeste, Boise and Santa Rampage out; visualizers
  12.0% / 12.6%; Molly's edition 29.3% / 58.9%. 401 of 401 tests passed.

**Fixed**
- Nothing broken was fixed in this update.

---

## Update 47 - 11 December 2026: Celeste's badges and name signs, sharper photos

Guide: [Party-Puck-Guide-update-47.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-47.pdf)

The owner found Celeste's photos "a little grainy" and asked to fix them,
and sent ChatGPT's new pictures (branch `puck-art-handoff-2026-12-11`):
round crops of the four photos, Team Celeste and Dragon Piggy designs, and
lettering in two styles (the owner chose title case). Molly's Meditate
moves to update 48.

**New**
- In the Dragon Piggy group, all living art on the beat:
  - **Team Celeste** (114): ChatGPT's badge, a glowing orb with a star and
    a moon, swinging gently, light sweeping round it, stars twinkling.
  - **Piggy Badge** (116): ChatGPT's little red dragon piggy over "dragon
    piggy"; light rises through it on the kick and embers float up.
  - **Celeste Letters** (121): "Team Celeste" in cyan to lilac letters
    that pop on each kick.
  - **Piggy Letters** (122): "Dragon Piggy" in fire-coloured letters that
    waver like heat, embers rising.
  - The group's order: Dragon Piggy, Team Celeste, Piggy Badge, the two
    signs, then the four photos.
- `ArtRecipe::sharp`: a living art show can draw every pixel instead of 2 x
  2 squares. All eight of Celeste's pieces use it.
- `ArtRecipe::calmSkin`: skin tones stay out of the beat's brightest flash,
  so faces keep their colour while the light round them flashes. Celeste's
  photos use it.
- `tools/record-gif.sh` has a photo mode (`STOPWATCH_GIF_PHOTO=1`: 360
  pixels, 256 colours instead of 240 and 48), used for Celeste's previews.

**Changed**
- Celeste's four photos (117 to 120) now use ChatGPT's round crops with
  a soft faded edge. They are smaller, so 4 more pictures cost about 30 KB
  more than before in all. Update 45's crops and previews are kept
  (`art/updated/celeste/update-45-claude-crops/`, `previews/celeste/update-45/`).
- ChatGPT's delivery is kept as received in
  `art/originals/celeste/chatgpt-2026-12-11/`.
- Crew radio: 114 and 121 go out as Beat Fireworks, 116 and 122 as Banana.
- The guide's page 2 shows all nine Dragon Piggy shows.
- Storage: B14 friend build 26.0% RAM (85,196 bytes), 56.2% flash
  (3,680,223 bytes); TAP the same; visualizers 12.0% / 12.6% (unchanged);
  Molly's edition 29.3% / 58.9%. 401 of 401 tests passed.

**Fixed**
- Grainy photos: they were drawn at half detail (2 x 2 squares) and the
  previews had only 48 colours at half size; faces also flashed white on
  the beat. All three are fixed as above. A side-by-side is in
  `previews/comparisons/fight-for-love-grain-update-46.png`.

---

## Update 46 - 11 December 2026: the two badges come out for now

Guide: [Party-Puck-Guide-update-46.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-46.pdf)

The owner: "You can remove the dance commander and team Celeste ones - I'll
have to have gpt do better images for you to work with." Molly's Meditate
moves to update 47.

**New**
- Nothing new.

**Changed**
- **Team Celeste** (114) and **Dance Commander** (116) are out of the
  Dragon Piggy group and out of the code, with the dance ranks
  (`fx/badge.h`) and their 5 tests. They're in git (commit d808738) if
  wanted, and their previews are kept in `previews/celeste/removed-update-46/`.
  The group is now Dragon Piggy, Laser Piggy, Fight For Love, Laser Halo
  and Shades Duo.
- Numbers 114 and 116 now hold Dragon Piggy and Laser Piggy, so 117 to
  120 keep their numbers; on the crew radio they go out as Banana and
  Disco Ball.
- `art/originals/celeste/README.md` asks for the badge pictures.
- The guide's page 2 and its Dragon Piggy picture match.
- Storage: B14 friend build 26.0% RAM (85,132 bytes), 55.7% flash
  (3,649,243 bytes); TAP the same; visualizers 12.0% / 12.6% (unchanged);
  Molly's edition 29.3% / 58.4%. 401 of 401 tests passed (5 fewer: the
  rank tests went with Dance Commander).

**Fixed**
- Nothing broken was fixed in this update.

---

## Update 45 - 11 December 2026: Dragon Piggy, and the installer pages say what they hold

Guide: [Party-Puck-Guide-update-45.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-45.pdf)

The owner asked for a "dragon piggy" badge series for their friend Celeste,
build details and the guide on every installer page, the full build to be
called the B14 friend build, and a copy of it for other folks: the TAP
friend build. Molly's Meditate moves to update 46.

**New**
- **Dragon Piggy**, a menu group for Celeste, in every full build (B14, TAP
  and Molly's), last in the menu so saved choices stay put:
  - **Dragon Piggy** (115): a pink piglet with horns, bat wings that flap
    steadily and a wagging spiky tail; she hops on each kick and snorts
    fire, a big burst every fourth beat, the fire's colour changing every
    16 beats; she blinks and looks about; embers drift in quiet music.
  - **Team Celeste** (114): a round embroidered patch, a gold star that
    swells on the beat with rays bursting behind it, a celeste-blue ribbon
    reading CELESTE, stitches chasing round the rim and jumping on the kick.
  - **Dance Commander** (116): a medal on a striped ribbon, swinging gently;
    a glint runs round its points on each kick, and every 16 beats you are
    promoted (Cadet, Corporal, Sergeant, Lieutenant, Captain, Major,
    Colonel, General, Dance Commander), with stars, chevrons and confetti.
    The ranks are `fx/badge.h`, with 5 new tests.
  - Four of Celeste's pictures from the owner as living art, on the beat:
    **Laser Piggy** (117, a purple dragon pig with rainbow lasers, swaying
    from the disco ball), **Fight For Love** (118, Celeste dancing in
    golden light that ripples out on the kick), **Laser Halo** (119,
    Celeste in shades under a laser halo) and **Shades Duo** (120, Celeste
    and a friend on a burst of rays, light sweeping round). Each is
    squared on black with soft edges (`art/updated/celeste/`); the two
    brightest are drawn at 78% so the beat swell doesn't white them out.
    About 430 KB of flash.
  - On the crew radio they go out as Beat Fireworks, Banana and Laser Fan,
    and the pictures as Disco Ball, Mandala, Laser Fan and Warp Tunnel.
- `art/originals/celeste/` holds Celeste's pictures as received, with how
  to add more.
- **The TAP friend build** (`stopwatch-tap`, `sim-tap`, `TOTEM_TAP`): a copy
  of the B14 friend build under its own name, with its own installer page,
  `web/tap/` (/tap/ on the friends' website). CI builds it and writes
  `manifest-tap.json`.
- **Every installer page** (B14, TAP, Molly's) links the latest guide and
  shows when its firmware was built (in your own time), the update number,
  the version (commit), and the last six updates, with links to the full
  change history and older guides. The website's build copies the guide in
  and writes `build-info.json`; `web/build-info.js` shows it.

**Changed**
- The full build is now called the **B14 friend build**: on the welcome
  ("B14 friend build - Update 45"), in About, on its installer page, in
  the README, the guide, FRIENDS.md and the Windows simulator's read-me.
  Its file names (`stopwatch`, `Stopwatch-Simulator-Windows.zip`) stay.
- The guide's page 2 drops update 43 and 42 for room.
- Storage: B14 friend build 26.0% RAM (85,164 bytes), 55.8% flash
  (3,657,319 bytes); TAP the same; visualizers 12.0% / 12.6% (unchanged);
  Molly's edition 29.3% / 58.6%. 406 of 406 tests passed.

**Fixed**
- Nothing broken was fixed in this update.

---

## Update 44 - 11 December 2026: Molly's own edition

Guide: [Party-Puck-Guide-update-44.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-44.pdf)

The owner: "Take all of the Molly shows to private just for her ... She
likes teal for colors. Give the friends one selectable background colors in
settings - give Molly selectable colors and living art options." She gets
it early, for Santa Rampage.

**New**
- **Molly's edition**, a third build (`stopwatch-molly`, `sim-molly`,
  `TOTEM_MOLLY`): everything in the full build plus her shows, first in
  her menu as For Molly (Moon first). "Molly's Puck" on the home menu,
  "Molly's edition" on the welcome, "Made for Molly" in About.
- **Her install page**, `web/molly/` (jwinco.github.io/Noodling/molly/
  once published), in teal with a moon. Not linked from the friends'
  pages. CI builds her firmware and writes `manifest-molly.json`.
- **Settings, Colours** (Molly's edition): Teal (the start), Moonlight,
  Rose, Lavender, Sea Glass or Gold, for the titles, the menu highlight
  and its edge, the menu rows and the clock's sweep.
- **Settings, Background** (every full build): Black (the start), Midnight,
  Plum, Teal, Wine or Forest behind the clock and menus; pale versions with
  the light theme. The light shows stay on black.
- **Living art backgrounds** (Molly's edition, in Background): Moon (her
  start), Teal Slate, Orchid Petal and Rose Petal, calm (no microphone)
  and dimmed so the text reads, behind the clock and menus.
- **Molly's clock** shows tonight's moon, drawn in its phase, and its name
  ("Waxing crescent") under the date, then the sunrise or sunset.
- A third Windows simulator, `Molly-Puck-Simulator-Windows.zip`.
- Living Art recipes take a `gain` (how bright the whole picture is).

**Changed**
- Molly's shows (16 to 25, Bardo 79, Faultline 80, Living Faultline 81,
  Moon 110, Rose Petal 111, Orchid Petal 112, Teal Slate 113) are only in
  her edition. Everyone else's full build keeps those numbers with a similar
  show standing in (Mandala, Star Field, Spiral Vortex, Plasma, Warp Tunnel,
  Sacred Geometry, Painted Bardo, Painted Faultline, Moon Jelly, Painted
  Rose, Obsidian), so a friend following her watch on the crew radio sees
  something like hers. Their menu has no For Molly group.
- The visualizers build has 21 light shows (Molly's ten left it).
- The saved Show in menu choices moved to "hideCats4" (everyone else, For
  Molly's bit taken out) and "hideCatsM" (Molly, her group first); hidden
  groups stay hidden.
- The phone remote's pattern list leaves out the stand-ins, so no show is
  listed twice.
- The friends' guide no longer lists Molly's shows; page 2 drops updates
  37 to 41 and the Snowman Globe note for room (they stay here and in
  guide-history).
- Storage: full build 26.0% RAM, 49.0% Flash (was 29.2% / 51.8%);
  visualizers 12.0% / 12.6%; Molly's edition 29.3% / 51.8%.

**Fixed**
- Nothing broken was fixed in this update.

---

## Update 43 - 11 December 2026: every ChatGPT picture comes to life

Guide: [Party-Puck-Guide-update-43.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-43.pdf)

The owner liked the photographic pieces ChatGPT made on its own branch and
asked for the holiday ones suggested and everything else as living art.

**New**
- **Gallery**, a new menu group after Living Art: twelve pieces brought
  to life on the beat by the Living Art engine: Iris (96), Skull (97),
  Moon Jelly (98), Crystal Egg (99), Alien Glow (100), Obsidian (101),
  Serpent (102), The Man (103), Flip Lighter (104), Honeybee (105),
  Mirror Ball (106) and Grill Dog (107).
- **Holiday**: Ornament (108, the red glass ball, given a brass cap and
  thread, swinging gently) and Fireplace (109, the glowing logs, embers
  flickering, sparks rising). Calm like Holly and Candle: no beat.
- **For Molly**: Moon (110), Rose Petal (111), Orchid Petal (112) and
  Teal Slate (113).
- The Living Art engine has a calm mode (no microphone, slow light, a new
  tint every 20 seconds) and an optional steady glow instead of the beat
  (for Molly's coming meditation, 60 a minute).
- ChatGPT's five artwork sheets are kept as received in
  `art/originals/chatgpt-artwork-atlases-2026-12-09/`, the cut-out pieces
  in `art/updated/gallery/`.
- On the crew radio the new shows go out as the nearest shared show.

**Changed**
- Settings, Show in menu: the saved choices also make room for Gallery,
  so hidden groups stay hidden.
- The paintings take about 600 KB more of the watch's storage.

**Fixed**
- Nothing else.

---

## Update 42 - 11 December 2026: Holiday, and a better Snowman Globe

Guide: [Party-Puck-Guide-update-42.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-42.pdf)

**New**
- **Holiday**, a new group first in the home menu: quiet, realistic pieces
  for a work party or a family dinner. At the owner's request these don't
  follow the beat; they drift slowly on their own and sway a little when
  the watch moves.
  - **Holly** (94): a sprig of four waxy, spiny leaves and glossy red
    berries, painted pixel by pixel. The light drifts so the shine slides
    over the leaves, each leaf trembles, the berries swing a touch behind,
    and now and then one sparkles.
  - **Candle** (95): a cream pillar candle. The flame flickers, stays
    upright when the watch tilts and trails when it moves, and dances in
    a draught now and then; warm light glows through the wax, the melted
    pool reflects the flame, and every so often a new drip runs down.
- A folder for the coming holiday paintings, with the prompt to give
  ChatGPT: `art/originals/holiday/`.
- On the crew radio Holly goes out as Light Strand (62) and Candle as Yule
  Log Inferno (60).

**Changed**
- **Snowman Globe**: each flake now moves on its own, with its own weight
  (big flakes sink faster and follow the water more slowly), a flutter from
  side to side as it falls, and its own random knocks while the water is
  stirred, so the snow no longer travels in ribbons. The swirl is gentler,
  the piles are made of smaller pieces and spread out flatter, and on the
  beat the snow gets a small knock and a little lifts off the piles, like
  Snow Globe Rave. The update 33 preview is kept in
  `previews/santa-rampage/update-33-snowman-globe/`.
- Settings, Show in menu: the saved choices moved to a new key
  ("hideCats3") one place up, so any group you hid stays hidden with
  Holiday added at the top.

**Fixed**
- Nothing else.

---

## Update 41 - 11 December 2026: tap to stop a SHOUT

Guide: [Party-Puck-Guide-update-41.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-41.pdf)

The owner, with the crew radio now working between two watches (Bluetooth
left on): SHOUT in Find made the other watch flash "HERE!", with no way to
stop it.

**New**
- **Tap to stop.** While a watch is flashing HERE! (from a SHOUT in Find or
  Find my watch on the phone page), a tap on the screen or a press of
  either button stops it. That tap or press does nothing else, so it can't
  change the app or send a SHOUT back.
- The flashing screen says "tap to stop" under HERE!.

**Changed**
- Nothing else. If left alone it still stops by itself after 30 seconds.

**Fixed**
- The flashing could only be stopped by waiting the full 30 seconds.
- The records now say the crew radio works between two real watches with
  Bluetooth on (it was marked untested after update 40).

---

## Update 40 - 11 December 2026: the crew radio's real bug

Guide: [Party-Puck-Guide-update-40.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-40.pdf)

With update 39 both watches showed "awake" on channel 1 and the radio
confirmed every message went out, yet neither heard a single message, not
even one it couldn't read. That pointed past the radio to the code that
receives.

**Fixed**
- **Every watch threw away every crew message it heard.** The place a
  received message is kept for a moment held 64 bytes, but the crew message
  had grown to 94 bytes as features were added (crew message versions 3
  and 4). Anything bigger than 64 bytes was dropped before it was even
  counted, so the crew radio has never worked between real watches. The
  simulator's pretend crew skipped that step, which is why it never
  showed. It now holds 128 bytes, and the build refuses to compile if the
  crew message ever outgrows it again. Something too big is now counted as
  heard, so the radio check would show it.
- Updates 37 and 38's fixes (the channel, and the radio dozing) were real
  too and stay; all three had to be fixed for watches to hear each other.
  Not tried on watches yet.

---

## Update 39 - 11 December 2026: tune the beat yourself

Guide: [Party-Puck-Guide-update-39.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-39.pdf)

After update 36's beat finder did worse on a real watch than on simulated
music, the beat is now tuned on the watch, by the owner, one change at a
time, instead of guessed from here.

**New**
- **Settings, Beat**, a page of its own:
  - **Sensitivity**, 1 to 5 (tap to step through). 3 is normal and is
    exactly the update 35 beat finder that worked well. Higher catches
    softer kicks (a quiet room, a phone speaker); lower ignores talking and
    bass lines. It changes how big a jump in the bass counts as a kick, how
    close to the loudest recent kicks it must be, and how quiet the room
    may be.
  - **Deep bass mic** (off at first): lets the microphone hear the deep
    bass under 200 Hz that the watch's sound chip normally cuts. This is the
    sound chip half of update 36, now a choice. Takes effect at once.
  - **Keep time** (off at first): once four kicks in a row come on time, a
    kick the watch doesn't hear still gets its flash, a moment late (up to
    four in a row, then it waits for the music), and a hit well before the
    next beat is due is ignored. A simpler cousin of update 36's beat clock.
  - The settings are kept through power cycles, and they apply to every
    light show at once.

**Changed**
- The Settings row "Beat" sits under Brightness and shows the current
  choice (for example "Sensitivity 3 of 5, deep bass").
- The light shows build (visualizers) has no Settings, so it stays on
  sensitivity 3 with both switches off, the same as update 38.

---

## Update 38 - 11 December 2026: the beat put back, and the crew radio listens

Guide: [Party-Puck-Guide-update-38.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-38.pdf)

The radio check from update 37 showed what was wrong: both watches (Molly's
and John's, crew code B14, channel 1) had sent hundreds of messages and
heard none, with Bluetooth on or off. So sending worked and listening
didn't. And on the watch, update 36's new beat finder worked much worse
than the old one: the owner found it "worked pretty well before the last
fix and now it's working horribly".

**Fixed**
- **The beat is back to how it was in update 35.** Update 36 changed two
  things at once: a new beat finder, and a setting on the watch's sound
  chip that let more deep bass in. Both scored well on simulated music,
  but the real watch hears differently, so both are undone: the beat
  finder and the sound chip setting are exactly as they were in update 35,
  for every light show. (Justin's original firmware has no beat finder of
  its own; his shows follow loudness, so update 35 is the version to go
  back to.) The update 36 code is kept in the project's history. Any
  future beat change will be one thing at a time, tried on a watch.
- **The crew radio slept through the other watches.** The Arduino software
  under the firmware turns on Wi-Fi power saving every time the radio
  starts, and on this watch's chip power saving applies even when it isn't
  joined to any network. The radio then dozes most of the time: sending
  wakes it, so its own messages went out, but it was asleep whenever
  another watch spoke. The firmware now asks for no power saving before the
  radio starts, waits for the radio to be ready before setting up the crew
  link, and checks about once a second that it is still awake. When
  Bluetooth is on (the phone link), the chip won't switch power saving off
  completely, so the crew link is then told to stay awake to listen.
  Not tried on watches yet.

**Changed**
- The radio check's second line now reads like "Ch 1 - sent 314, out 314 -
  awake": "out" counts the messages the radio says actually went on the
  air, and "awake" or "dozing" says whether it is listening all the time.
  It uses a little more battery while the crew radio is on (Crew sync or
  Crew messages); turn both off in Settings, Features, to save it.

---

## Update 37 - 11 December 2026: crew radio check

Guide: [Party-Puck-Guide-update-37.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-37.pdf)

The owner put the same crew code on two watches and they didn't find each
other. The crew code itself is handled correctly (spaces and upper or lower
case don't matter), and this is the first time the crew radio has been tried
on real watches, so this update adds a way to see what the radio is doing,
and fixes one way it could get stuck.

**New**
- **Radio check on the Crew app.** While no one has been found, under
  "Looking for the crew..." it shows the watch's crew code, the radio's
  channel and how many messages it has sent, and what it has heard:
  "Heard nothing from any watch yet" (the radios aren't reaching each
  other), "Heard 12 from a different code" (the codes differ), "Heard 8 it
  can't read" (another gadget, or a watch on a different version), or
  "Radio is off" (turn on Crew sync or Crew messages).

**Fixed**
- After a flight look-up switched Wi-Fi off, the crew radio could stay on
  the hotspot's Wi-Fi channel for good, so it never heard watches on the
  crew channel. The watch now checks its channel about once a second and
  comes back.
- The watch no longer saves the flight Wi-Fi network in a way that could
  make it rejoin on its own and pull the crew radio off its channel.
- Phone page: Timers is under Utilities now (it said Festival), and the Crew
  card explains that watches find each other by radio with no pairing, and
  points to the radio check. Every button on the page was checked against
  this build: the page was run in a browser with a pretend watch, all 61
  lines it sent were played into the simulator, and the watch took every
  one with no errors.

---

## Update 36 - 11 December 2026: a steadier beat

Guide: [Party-Puck-Guide-update-36.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-36.pdf)

The owner found the lights hit some beats and skipped others, and reacted to
talking. We looked at the whole path from the microphone to the lights and
found three causes: the watch's sound chip was set to cut out most of the
kick drum, the beat finder had no sense of rhythm, and its rules for "loud
enough" let one loud kick hide the next. All three are fixed.

**New**
- **A beat clock.** Once the watch has heard four or so kicks in a row, it
  knows the tempo and keeps time on its own, the way a dancer does. A kick
  it doesn't hear (a quiet one, someone talking over it) still gets its
  flash, right on time. A hit between the beats (a snare, a bass note, a
  clap) no longer counts as a beat once it has the rhythm. When the music
  stops for most of a second it lets go, and picks the new tempo up again
  when the music comes back.
- Every light show gets this at once: they all share the one beat finder.
- For builders: `BeatTracker::locked()` and `confidence()` say whether it has
  the rhythm. `tools/record-video.sh` now puts the drum loop the patterns
  hear in the video's sound, under each frame, so beat timing can be checked
  by eye and ear (`previews/beat-timing/`).

**Changed**
- **The sound chip lets the bass in.** M5Stack's library sets this watch's
  ES8311 sound chip to filter out everything under about 200 Hz, which is
  where kick drums live. The Party Puck now sets it the way M5Stack sets the
  same chip on its other boards (it then only removes a steady offset), a
  quarter of a second after the microphone starts. Not yet tried on a
  watch: the USB log says "codec bass filter opened" when it works.
- **The beat finder listens wider and smarter.** It now listens from 40 to
  250 Hz (was 40 to 90 Hz) in three bands, kick thump, body and punch, and
  looks for a sudden rise in all three, rather than a level.
- **Talking is pushed aside.** A rise in the voice range (300 to 2000 Hz)
  counts against a beat, so talking, shouting and singing along rarely flash
  the lights. In tests, just talking went from 21 false beats in 28 seconds
  to 1.
- **Its bar moves with the music.** How big a rise must be to count follows
  the last few seconds of the song, and a beat must be at least 60% as
  strong as the strongest one lately, so a quieter kick right after a loud
  one still counts. Quiet music works too: it listens down to much quieter
  sound than before, but ignores sound far under the loudest recent bass
  (hiss and rustle in a breakdown).
- Before it has the rhythm, only a firm hit flashes, so hiss and crowd noise
  don't set it off.
- **ChatGPT's Takes** is gone from the menu, at the owner's request. Bardo
  Reimagined (82) stays in the code and its preview stays in
  `previews/chatgpt/`, but no menu shows it. The "Show in menu" choices
  saved on the watch are moved to match, so the same groups stay hidden.

**Fixed**
- Lights skipping beats you'd expect to hit. In our test music, a phone
  speaker and a quiet phone were caught 0% of the time with the chip as it
  was (the chip took out the kick), and 99 to 100% now; music with talking
  over it went from 88% to 93% with fewer false flashes; club speakers stay
  at 100%.
- Lights flickering to talking with no music on.

| Test music (simulated) | Before | Now, chip as it was | Now, bass let in |
|---|---|---|---|
| Club speakers | 99% | 100% | 100% |
| Phone speaker | 0% | 99% | 100% |
| Quiet phone | 0% | 100% | 100% |
| Talking over music | 88%, 5 extra | 93%, 1 extra | 96%, 1 extra |
| Rolling sub-bass | 92%, 7 extra | - | 95%, 1 extra |
| Breakdown | 93% | - | 95%, 2 extra |
| Drum and bass (174 BPM) | 92% | - | 100% |
| Just talking, 28 s | 21 false beats | 1 | 1 |

"Before" for rolling sub-bass, breakdown and drum and bass is the old beat
finder with the bass let in; with the chip as it was, those kicks were cut
too. Each test is a few minutes of made-up music played through a model of
the phone or speaker and the watch's microphone, over three runs. A beat
counts as caught if it lands from 30 ms early to 100 ms late; the average
delay is about 30 ms.

---

## Update 35 - 11 December 2026: Gizmoth's voice

Guide: [Party-Puck-Guide-update-35.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-35.pdf)

**New**
- Gizmoth makes sounds through the watch's speaker: a hello chirp when you
  come back, a purr when stroked, a giggle fit when tickled, munching,
  slurping, a happy little tune when playing, a yawn at bedtime, a sharp
  "tik" when it nips, a crack-and-peep when it hatches, and now and then it
  hums to itself or whimpers when it's been left alone.
- As a gremlin its voice goes low and raspy: a growl that turns into a
  cackle when it changes, cackles instead of giggles, "eek!" at the camera
  flash, a splash and squeaks when it's watered and the fuzzballs pop out,
  and a pop for each one you tap.
- All of it is made up on the spot from a few notes, so no recordings are
  stored: about 13 KB of flash for the lot.
- A new switch in Settings, Features: **Pet sounds** (on to start with).
  Silent mode keeps it quiet too.
- The 16 sounds as files, to listen to: `previews/sounds/gizmoth/`, and two
  videos with sound in `previews/totem-os/` (92-gizmoth-voice.mp4,
  92-gizmoth-gremlin-sounds.mp4).
- For builders: `tools/record-video.sh` records a pattern as a video with its
  sounds; `platform::playSound` plays a short sound on the watch or the
  computer.

**Changed**
- While a sound plays, the microphone pauses for that moment (they share a
  chip on the watch) and starts again by itself afterwards.

**Fixed**
- Nothing new to fix.

---

## Update 34 - 11 December 2026: Gizmoth and the three rules

Guide: [Party-Puck-Guide-update-34.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-34.pdf)

**New**
- Dusty is now called **Gizmoth**, and it has three rules.
- **Never feed it after midnight.** Fed between midnight and 6 am (by the
  watch's clock), it turns into a gremlin in a burst of green sparks:
  green, spiky fur, red eyes, a wide toothy grin, rude sayings ("I'm in
  your walls now"), more nipping, and it headbangs to the music. A gremlin
  is never full; more midnight snacks keep it one longer (up to 90
  minutes). It wears off after about 45 minutes; each stroke calms it a
  minute's worth, and a bright light drives it out faster. Its title line
  says GREMLIN, and the Feed button reads "Feed?!" after midnight.
- **No bright light.** Hold a finger on the empty space around it for a
  camera flash: it screws its eyes shut ("BRIGHT LIGHT!"). A flash takes 10
  minutes off being a gremlin ("AAAH! LIGHT! it BURNS").
- **Never get it wet.** Water it when it's already full and four little
  fuzzballs pop out of it and bounce round the screen, rolling with the
  tilt and hopping. Tap one to pop it; the rest scurry off after about 30
  seconds. A gremlin's are green with red eyes.
- A little Santa hat all through December.
- Just before midnight it warns you ("almost midnight. no more snacks").
- It hums to itself now and then and reminds you of the rules.

**Changed**
- Watering it when full no longer just says "no.": see above.
- Its save line has a new version holding the gremlin time; saves from
  updates 27 to 33 still load.

**Fixed**
- Nothing new to fix.

---

## Update 33 - 10 December 2026: Snowman Globe

Guide: [Party-Puck-Guide-update-33.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-33.pdf)

**New**
- Snowman Globe (93, first in Naughty Lights): a snowman in a red scarf and
  top hat inside a glass globe. Shake the watch and the snow flies up and
  swirls, more the harder you shake; then it drifts down slowly (about 15
  seconds) and piles up on the floor, on his hat brim and on his
  shoulders, like a real snow globe. Tilt the watch and the pile slides to
  the low side. Tap the glass to stir it a little. His scarf streams in the
  swirl, he blinks and now and then waves. On the beat the falling flakes
  glint and the string of lights at his feet blinks; the beat never moves
  the snow. Leave and come back and the snow is just as you left it.

**Changed**
- On the crew radio Snowman Globe goes out as Justin's Tumble, the
  nearest shared show.

**Fixed**
- Nothing new to fix.

---

## Update 32 - 10 December 2026: Dusty remembers you

Guide: [Party-Puck-Guide-update-32.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-32.pdf)

**New**
- Dusty remembers you. Petting, stroking, tickling, feeding and playing
  slowly turn it from "new here" into a buddy, a friend and then your
  bestie, shown on its title line. It remembers how often you have done
  each thing, keeps it through restarts, and asks for its favourite ("more
  tickles?").
- Tickling: rub a finger quickly back and forth on Dusty and it giggles and
  wriggles. It wakes up giggling if it was asleep. A friend never nips.
- Hearts: once Dusty knows you, little pink hearts float up when you're
  sweet to it.
- Warmer hellos: how Dusty greets you depends on how close you are and how
  long you were gone, from "...oh. you." to "MY PERSON". A friend says
  hello after only a minute and a half away.

**Changed**
- Leaving Dusty for another app and coming back within 10 minutes no longer
  starts it over: it carries on exactly where it was, mid-dance, mid-nap or
  mid-giggle.
- Dusty's save line has a new version that holds the memories; saves from
  earlier updates still load (the friendship starts fresh).
- Left badly looked after, Dusty slowly trusts you less (a bestie lasts
  about four days of that). It never forgets you completely.

**Fixed**
- Nothing new to fix.

---

## Update 31 - 10 December 2026: B14 welcome, a safer start, smoother shows

Guide: [Party-Puck-Guide-update-31.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-31.pdf)

**New**
- A Boise B14 welcome screen each time the watch starts: runway lights,
  "Welcome to Boise", a Gate B14 sign and a neon Party Puck, with the
  update number. Underneath, the start is shown step by step (memory,
  Bluetooth, crew radio, ready), so if the watch ever stops while starting,
  the screen says where. The light shows build gets the same welcome.
- Safe start: hold A while the watch powers on, or let it find that the last
  start never finished, and it starts with Bluetooth and the crew radio off.
  The welcome says so.
- If the watch restarted because of a crash, a freeze or a flat battery, the
  welcome says that too.
- A speed report every 5 seconds in the USB log (the installer page's "Logs
  & Console"): the show, frames a second, the slowest frame and the memory
  left.

**Changed**
- Bluetooth and the crew radio now switch on during the welcome, after the
  screen is up, instead of before anything is drawn.
- The light shows and apps are kept in the watch's big memory (PSRAM)
  instead of its small fast memory: the full build now uses 28.7% of the
  fast memory (was 72.0%), leaving far more room for Bluetooth and Wi-Fi.
- More room for the main program's working memory (16 KB, was 8 KB).
- Smoother shows: soft-edged circles and lines took the watch a long time to
  draw, so the shows now use the plain, fast shapes Justin's own patterns
  use. The Eye does about a seventh of the work it did; Warp Tunnel, Laser
  Fan and most others are lighter too. Justin's patterns and ChatGPT's
  Bardo Reimagined are unchanged.
- The Living Art paintings are worked out in 2 x 2 pixel squares (a quarter
  of the work), as Justin's Plasma does. They look a touch softer up close.

**Fixed**
- The full build flashed from the installer showed a black screen (reported
  by the owner, not yet seen on our side). The likely cause is the watch
  running out of fast memory when Bluetooth starts; that memory is now
  mostly free and the radios start later. Untested on the watch: please try
  it.

---

## Update 30 - 9 December 2026: Settings is back on the home menu

Guide: [Party-Puck-Guide-update-30.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-30.pdf)

**New**
- Nothing new on the watch. Checks when the firmware is built now stop a
  Settings or Features page from ever growing past what a menu can show.

**Changed**
- Menus can hold 24 rows (was 16).

**Fixed**
- Settings had dropped off the bottom of the home menu since update 25: the
  home menu had grown to 17 rows (the Clock, 15 groups and Settings) and
  menus stopped at 16. Settings is the last row again.
- The last two switches on Settings, Features, "New Year countdown" and
  "Easter eggs", could not be reached for the same reason. Both are back.
- Changing the crew code from the phone could send one of the newer pattern
  numbers (82 and up) to the crew radio unmapped, which a friend's
  ChatGPT-version watch reads as a different pattern. It now sends the
  shared number, like every other crew message since update 29.

Both menu problems were spotted thanks to ChatGPT's bug notes on its own
branch (its Features list had the same limit); nothing was copied across.

## Update 29 - 9 December 2026: Friendly with ChatGPT's Pucks, and a lighter visualizers build

Guide: [Party-Puck-Guide-update-29.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-29.pdf)

**New**
- Running records alongside this changelog, so ChatGPT (and future
  sessions) can see what Claude has learned without the owner relaying it:
  `CLAUDE-HANDOFF.md` (notes for ChatGPT, pattern numbers and the crew
  radio), `CLAUDE-DEVLOG.md` (discoveries), `CLAUDE-BUGS.md` (open issues
  and fixes) and `CLAUDE-MEMORY.md` (memory for both builds, every update).

**Changed**
- The crew radio now sends Living Art, Bardo Reimagined and Dusty as the
  nearest original pattern (Painted Bardo as Bardo, Painted Rose as Rose
  Bloom, Dusty as Fun Meter...). Crew sync and Follow the Leader between
  your watch and a friend's watch on ChatGPT's version then stay sensible.
  The crew message itself is unchanged (version 4).
- The visualizers-only build now carries only its 31 light shows: RAM goes
  from 57.2% to 43.7% and flash from 28.6% to 12.8%. The full build is
  unchanged at 71.8% RAM and 41.8% flash.

**Fixed**
- A friend's watch on ChatGPT's version, following yours, could have
  switched to an unrelated pattern: the two versions use the numbers from
  82 up for different things.
- The visualizers-only build was carrying every app, painting and buffer it
  can never show.

## Update 28 - 9 December 2026: Dusty, reborn as a glowing dust moth

Guide: [Party-Puck-Guide-update-28.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-28.pdf)

**New**
- Dusty has a new body, painted pixel by pixel for the OLED instead of
  drawn as a flat cartoon: a fluffy, glowing playa dust moth. Its fur is lit
  like a real ball of fluff, warm amber at the heart and violet toward
  glowing tips that slowly shift colour. Its eyes are big, deep and glossy,
  with real highlights and fibres in the iris.
- Cute at first glance, then a little off: the eyes don't match (one teal,
  one amber) and one wanders off now and then; every so often it blinks
  sideways with a milky inner lid; its legs have one joint too many; its
  wings have staring eyespots; and sometimes it smiles with far too many
  tiny teeth.
- Its eyes follow your finger.
- **Stroke** it and it purrs: it squints, blushes, and ripples run through
  its fur. Stroking never gets you nipped.
- **Tilt** the watch and it walks to the low side; **shake** it and its eyes
  spin.
- With music it dances: a steady sway and fluttering wings, with fur tips,
  antennae and pupils flaring on the beat. In a quiet room it dozes off,
  eyes closed to curved lashes.
- Back after an hour or more away, it hops about and says "you came back".
- New stages: Grub (no wings yet), **Dust Moth** (wings and feathery
  antennae) and Elder (silver fur, long antennae, a third eye on its cheek).
- The care buttons now appear when you tap the space around it, so the pet
  has the screen to itself; the four meters stay as faint arcs at the top.
- Simulator: `STOPWATCH_PRESS` can stroke the screen
  (`S<x0>/<y0>/<x1>/<y1>`), for recording petting.

**Changed**
- Neglect now makes it sulk (matted fur, a heavier lid, more nipping)
  rather than look grim; "Gremlin" is now "Dust Moth".
- New GIFs; the update 27 cartoon GIFs are kept in
  `previews/totem-os/dusty-update-27-cartoon/`.
- RAM goes from 71.3% to 71.8%.

**Fixed**
- Nothing broken this time.

## Update 27 - 9 December 2026: Dusty, a pet on the watch

Guide: [Party-Puck-Guide-update-27.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-27.pdf)

**New**
- **Dusty** (92, in Party Games): a pet that lives on the watch. A scruffy,
  slightly-off playa dust gremlin with mismatched bloodshot eyes that blink
  on their own schedules, cracked goggles, patchy fur, one snaggletooth and
  a crooked antenna whose light flashes on the beat.
  - Tap the dusty egg five times to hatch it.
  - It grows from Grub to Gremlin (after 6 hours) to Elder (after 3 days:
    a scraggly beard, and a third eye on its cheek).
  - Four meters round the top: food, water, sleep and fun. It gets thirsty
    fastest (it's the desert). A low meter flashes red; thirsty, its tongue
    hangs out; tired, it gets bags under its eyes.
  - Feed (it eats something odd: half a burrito, a sequin, a lost earring,
    someone's bacon), Water, Play (it swats a glow stick) and Sleep. Feed
    it while it sleeps and it wakes up cross.
  - Tap Dusty to pet it. Now and then it bites.
  - Music keeps it entertained: it sways with the music and squashes, waves
    its arms and flashes its antenna on the beat. Shake the watch and it
    gets dizzy (spiral eyes, "stop. that.").
  - It mutters things: "I am 40% dust", "I licked an art car", "the bass is
    my mother", "hydrate or diedrate".
  - It never dies. Left alone too long it goes feral: wild fur, flies,
    bared teeth and a lot more biting, until it is looked after again.
  - It is saved on the watch, and time away counts once the clock is set.

**Changed**
- Party Games now has Dusty after Bounce Sesh.

**Fixed**
- Nothing broken this time.

## Update 26 - 9 December 2026: Living Art moves

Guide: [Party-Puck-Guide-update-26.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-26.pdf)

**New**
- The Living Art paintings now move in shape, not just in light. Each
  painting is bent a little every frame, so the things in it come alive:
  - **Painted Bardo**: the ring of skulls rocks slowly to and fro round the
    eye, the iris turns, and the pupil widens on the beat.
  - **Painted Faultline**, **Painted Rose** and **Sacred Lotus**: a ripple
    runs out from the middle after each beat, and the painting breathes in
    on the beat.
  - **Jellyfish**: the tentacles sway, more on the beat.
  - **Mycelium**: the roots sway gently.
  - **Painted Kundalini**: the serpents slither.
  - **Painted Burn**: the flames waver and lick upward.
  - **Painted Disco Ball**: the ball swings gently from its top.
  - Speed never follows the beat; the beat sets how far things swell and
    ripple.

**Changed**
- New GIFs for all nine Living Art shows and the three-Bardo comparison.
- RAM goes from 70.4% to 71.2% (small tables for the turning eye).

**Fixed**
- Painted Bardo's pupil is no longer a separate dot drawn on top; the real
  painted pupil widens instead.

## Update 25 - 8 December 2026: Living Art and ChatGPT's Bardo

Guide: [Party-Puck-Guide-update-25.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-25.pdf)

**New**
- **Living Art**, a new menu group: nine paintings ChatGPT made for the
  Party Puck, brought to life on the watch (83 to 91): Painted Bardo,
  Painted Faultline, Painted Rose, Jellyfish, Mycelium, Painted Kundalini,
  Painted Burn, Painted Disco Ball and Sacred Lotus. Every pixel is
  re-lit each frame: the bright parts swell with light on the beat, and
  waves of light run through each painting in its own direction (out from
  the middle, round the ring, up through the fire, down the jellyfish's
  tentacles), with a slow wave in quiet music. Gentle tints ease in every
  sixteen beats; sparks, embers, spores or star glints drift on top. The
  jellyfish floats and its bell squeezes on the beat; the rose and the
  stone turn slowly; Painted Bardo's pupil widens on the beat; the fire
  flickers.
- **ChatGPT's Takes**, a new menu group: **Bardo Reimagined** (82),
  ChatGPT's own code for Bardo, added as it was written so the versions can
  be compared. Claude's Bardo is unchanged.
- `art/` keeps every version of the artwork: `originals/` exactly as
  received, `updated/` as used on the watch.
- A side-by-side preview of all three Bardos:
  `previews/comparisons/bardo-three-ways.gif`.

**Changed**
- Flash use goes from 28.6% to 41.4% (the nine paintings are about 835 KB).

**Fixed**
- Nothing broken this time.

---

## Update 24 - 8 December 2026: Living Faultline spreads wider

Guide: [Party-Puck-Guide-update-24.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-24.pdf)

**New**
- Nothing new this time.

**Changed**
- **Living Faultline** (81) reaches right across the stone instead of
  staying a narrow line down the middle: about half the steps of the main
  crack send a long side crack out, alternating left and right, and those
  split again, up to three levels deep, out to the rim. The main crack is
  laid first, so it always reaches the bottom. The original Faultline (80)
  is unchanged.

**Fixed**
- Nothing broken this time.

---

## Update 23 - 8 December 2026: Living Faultline

Guide: [Party-Puck-Guide-update-23.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-23.pdf)

**New**
- **Living Faultline** (81), in For Molly, right after Faultline: the same
  stone with a crack that lives. The whole crack glows, its growing tips
  brightest. It grows down from the top a step on every beat and creeps on
  by itself in quiet music; on each beat it swells wider, then narrows
  again. When it reaches the edge it rests for sixteen beats, heals back up
  to the top, and a new crack begins. The light eases through rose gold,
  violet, teal and rose, a step every eight beats. The first Faultline is
  kept as it was.

**Changed**
- For Molly has thirteen shows.
- The two Faultlines share one block of memory for their crack (only one
  shows at a time), so the second costs almost no extra memory.

**Fixed**
- Nothing broken this time.

---

## Update 22 - 8 December 2026: Bardo and Faultline, for Molly

Guide: [Party-Puck-Guide-update-22.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-22.pdf)

Two shows inspired by two of Molly's Wild Unknown Archetypes cards, The
Bardo and The Faultline. They are original drawings in the spirit of the
cards, not copies of the artwork.

**New**
- **Bardo** (79), in For Molly: a watercolour eye between worlds, blue
  through green to gold with orange flares, dark fibres round a
  mirror-black pupil with a red glint, in a slowly turning ring of 22
  skulls. On each beat the iris breathes, the pupil swells, the dark
  fibres reach further and a light runs round the skulls, lighting their
  eyes. In quiet music the light keeps drifting round on its own. The
  colours drift a little every sixteen beats.
- **Faultline** (80), in For Molly: a field of pale stipple dots, like
  stone, split top to bottom by a branching crack. Each beat sends light
  pouring down the crack and into its branches, catching the dots around
  it; in quiet music a slow wave still runs every few seconds. The light
  eases through rose gold, violet, teal and rose, a step every eight
  beats. Every time it opens, the crack is a new one.

**Changed**
- For Molly has twelve shows.

**Fixed**
- Nothing broken this time.

---

## Update 21 - 8 December 2026: Leg Lamp and New Year's Eve

Guide: [Party-Puck-Guide-update-21.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-21.pdf)

**New**
- **Leg Lamp** (77), a light show in Naughty Lights: a fishnet leg lamp in
  a black heel under a fringed shade, glowing warm on every kick, the shade
  swaying in time and its fringe swinging. Every eight beats it becomes a
  kickline of four lamps doing the can-can, alternate legs on alternate
  beats. Every sixteen it's a MAJOR AWARD.
- **New Year** (78), an app first in the Festival group: a countdown to
  midnight on the 1st of January from whatever the time is now, sparkling
  on the beat, with the time now underneath. The last minute is just the
  seconds; the last ten are huge, with a ring of lights running out each
  second. At midnight: a white flash, fireworks, HAPPY NEW YEAR and 2027,
  and every few seconds a midnight kiss (big red lips, "MWAH!", "ask
  first", hearts floating up). It celebrates for the first hour of the
  year, then counts down to the next one. Tap for a practice run.
- **Every Puck at once**: for the last ten seconds and the first minute of
  the year, every Puck whose clock is set shows the countdown and the
  fireworks over whatever it was showing, so the crew counts down
  together. Silent mode keeps it away.
- **New Year countdown** switch in Settings, Features, to turn that
  takeover off.

**Changed**
- Naughty Lights now has fourteen shows; Festival is New Year, Set Times,
  Tally.

**Fixed**
- Nothing broken was found this time.

---

## Update 20 - 8 December 2026: Floating on black

Guide: [Party-Puck-Guide-update-20.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-20.pdf)

From Justin's first rave test: the screen's black is truly off, so a show
on pure black loses the watch's round edge and seems to float on your
clothes. Black also uses no battery.

**New**
- **Ho Ho Ho's** (76), a Santa Rampage light show, first in Naughty Lights:
  "I DO IT FOR MY HO HO HO'S" with each HO jumping on its beat, flipping
  every four beats to Santa in shades dancing (raise the roof, knee up,
  hips swaying, "HO!" on the kick), and back.

**Changed**
- Every show and app was looked at for the floating look. These now sit on
  pure black instead of a dark tint, so they float:
  - Light shows: Triple Moon, Akashic Records, Sacred Yoni, Sri Yantra, The
    Burn, Laser Fan (its beat flash is shorter), Dick in a Box, Disco
    Ornament, Yule Log Inferno, Snow Globe Rave (just the globe now), Light
    Strand, Krampus Eyes, Grinch Heart (the heart floats in a green furry
    glow instead of a green screen), Reindeer Stampede (black sky, no
    hills), Unwrap Me.
  - Apps: Crew, Dance Score, Set Times, Boise Arrivals, Find, Messages,
    Timers, Fun Meter, Bounce Sesh, Stopwatch, Swarm, Bees, Follow the
    Leader, Fireflies, Heartbeat, Mood Ring, Constellation, Hot Potato, Lump
    of Coal, If Lost, Breathe, Meditate, and the Rampage, North Pole,
    Mistletoe, Naughty-o-meter and Naughty Dares apps. Where the background
    used to throb with the beat, it now glows briefly on the beat and goes
    back to black.
- These keep filling the round screen on purpose, because the circle is
  part of the picture: Plasma, Analog VU, Marble Maze, Acid Rings, Healing
  Aura, Inner Portal, Banana, Hot Dog, Gate B14, Eye, Mega Banana, the
  Flashlight, Candy Cane Hypno (the screen is the peppermint), Ugly Sweater
  (a knitted patch) and Santa's Belly (the screen is the belly). The swarm
  cues stay full screen too: they are meant to flash across the crew.
- Justin's five original shows that ignored the music now react to the
  beat: Orbits (dots swell and brighten), Plasma (brightens; loud music
  lifts the flow a little), Disco Ball (the spots on the walls flare),
  Name Plinko (pins flash, letters hop) and Tumble (the squares swell to
  touch). Spins stay steady, as always.

**Fixed**
- Nothing broken was found this time.

---

## Update 19 - 8 December 2026: Santa Rampage

Guide: [Party-Puck-Guide-update-19.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-19.pdf)

For Boise Santa Rampage and the Hot Santa Rave, Saturday 19 December.

**New**
- **Santa Rampage** group at the top of the home menu:
  - **Rampage** (70): a countdown to the night, then the stop you're at
    (Pengilly's Saloon 7:30, Neurolux 9:00, Shrine Social Club 10:30 for the
    Hot Santa Rave) and when the sleigh leaves; who in the crew is here and
    who's missing, remembered all night; a SLEIGH'S LEAVING button; the
    rave's lineup.
  - **North Pole** (71): six new crew cues: Ho Ho Ho, Snowstorm, Sleigh's
    leaving, Spell it out (one letter per Puck: HOHOHO, RAMPAGE, NAUGHTY,
    SANTA, XMAS, SLEIGH, BOISE, B14), Rudolph (a red nose goes round the crew
    and stops on who leads) and Naughty or Nice (a verdict for each Puck).
  - **Mistletoe** (72): drops on both screens when two crew Pucks showing
    it come close. "Your call. Ask first." A tap waves it off.
  - **Naughty-o-meter** (73): dance to climb from Angelic to Krampus-level;
    tap to be judged.
  - **Naughty Dares** (74): shake for a dare, 16 bar-friendly and 16 spicy;
    hold for Secret Santa roulette, which picks someone in the crew.
  - **Lump of Coal** (75): Hot Potato with Krampus's coal; whoever holds it
    at the end buys a round or takes a dare.
- **Naughty Lights** group, twelve beat-reactive light shows (58 to 69):
  Dick in a Box, Disco Ornament, Yule Log Inferno, Snow Globe Rave, Light
  Strand, Candy Cane Hypno, Krampus Eyes, Grinch Heart, Ugly Sweater, Santa's
  Belly, Reindeer Stampede, Unwrap Me.
- "Sleigh leaves in 10!" pops up on every Puck ten minutes before each move
  on the night (once the phone page has set the time).
- Phone page: a **North Pole Control** card with the six cues, "3, 2, 1,
  Snowstorm" for the drop, a word picker for Spell it out, and buttons that
  open each Rampage app. Phone command `swarm` takes the new words
  (`hohoho`, `snowstorm`, `sleigh`, `spell N`, `rudolph`, `naughty`).
- Settings, Features: three new switches, all on to start: **Rampage cues**,
  **Mistletoe** and **Spicy dares**.
- GIFs of every new screen in `previews/santa-rampage/`.
- Tests for the route, the warnings, the crew roster, the dares, spelling,
  Rudolph and the verdicts (`test/test_rampage`, 10 tests; 351 in all).

**Changed**
- The home menu has two more groups (13 in all). "Show in menu" choices made
  before this update may point at different groups: check them once.
- Hot Potato's code also draws the Lump of Coal; its "BOOM!" pop-up says
  "NAUGHTY! ... got the coal" when you are on Lump of Coal.
- The Swarm app keeps its six original cues; the new ones live on North Pole.
- Storage: RAM 63.4% (was 61.7%), Flash 28.8% (was 28.0%).

**Fixed**
- Nothing broken this time.

## Update 18 - 8 December 2026: the renderings, full size

Guide: [Party-Puck-Guide-update-18.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-18.pdf) (30 pages)

**New**
- Guide: an appendix (pages 24 to 30) with every rendering of the finished
  Puck as large as the page allows: the front, from behind, side on, how it
  goes together, worn on a jacket, the printed parts, a crew of five, and
  eight steps of it turning round.
- Guide: a last page listing M5Stack's own photos of the watch and its size
  drawing, each address a link you can tap in the PDF (they are M5Stack's,
  so they are linked rather than printed).
- `hardware/renders/party-puck-turning.jpg`: the eight steps of the
  spinning animation on one picture, for the PDF.

**Changed**
- The guide is 30 pages (was 23).

## Update 17 - 8 December 2026: Justin's 2 inch magnets

Guide: [Party-Puck-Guide-update-17.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-17.pdf) (23 pages)

**Changed**
- **The magnets:** the base now takes **one N45 neodymium disc, 2 inches
  across and 1/8 inch thick** (50.8 x 3.175 mm), right under the watch,
  instead of four 10 x 3 mm ones. These are the magnets Zaven (who came up
  with wearing it this way) recommended and Justin bought from
  supermagnetstore.com: smaller Amazon magnets didn't hold, and two of these
  hold through clothing.
- **The inside part** is now a thin cup for the second 2 inch magnet: the
  magnet's face is open to the cloth, and the cup covers its back and its
  sharp edge.
- **Sound:** the magnet covers the watch's speaker, so the base leaves room
  under the speaker and lets the sound out through a slot in the top edge,
  between the A and B buttons (the update 16 base had slots through the
  floor).
- **Screws:** the optional M2 screws now go in before the magnet, which
  covers their heads; they need to be 1 mm longer than the watch's own.
- The base is 8.7 mm tall (was 7), the cup 4.5 mm.
- **Steps:** how to handle magnets this strong safely, and how to find
  which faces pull before gluing.
- All the renderings and the spinning GIF redrawn with the new magnets.
- Guide pages "The Puck itself" and "Making the magnet base", the hardware
  page, the README and the friends' guide updated to match.

**New**
- Weights: each magnet is about 48 g, so the Puck outside is about 95 g and
  the inside cup about 52 g.

**Fixed**
- Update 16's steps lined the magnets up by a marker line down a stack,
  which can get the faces wrong once they are split between two parts; the
  new steps find the faces that pull first.

## Update 16 - 8 December 2026: the Puck itself, and its magnet base

Guide: [Party-Puck-Guide-update-16.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-16.pdf) (23 pages)

**New**
- **The magnet base:** print files for a base that holds the watch, with
  four 10 x 3 mm neodymium magnets glued into its underside, and a backer
  disc with four more that goes inside your shirt or jacket. They hold each
  other through the cloth. The base has room for the watch's raised
  speaker, slots to let the sound out, holes for two M2 screws into the
  watch's own screw holes, a thumb notch to lever the watch out, and a slot
  for a safety cord. Drawn from M5Stack's size drawing; not printed yet.
- `hardware/make_base.py` makes both print files; the fit, lip height,
  magnet size and places are settings at the top.
- **Renderings of the finished Puck:** from the front, from behind, taken
  apart, on a denim jacket, side on, the two printed parts, a crew of five
  in different colours, and a spinning GIF (`hardware/renders/`). They use
  the real print files and the watch's real screens from the simulator.
- **Where to buy it and what it is:** links to the M5Stack store (about
  US$45), M5Stack's page with its photos and specs, its size drawing, and
  Mouser; the watch's size, weight, buttons, ports and parts.
- `hardware/README.md`: the shopping list, print settings, how to put it
  together (with how to get the magnets facing the right way), and safety
  notes on strong magnets.
- Guide: two new pages, "The Puck itself" and "Making the magnet base".

**Changed**
- The README and the friends' guide open with a picture of the Puck and
  where to get the watch and the base.
- "What you need" (friends' guide and PDF) lists the magnet base and a
  USB-C cable that carries data.

**Fixed**
- The guide never showed what the watch looks like as a whole or how it is
  worn.

## Update 15 - 7 December 2026: the lost lock, and a new name

Guide: [Party-Puck-Guide-update-15.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Party-Puck-Guide-update-15.pdf) (21 pages)

**New**
- **A new name:** the **Boise B14 Party Puck** ("Party Puck" for short).
  It's on the home menu, About, the guide, the phone page, the installer and
  every document.
- **Lost lock:** choose an unlock code of 4 to 8 presses of A and B on the
  phone page. When lost mode starts, the watch locks on the If Lost screen
  with a padlock: a finder can read who to return it to but can't use it.
  Turning it off and on stays locked.
- **Unlocking:** press the code on the watch (a dot lights for each press;
  a wrong code does nothing), or tap **Unlock my watch** on the phone page.
  "UNLOCKED, Welcome back", then the clock.
- **Party mode auto-lock:** optionally lock after 15, 30, 60 or 120 minutes
  lying still with no phone connected, even without a fall. The screen then
  says "Lost?".
- Two new switches in Settings, Features: **Lost lock** (on) and **Party
  mode auto-lock** (off until you choose a time).
- Phone page: a **Lost lock** section (save or clear the code, unlock, party
  mode's time, and whether the watch is locked or has a code). The watch
  alerts the phone "Your Puck locked itself".
- Phone commands `lockcode ABBA`, `unlock` and `autolock 30`, for Bluetooth
  terminal apps.
- Guide: a step by step page, "If it falls off, or you lose it", with
  pictures of setting it up, the crew's fall alert, the locked screen, the
  code dots and unlocking.
- Animation `previews/totem-os/lost-lock.gif`.
- Automatic tests for the unlock code, the code entry and party mode's
  timing, and for the three new phone commands.
- Storage: flash 28.0% (1,833,191 bytes), memory 61.7% (202,084 bytes).
  The visualizers-only build is unchanged: flash 14.6%, memory 47.2%.

**Changed**
- The watch shows up over Bluetooth as **Puck** and your name (it was
  Totem).
- Alerts say "Your Puck fell!", "Molly's Puck fell" and "Your Puck locked
  itself".
- If Lost: "Thank you!" sits beside the padlock while locked; the header
  says "Lost?" instead of "I fell off!" when party mode locked it.
- Find: "WATCH FELL" now reads "WATCH LOST".
- While locked, the phone page can only unlock, set the time or ask how the
  watch is set up, and swarm cues don't play. Holding A and B for help still
  works.
- The guide is now `Party-Puck-Guide.pdf` (older copies keep their Totem OS
  names in guide-history).
- Guide and README: new menu pictures and the menu animation retaken with
  the new name; the Features, Settings and phone tables list the lock.

**Fixed**
- The guide didn't show where and how the If Lost screen comes up, or what
  happens after a fall: the new step by step page does.

## Update 14 - 7 December 2026: the Swarm group finished

Guide: [Totem-OS-Guide-update-14.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Totem-OS-Guide-update-14.pdf) (20 pages)

**New**
- **Follow the Leader** (app 52): tap LEAD and every friend's watch switches
  to whatever you pick, as you pick it. Changing pattern yourself stops
  following; FOLLOW rejoins.
- **Fireflies** (53): watches blink out of step, then nudge each other until
  the crew blinks as one. A bar shows how in sync you are.
- **Heartbeat** (54): each watch finds the music's tempo and shares it; one
  heart beats at the crew's average.
- **Mood Ring** (55): pick a mood colour; the middle glows the crew's blend.
- **Constellation** (56): each friend is a star, nearer and brighter the
  closer they are.
- **Hot Potato** (57): throw it (tap or shake) before it goes off; every
  crew watch says who got burned.
- **Utilities** menu group: Flashlight, Timers, Stopwatch.
- **Hold A on the clock** opens the Flashlight.
- Two new switches in Settings, Features: **Follow the leader** and
  **Flashlight shortcut**.
- Phone page: a button to open each Swarm app, and a **Flashlight** button.
- Guide: a "More Swarm apps" page and a phone page for Swarm and Flashlight.
- This changelog, and a "What's new" page in the guide.
- Storage report after every firmware change (Justin's idea). Now: flash
  27.9%, memory 61.7%.

**Changed**
- Menu: **Swarm** holds everything the crew does together (Swarm Cues,
  Follow the Leader, Fireflies, Heartbeat, Mood Ring, Constellation, Hot
  Potato, Lighter, Bees). **Festival** is Set Times and Tally. **Wellness**
  is Breathe, Meditate and Ear Guard.
- The Swarm app is renamed **Swarm Cues**.
- The crew radio message is now version 4 (carries firefly timing, tempo,
  mood, the leader and the hot potato). Watches must all run this update to
  play the new Swarm apps together.
- Guide: new pictures of the Features page and every phone page section.

**Fixed**
- Guide: the buttons table still said holding A on the clock opens the menu.
- Guide: the Settings table was missing the two new switches.
- Guide: added how to put the phone page on an Android home screen.

## Update 13 - 7 December 2026: switch anything off, and a Flashlight

Guide: [Totem-OS-Guide-update-13.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Totem-OS-Guide-update-13.pdf)

**New**
- **Settings, Features**: an on/off switch for each feature (crew sync, crew
  messages, swarm cues, help button, fall alert, lost screen, ear warnings,
  water reminder, battery saver, Easter eggs).
- **Settings, Show in menu**: hide whole menu groups.
- **Flashlight** (51): the whole screen white at full brightness; tap for red.

## Update 12 - 7 December 2026: Swarm, and a phone page that works offline

Guide: [Totem-OS-Guide-update-12.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Totem-OS-Guide-update-12.pdf)

**New**
- **Swarm** (48): tap Pulse, Wave, Countdown, Lighters up, Bees or Colour
  and every crew watch in range does it at the same moment.
- **Lighter** (49): a flame that points up, sways, flares on the beat and
  burns taller for each friend holding theirs up.
- **Bees** (50): a swarm with a big bee for each friend.
- Phone page: Swarm buttons with any colour; the page saves itself and opens
  with no signal.

## Update 11 - 7 December 2026: the guide for friends

Guide: [Totem-OS-Guide-update-11.pdf](https://github.com/jwinco/Noodling/releases/download/guide-history/Totem-OS-Guide-update-11.pdf)

**New**
- An illustrated PDF guide for friends, with four pages on the phone remote
  and two "at a glance" pages listing every app, setting, button move and
  phone section.
- GitHub Pages switched on: the installer and phone page are online.
- Ideas saved for later: contacts, a lost mode lock, private crews.

## Update 10 - 7 December 2026: lost and found, help, messages and more

**New**
- **If Lost**: who to return the watch to, shown by itself after a fall and
  a minute lying still.
- **Find**: hot and cold to one friend; SHOUT makes their watch strobe.
  **Find my watch** on the phone page.
- **Messages**: ten ready-made notes; **help button** (hold A and B for 2
  seconds); meet-up spots.
- **Timers**, **Fun Meter** (goes to 11), **Bounce Sesh**, **Stopwatch**,
  **Tally** with a water reminder.
- Clock: camp, sunrise and sunset countdown, the moon.
- Easter eggs: 14:14, 11:11, upside down, shaken, birthdays, burn night,
  July 4th hot dogs, Mega Banana, banana for scale, crew of 11.
- Battery saver and a 10% warning; a **Party Games** group.
- Phone page: lost details, timers, meet-up, birthdays, location, Bounce
  Sesh history, alerts from the watch.

## Update 9 - 7 December 2026: Totem OS

**New**
- A clock face to start on, menus (Beat Shows, Just for Fun, For Molly,
  Justin's Originals, Crew, Festival, Wellness, Boise) and Settings.
- **Breathe** and **Meditate**, for Molly. Calm on purpose, like the Clock.
- The phone can follow a flight itself, so Boise Arrivals needs no hotspot.
- A **visualizers only** version with just the light shows.

## Update 8 - 7 December 2026: party tools

**New**
- **Crew**: find your friends by name and signal, call the crew, sync
  patterns between watches (no network needed).
- **Ear Guard**, **Dance Score**, **Set Times**, **Boise Arrivals**.
- The **phone remote** over Bluetooth and a **one-click installer** for
  friends.

## Update 7 - 7 December 2026: just for fun

**New**
- **The Burn**, **Banana**, **Hot Dog**, **Gate B14** (26 to 29) and
  **Eye** (30).

**Changed**
- Inner Portal: lotus rings and sparkles fill its edges.

## Update 6 - 7 December 2026: smoother patterns

**New**
- Design guides from a study of the classic music visualizers.

**Changed**
- Patterns 9 to 25 follow the guides: gentler surges on the beat, colour
  changes every 16 beats that ease in, phrase changes that fade.

**Fixed**
- Spin no longer surges on each beat (it felt jarring): rotation is steady
  and the beat shows through colour, size and flashes.

## Update 5 - 7 December 2026: Windows simulator

**New**
- A ready-to-run Windows simulator: unzip and double-click.
- The simulator shows each pattern's number and name for three seconds.

## Update 4 - 7 December 2026: for Molly, part 2

**New**
- **Orchid**, **Sacred Yoni**, **Inner Portal**, **Sri Yantra** (22 to 25).

## Update 3 - 7 December 2026: for Molly

**New**
- **Rose Bloom**, **Triple Moon**, **Kundalini**, **Healing Aura**,
  **Akashic Records**, **Golden Spiral** (16 to 21).
- Credits for Justin Belcher throughout.

## Update 2 - 7 December 2026: notes and checks

**New**
- Notes for future work, and Justin's automatic checks running on GitHub.

## Update 1 - 7 December 2026: beat-reactive patterns

**New**
- A beat detector that finds the kick drum and follows the tempo.
- **Warp Tunnel**, **Mandala**, **Acid Rings**, **Beat Fireworks**,
  **Spiral Vortex**, **Laser Fan**, **Sacred Geometry** (9 to 15).
- Preview animations of every pattern, and a GIF recorder.
