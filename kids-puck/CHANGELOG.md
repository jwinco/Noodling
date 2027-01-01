# Kids Puck changes

Every update to the Kids Puck, newest first. It began as a copy of the
Boise B14 Party Puck at its update 31 (`../m5-stopwatch/CHANGELOG.md` has
what came before), built on Justin Belcher's Stopwatch firmware.

## Update 45 - 31 December 2026: New Year pictures the right shape on a puck

From the owner, after trying the countdown early: the balloons and every other picture "were scaled, weird and skewed looked like they were pulled really tight or compressed so you can barely tell what anything was other than the text".

### Fixed

- **The New Year pictures on a real puck**: the puck's drawing area is 480 pixels across, the simulator's 466. The pictures were copied as if every row were 466 long, so on a puck each row slid 14 pixels further than the last and everything came out slanted into stripes. They are now copied row by row at the puck's own width, in the middle of the screen. This covers the bottle and cork pop, the animations, the still pictures, the gold clock behind the countdown, and the sparkles.

### Not known yet

- Checked in the simulator set to the puck's 480-pixel size (the before and after are in `previews/new-year/update-45/`), not yet on a puck.

## Update 44 - 31 December 2026: New Year's Eve with a cork pop, made for kids

From the owner: "Pull the nye build from the party puck and make it kid appropriate." The Party Puck's update 72 midnight show, copied in (never shared), with the grown-up parts left out. The pictures are ChatGPT's, made for the Party Puck.

### New

- **The bubbly bottle**: through the last ten seconds a bottle shakes harder and harder and its cork eases up; at midnight the cork flies off spinning ("POP!"), foam bursts out and spray flies, then the bottle sinks away under HAPPY NEW YEAR and the year.
- **Midnight show**: then pictures take turns, about 7 seconds each, with the year: animated fireworks and confetti, balloons, a gold midnight clock, a mirror ball, fireworks, confetti, the popping bottle and Boise's glowing potato, with glints that twinkle on the beat and gold sparkles.
- **Hugs all round**: a turn of floating hearts with HUGS ALL ROUND and the year.
- The countdown shows the gold midnight clock, dimmed, behind the time.

### Changed

- Left out for the kids: the two champagne glasses (the picture and the animated toast) and the midnight kiss. The drawn midnight (used if the pictures can't be opened) has no lips or "MWAH!" any more, just hearts and HUGS ALL ROUND.
- The last ten seconds show the number up on the left and the year down on the right, either side of the bottle.

### Fixed

- At midnight the "Happy New Year!" holiday pop-up covered the cork popping. It no longer shows on New Year when the New Year countdown is on (the show is the greeting).

### Not known yet

- Untested on a puck. The pictures open the first time they're needed (the bottle at ten seconds to go, each picture when its turn comes), which may pause the screen for a moment. If there's no room, the drawn midnight shows instead.

## Update 43 - 30 December 2026: battery protection, off at 3% to keep the time

From the owner: "I want battery protection for kid pucks." The puck's clock has no backup battery of its own, only a tiny one that lasts seconds, so a puck that runs completely flat forgets the time, and then bedtime, the screen lock and the countdowns go wrong until a phone sets it again.

### New

- **Off at 3%**: when the battery stays at 3% or less for 20 seconds and the puck isn't plugged in, it shows a "Charge me!" picture (an empty red battery with a plug sliding toward it, a ring of dots running out) for 10 seconds with a yawn, then turns itself off. The little charge left keeps the clock running while it's off, so the time is still right when it's charged.
- Plugging it in during the picture stops it.
- Grown-ups, Battery and power, **Off at 3%**: on by default; tap to turn it off.
- The start screen afterwards says "Last time: turned off by itself (battery low, to keep the time)", and the Puck log notes the battery level and voltage it turned off at.

### Changed

- The Battery and power page's description lists "off at 3%".

### Not known yet

- How long the clock keeps going on what's left at 3%: probably days, not hours, but not measured. A puck left flat for a long time could still lose the time.
- Whether 3% on the puck's battery reading is really near empty. The Puck log will show the voltage it turned off at.
- Untested on a puck.

## Update 42 - 25 December 2026: 21 more Kind Words in Molly's voice

From the owner: "More audio files from Molly. Please decipher and add them."

### New

- **21 new Kind Words cards**, each with Molly's own voice and a moving picture, for both children (73 cards now):
  - "I love you to the moon and back"
  - "I remember when you were a twinkle in my eye"
  - "You are my sunshine"
  - "I'm so proud of you"
  - "I love how unique you are"
  - "I love everything about you"
  - "Every little flower had to push its way through the dirt"
  - "We are a high self-esteem family"
  - "You are smart, you are kind, you are amazing"
  - "Every day, in every way, you are healthy and happy"
  - "Every day, in every way, you shine brighter and brighter"
  - "Every day, in every way, you are loved and adored"
  - "I am so happy you are in my life"
  - "You inspire me to be a better person every day"
  - "You are in the universe, and the universe is in you"
  - "Twinkle, twinkle, little star, how I wonder what you are" (sung)
  - "Trust yourself. You are wiser than you think"
  - "Be brave enough to follow your own heart"
  - "Worrying about what others think is a waste of time"
  - "You are precious" (said three times)
  - "You are from the land of Tir na nOg"
- Three new pictures: a big smiling sun with turning rays, a spiral of twinkling stars round a ringed planet with a heart at its middle, and Tir na nOg, a green island in the sea at sunset under a rainbow.

### Changed

- A voice clip can now be up to 12 seconds long (was 6), so the sung Twinkle, Twinkle fits.

## Update 41 - 25 December 2026: faster fire, back from anywhere, smooth seconds

From the owner, after trying update 40: the candle and lighter "load a little slow and react a little slow"; "double click didn't return from flames. I want double click back option as well as press hold for every menu"; a photo of Settings showing the grown-ups' code; and "the little second hand bubble ... doubles back".

### Changed

- **The candle and lighter open faster**: their pictures are painted once, on the puck's second processor, and kept, so the flame shows at once and the candle or lighter fades in a moment later. Opening them again is instant.
- **They move faster**: each picture takes about a third of the work it did, and the flame swings upright about twice as quickly when the puck turns.
- Pressing A twice now has a little longer to count as a double press (0.45 s, was 0.35 s).

### Fixed

- **Pressing A twice didn't go home from slow screens like the fire ones**: on a slow screen the gap between the two presses could run out while the second press was still being counted, so it went to the app before instead. It now waits while a press is still coming through. Pressing A twice and holding A both go back on every screen and menu.
- Holding A didn't go home from Timers (it used every press itself). It does now.
- **The grown-ups' code was shown on the child's Settings page** ("Code 1983: everything else"). It now says "Ask a grown-up".
- **The seconds dot on the clock jumped back a little** every so often. Its share of a second came from the puck's own timer, which didn't turn over with the clock's second. It now counts from the moment the second changes, so it only ever goes forward.
- Two jobs started on the second processor at nearly the same moment (making a sound and painting the fire) could get mixed up. Each now carries its own.

## Phone page - 25 December 2026: connecting tries again

From the owner, a photo of the phone page on a Windows computer: "Could not connect: GATT Server is disconnected. Cannot retrieve services."

### Fixed

- The link to the puck can drop just after it is made, before the page has read what the puck offers (common with Chrome on Windows). The page now tries again by itself, up to five times, a little slower each time, and says "Connecting... (try 2 of 5)" while it does.
- If it still can't connect, it now says what to check: the puck talks to one phone or computer at a time, so close the page on any other phone; on Windows, remove "Kids Puck" from Settings, Bluetooth and devices, then try again.

## Update 40 - 25 December 2026: Fire, a candle and a lighter

From the owner: "Bjorn really likes fire so let's put a lighter and a candle visual on - not crew mode just visual. Make sure they're good quality and flame tilts like the water. Tap to blow out and light."

### New

- **Fire**, a new home bubble with a flame on it, holding two apps. B and A swap between them.
  - **Fire Candle**: a big ivory candle with wax drips and a pool of melted wax on top, on a brass dish.
  - **Lighter**: a shiny metal flip-top lighter, its lid open, a red front with a gold flame on it.
- The flame always points up, whichever way the puck is turned, even upside down, the way the Fish Tank's water always stays level. It swings over when the puck turns, overshoots a little and settles, trails behind a quick move, and flutters now and then as if in a draught. Lying flat, it keeps pointing the way it last did.
- **Tap to blow it out**: the flame bends away from the finger and goes out with a soft "fffoo", the wick glows red for a moment, and a thread of smoke curls up (it rises the way the flame pointed).
- **Tap again to light it**: for the candle a lit match comes in, lights the wick and backs away; for the lighter the wheel spins, sparks fly (they fall the way the puck is held) and the flame catches with a soft whoomp.
- The candle, its dish and the lighter are lit by their own flame: when it goes out they go dim, and they brighten again as it catches.
- On the beat of music the flame flares a little and sends up a glowing ember.
- Two new sounds made on the puck, a puff of breath and a lighter's click, rasp and whoomp.

## Update 39 - 24 December 2026: the pets' radio in the Puck log

From the owner: the two pucks "weren't seeing each other ... to have the pets play. Would it be on the error log?" It wasn't, so now it is.

### New

- The Puck log now records the pets' radio: when it turns on and off (and if it won't start), the first time the other puck is heard and how strong it was, when the friend comes close or goes away, and once a minute how many messages were sent and heard, the signal strength and whether the friend is close, far or not on the pet screen. If anything odd happens (the radio refusing to send, messages dropped or unreadable, the wrong channel), that line shows those counts too.

## Update 38 - 24 December 2026: the clock without the time, clean clock pages

From the owner, with photos: "Battery and name won't show if time isn't set, lost the time (I think battery died), when scrolling through the time and calendar the menus later and get messed up."

### New

- The Puck log now says once after each start whether the clock chip was found and what time it still held, so we can tell whether it keeps the time when the battery runs flat.

### Changed

- Before the time is set, the clock shows the child's name and the battery as usual, with "Ask a grown-up to set the time" lower down.

### Fixed

- With a picture background (like the garbage truck), the digital clock and calendar pages drew over what was on the screen before, so words from the Timers page and the calendar piled up on top of each other. The picture is now drawn behind those pages too.

## Update 37 - 24 December 2026: bedtime in each pet's own pictures, Lady's new poses

From the owner: the eight new picture sheets asked for in `BEDTIME-PROMPTS.md` (a bedtime sheet for Lady, Paws, Timber and Woodies, and four more stylized sheets for Lady: care, play, jumping and kitten).

### New

- The Bedtime routine now shows the pet's own pictures for every step: in its bathtub, brushing its teeth, wrapped in a towel, lying with its storybook, a big yawn, then asleep on its own bed. This is for Lady, Paws, Timber and Woodies (Dusty keeps its drawn bath and brush).
- A towel step after the bath ("all dry and cosy!") and a moment with the book before the story pages start.
- Soft "z"s float up while the pet sleeps at the end.
- Lady has her own picture for nearly everything she does: eating and drinking from her bowls, a happy sit when purring, yawning, a paw up to ask, grooming, leaping, pouncing, reaching up for her ball, batting the toy mouse left and right, meowing, stretching, walking.
- Kitten Lady has her own too: lapping milk, batting her yarn, jumping, walking, a happy sit and curled up asleep.
- Lady's toy-mouse pounce and her bedtime jump use her new crouch, spring and landing pictures.

### Changed

- Lady's food and water fly into the bowl in her eating and drinking pictures.
- Lady yawns now and then on her own, as well as grooming, stretching and resting.
- The pets' own bath and toothbrush pictures replace the drawn tub and brush for those four pets; the bubbles to pop and the five stars are still there.

### Fixed

- At the start of the story, the pet showed sitting plainly for one frame before the pages (its step was moved on twice in that frame).

## Update 36 - 24 December 2026: the kids' own Settings, a double press of A everywhere, "You are loved"

From the owner: "seperate kids settings from adult settings. They should have a level of autonomy ... Make kid level settings available on the first level and adult setting pass protected as a second level", and "the double click to go back doesnt work everywhere. I noticied in pets and settings it didnt work".

### New

- Settings (the gear) opens with no code on the child's own page: Brightness, Background, Colours, Theme, Loudness and Pet name.
- Its last row, **Grown-ups**, asks for the code 1983 and holds everything else: Screen, Sound, Pet, Safety, Battery and power, Connections, Extras and System checks.

### Changed

- In Settings and the other menus, pressing A twice quickly goes back a page (as holding A does). One press of A on its own still moves up a row.
- Leaving the code pad goes back to the child's Settings page, not the home screen.
- The Screen, Sound and Pet pages no longer list what moved to the child's page.
- The start screen says "YOU ARE LOVED" in place of "HELLO, FRIEND!" (the owner: "instead of welcome friend it should say you are loved").

### Fixed

- A double press of A to go home could be missed in the pet. The buttons were only looked at once each time the screen was drawn, and the pet's screen takes the longest to draw, so a quick press could come and go unseen. The puck now checks the buttons 200 times a second on its own and counts every press.

## Update 35 - 24 December 2026: "O'Clock" you can read

From the owner: "it's not Five Oh Clock, it's Five O' Clock".

### New

- Nothing this time.

### Changed

- The time in words at the top of the clock is drawn over the hands, with a dark edge, so the hands never hide part of it.

### Fixed

- On the hour the minute hand points straight up and covered the apostrophe, so "Five O'Clock" looked like "Five O Clock". It now reads "Five O'Clock".

## Update 34 - 24 December 2026: Kind Words, in your own voice

From the owner: a section that is "inspirational, like confidence and self
love building", with "pictures too", and the owner's own recording of
every line.

**New**
- **Kind Words**, a sun bubble on the home screen. One card at a time: a
  moving picture, the line in big letters, and your voice saying it. Tap
  anywhere for the next card, or the speaker at the bottom to hear it
  again. Every line has its own picture (a heart that beats, a seed that
  grows into a flower, a balloon that fills and empties to breathe along
  with, a lion, a superhero in a cape...), so Bjorn knows what it says
  without reading. The pictures bounce to music.
- 52 lines in your voice: you are loved, you can do hard things, your
  feelings are okay, be kind, you are you, little things to do together,
  and "My turn" cards ("I am brave"): after your voice, a star comes up;
  the child says it too, then taps the star for a cheer.
- Four lines just for Artemis and four just for Bjorn, chosen by the
  child's name on the phone page. With no name set, a puck shows all of
  them.
- No scores, streaks or "come back tomorrow": the cards come in a new
  order each time, every one before any comes again, and nothing is
  saved.
- Grown-ups can hide Kind Words like any other bubble (the phone page's
  app list, or Settings, Show in menu).

**Changed**
- Your voice is packed four bits a sample (about 850 KB for all 52), so
  the program grew from 37.4% to 43.6% of its space.
- The voice memo's doubled "Mistakes help your brain grow" uses the second
  take, as you chose; the picture note read out after "Take a big breath"
  is left out.

**Fixed**
- Nothing this time.

## Update 33 - 23 December 2026: no guilt, a checks guide on the phone page, "puck" not "watch"

From the owner: "I saw one of the pets say "please stay with me" and I
really don't like anything that creates emotional attachment and guilt in
order to keep kids engaged. None of that please." Also: "add your fixes to
the webpage and instructions to make the crash log accessible and all of
the stuff accessible on the webpage for running diagnostics."

**Changed**
- The pet is never lonely or sulking, however long it was left. Its
  "lonely" lines ("I missed you!", "I was lonely", "please stay with me")
  are gone, and so is the shaggier, sleepier lonely look.
- Coming back after time away, the pet just says "hi" (it was "hi ...!
  you came back!"), and it is never hungrier, thirstier or more bored than
  halfway, so nothing greets the child as neglected.
- No buzz when a need runs low: the coloured rings on the buttons show it
  when the child looks. Buzzes stay for timers and visits.
- Kinder everyday lines: "I love you!", "you're my best friend", "let's be
  friends forever", "you're the best" and "I'm glad you're here" replaced
  with things about the pet's day; "please" taken out of asking for food,
  water and a diaper; "I'm bored..." is "want to play?"; the Christmas
  surprise says "Merry Christmas!".
- Phone page: a new "Checking the watch" card at the top of the checks
  says which card to use for a crash, slowness, the battery or taps, and
  where to see the puck's update. The Watch log card moved up next to it.
- Everything people read says **puck**, not watch (the owner: "It's
  called a puck for my project not watch"): the puck's own screens ("Puck
  log", "This puck has"), the phone page ("Checking the puck", "Connect to
  the puck"), the install page (now titled "Install the Kids Puck"), the
  guide and the README. The M5Stack StopWatch keeps its name, and "watch
  me" (the pet showing a trick) is still a verb.

## Update 32 - 23 December 2026: the time in capitals

From the owner: "Why is the written time all lowercase? Would look better
with a capital letter start of each word".

**Changed**
- The clock's written time starts each word with a capital: "Six
  Forty-Five", "Three Oh Five", "Seven O'Clock".

## Update 31 - 23 December 2026: the pet crash fixed, every check in one place

From the owner: the pets crashed and reset on every action, the Watch log
"isn't recording and allowing download", Show said "unknown parent
command", and "the menu isn't organized under settings to have all of the
system checks including watch log, battery, speed etc all in one spot".

**New**
- Settings, System checks now has everything: **This watch has** (the
  update number on the watch), **Watch log**, **Speed check**, **Battery**
  (how full, as on the Battery page), **Battery test**, **Touch check**
  and About.
- **Speed check on the watch**: the Watch log's third page (a tap moves
  Now, Last crash, Speed), and its own row in System checks. It shows the
  slowest moments since the start, as the phone page's Speed check does.
- Phone page, Watch log: a **Copy** button (paste the log into a message
  when Download does nothing on the phone), and Download and Copy now
  read the log and the speed check from the watch first, so one tap is
  enough.

**Fixed**
- **The crash when opening the pet or cracking the egg** ("froze
  (watchdog)"). The Watch log's crash record from update 30, matched to
  the program, showed it: sounds are made in the background on the
  watch's second processor, and a long one (a song) kept that processor
  so busy that its own housekeeping never got a turn. The watch's safety
  check took that as a freeze and restarted it. The background job now
  takes turns with the housekeeping. The tune maths also took a slow road
  for its high notes; it now takes the quick one (the sounds come out the
  same).
- The Watch log's crash record came back with "before it" empty. The log
  is now kept in two kinds of memory that survive a restart, and read from
  whichever has it.
- The phone page said only "Unknown parent command" when the watch has
  an update older than 29, which has no Watch log. It now says the watch
  has an older update and to install the latest. (That reply means the
  watch that answered was not on update 29 or 30.)

## Update 30 - 22 December 2026: room for much more, bigger bubbles

From the owner: "can you change the partition sizes so we maintain the
stored settings but increase usable space?" and "tub bubbles need to be
bigger ... the small ones are tiny targets to hit with your fingers".

**Changed**
- **Much more room for pictures and features.** The watch's 16 MB of
  storage was split into two 6.25 MB program areas (the second only for
  updates over the air, which the Kids Puck never uses), an unused 3.4 MB
  file area, and the small areas at the start. Now there is one program
  area of 13.9 MB, plus 2 MB kept free for later (a bigger settings
  store, saved drawings or longer logs, the owner's idea): the program
  uses 37.4% of its area (it was 83% of the old one), so about 8.7 MB is
  free in place of 1.1 MB. The area that holds
  the saved settings, pets, PIN and names, and the one that says which
  program to start, stay exactly where they were and the same size, so
  installing this (with "Erase device" unticked) keeps them. Untested on
  a watch.
- **Bigger bath bubbles**, about 1.6 times as big, and a tap pops the
  nearest bubble from a little further away.

## Update 29 - 22 December 2026: crash fix, Watch log, turning off, deeper bath

From the owner, trying update 27: "It crashed while testing the bath
bubble pop", "The puck keeps resetting" (the start screen said "Last
restart: froze (watchdog)"), "the press and hold of both top buttons isn't
working to sleep", "the bathtub doesn't cover the pets feet", and "a
background log running to watch for crashes", "webpage downloadable as
well as something you can pull up on the watch".

**New**
- **Watch log.** The watch keeps a running note of its last 24 moves (what
  opened, each sound, the speaker and microphone switching, bubble pops,
  turning off, and every 20 s an "ok" with the free memory) in memory a
  crash can't wipe. After a crash or a freeze, the next start saves that
  note with the crash's details (which part of the program, and where),
  and the start screen says "Saved: Settings, System checks, Watch log".
  - On the watch: Settings, System checks, **Watch log**. Two pages, a tap
    swaps them: what it is doing now (newest first) and the last crash.
    Drag to scroll.
  - On the phone page: a **Watch log** card with Show, **Download** (a text
    file to send Claude) and "Forget the crash".

**Fixed**
- **Restarting while popping bath bubbles.** Each new sound turned the
  speaker off, the microphone on and off again, and the speaker back on,
  within a few thousandths of a second; popping quickly did that over and
  over, the likely cause of the freezes. The speaker now stays on between
  sounds and hands back to the microphone after 0.6 s of quiet. A sound
  still being made is no longer played half made.
- **Both top buttons not turning it off.** Before sleeping, the watch
  waited for both buttons to read "let go" with no time limit; now at
  most 3 s. While asleep, the buttons' sensing is kept powered so it
  can't wake straight up again. Each step of turning off goes in the
  Watch log, so if it still fails the log says where. Untested on a
  watch.
- **The bath tub covers the pet's feet.** The pets drawn from pictures
  (Paws, Lady, Timber, Woodies) get a lower, deeper tub, with the bubbles
  lower to match; Dusty's tub is deeper too.

## Update 28 - 22 December 2026: tidier grown-ups' Settings, an Updates page

From the owner: "consider the most logical and organized menu layout and
grouping for everything in the settings section", "Instead of checks it
should be system checks", "I don't want all the crew stuff on the kids
puck", and an Updates page for the Kids Puck like the Party Puck's.

**New**
- **Updates page** on the website (`kids/updates/`): every update in this
  changelog, newest first, each a box you tap to open (the newest three
  start open; a link ending in `#update-N` opens that one). GitHub makes it
  from this file every time the site is published, so it never needs
  editing by hand. Linked from the loading page ("What's new: every
  update") and the grown-ups' phone page. Made by
  `tools/make-updates-page.py`, a copy of the Party Puck's.

**Changed**
- **Settings is grouped by topic.** The grown-ups' Settings (code 1983) is
  now nine rows: Brightness, Screen, Sound, Pet, Safety, Battery and
  power, Connections, Extras, System checks. Each opens a short page with
  its own switches, in place of one long Features list:
  - Screen: Theme, Background, Colours, Clock, Start with, Show in menu;
  - Sound: Sounds, Loudness, Buzz, Ear warnings, Silent;
  - Pet: which pet, its name;
  - Safety: Lost screen, Lost lock, Auto-lock;
  - Battery and power: the battery now, Battery saver, Fast charge, Radio
    always on, Turn off;
  - Connections: Bluetooth, Wi-Fi;
  - Extras: Flashlight shortcut, New Year countdown, Easter eggs;
  - System checks: Touch check, Battery test, About.

  Holding A goes back to the row you came from. Every setting keeps its
  saved value and its phone command.
- **No crew things from the Party Puck.** Crew sync (one watch changing
  the other's screen), swarm cues, follow the leader and the water
  reminder are gone from Settings and stay off, even if they were on
  before. A dropped watch still shows If Lost and tells the phone, but no
  longer pops up on the other child's watch. Pet visits and playing
  together are unchanged.

---

## Update 27 - 22 December 2026: bedtime with your pet, clock pages, turns itself off

From the owner: "bed could be specific to their pet whichever is selected.
Bathe, brush teeth, read book, bed, count sheep", "the tooth brushing could
just be a toothbrush on the face of the pet", "the whole thing should have
a time-out where no activity or physical movement for like 10 minutes it
turns off", "the first log in to the pet app each day can have a wake
scene", "Timers should be an extra tab under clock", a digital clock and a
calendar, "single click a or b to scroll left or right and double click a
OR hold to go back", Valentine's being slow, and showing the watch's
Bluetooth code on the clock in place of the child's name.

**New**
- **Bedtime** (first in the Bedtime group, moon and pet bubble): a bedtime
  routine with whichever pet lives on the watch, in its own pictures.
  1. **Bath**: the pet sits in a little clawfoot tub with soap bubbles
     round it; tap the bubbles to pop them.
  2. **Brush teeth**: a toothbrush scrubs at the pet's own mouth and foam
     grows; rub the screen or wiggle the watch to brush faster. Five stars
     fill in. About 4 to 8 seconds: a quick game, not real brushing.
  3. **A story**: three pages ("The moon came out and yawned a big
     yawn", "The stars sang a soft little song", "Sweet dreams, <pet>");
     tap to turn, or they turn by themselves.
  4. **Bed**: the pet's own bedtime (Lady jumps onto her quilt, Timber to
     his bed, Woodies to his pillow, Paws to the lap, Dusty to its nest).
  5. **Count sheep**: Sleepy Sheep opens by itself.
  Every step moves on by itself if nobody touches anything.
- **Clock pages**: the clock is now a row of pages, with dots at the
  bottom showing which one: the clock, a **digital clock** (big rainbow
  numbers, blinking colon, the day and date), a **calendar** (this month,
  today in a gold circle, holidays and birthdays marked with dots),
  **Timers** and the **Stopwatch**. Swipe left or right, or press A and B.
  A tap on the clock, digital clock or calendar opens the home screen.
- **Turns itself off**: after 10 minutes with no taps, no buttons and the
  watch lying still, it shows a sleepy moon, "Going to sleep", "tap to stay
  awake" and a ring running out for 20 seconds, with a yawn; then it turns
  off. While resting (screen lock) it goes after 2 minutes. It stays on
  for a running timer, a visit, both buttons held, and the battery test.
  During the screen lock the screen is also dim (20%, 40% for a few
  seconds after a tap or button), so it saves battery until it turns off.
  The phone page has a "Turns itself off" card: 5, 10, 20 or 30 minutes,
  or never. Turning back on is the same as before: hold both top buttons.
  The start screen then says "turned off by itself (nobody using it)".
- **Good morning**: the first time the pet screen opens each day (after
  5 am), the pet is still asleep under its blanket for a moment, then
  yawns "good morning!" and the sun comes up. It doesn't wake up by
  itself when nobody is looking.
- **The watch's code on the clock**: until the child's name is set, the
  clock shows the watch's short Bluetooth code (like "3F7A") left of the
  middle, and the watch calls itself "Kids Puck 3F7A" on the phone. Once
  the name is set, the name shows there instead.
- **Picture prompts for ChatGPT** (`BEDTIME-PROMPTS.md`): a bedtime sheet
  for each pet (bath, toothbrush, towel, story, yawn, asleep) and Lady's
  stylized care, play, jumping and kitten sheets. Each one says to attach
  and match the pet's original growth artwork.

**Changed**
- **Buttons in apps**: B is next and A is previous. A double press of A,
  or holding A, goes home (a single press of A used to go home). Holding B
  is still brightness. In a group with one app, a single A does nothing.
  On the clock face, holding A still opens the flashlight.
- **Brush Teeth** is the pet with a toothbrush at its mouth (the bedtime
  routine's brushing step on its own), not the mouth picture with four
  corners.
- **Grown-ups** group has only If lost; Timers and the Stopwatch moved to
  the clock pages.
- The clock no longer shows the name under the time (it is left of the
  middle now) or the small status line.

**Fixed**
- **Valentine's countdown and Holidays page were slow** (about 6 ms a
  frame on the computer, the slowest screen): the hearts are now drawn
  once and kept, 0.2 to 0.4 ms. The big heart in the middle is smaller,
  so it no longer covers the title.

## Update 26 - 22 December 2026: the new pet reveal, a naming question, smoother sounds

From the owner: "For Lady the hatching should have just a bump in the rug
the first couple and then have her peep out. Same for Timber and Woodies, a
closed wiggling box", "remove name your pet as auto and just have it
question would you like to with yes or no", the owner's three redrawn
reveal sheets, and what they found trying the watches: "Name's" over a
visiting pet, a music button that did nothing, lag between presses, a
"Dusty" bubble that should say "Pet", Timber's catch picture, and Brush
Teeth taking too long with too many taps.

**New**
- **The pet reveal** for Lady, Timber and Woodies, from the owner's
  four-frame sheets (`bjorn/`, `timber/` and `woodies/`
  `poses/hatching-reveal.png`). Lady starts fully hidden under her blue
  knitted rug, Timber and Woodies inside a closed box. The first two taps
  wiggle the rug or box with nobody showing; the third, the pet peeks out;
  the fourth, it comes out; a moment later it hatches into its baby
  picture. Every frame is lined up on the middle of the rug's or box's
  bottom edge and sized to the first frame's width, so it wiggles in place
  without jumping or growing (`tools/reveal_sprites.py`).
- **"Would you like to name your pet?"** a moment after the pet comes out,
  with a green tick (yes) and a red cross (no). Yes opens the name screen;
  no keeps the name it has. It asks once, for every kind of pet; Settings,
  Pet name and the phone still name it later. The name screen no longer
  opens by itself.
- **Speed check** on the phone page: the watch keeps its slowest moments
  since it was turned on (a whole screen, drawing, making a sound, the
  speaker and microphone switching on and off), and the card shows them,
  with a line to send to Claude. The first real measurement of the lag.

**Changed**
- **Sounds are made on the watch's second core**, so the screen no longer
  stops while a sound is made (a song, like the dance song, took a good
  part of a second). A sound made once is kept, and the pet screen makes
  its common sounds ahead of time, one at a time.
- **The pet's bubble** on the home screen says **Pet**, with a paw print,
  for whichever pet lives on the watch.
- **Brush Teeth** is one minute (15 seconds a corner, was 30) and starts by
  itself, with no Start button. Each tooth in the corner being brushed has
  a coloured crumb that pops with a "pop!" and bubbles as it is brushed,
  or at once when tapped.
- **Timber's catch** on a visit: he sits and hops for it, instead of the
  picture of him with a ball.
- The old rug and box pictures are gone (the reveal replaces them).

**Fixed**
- **"Name's" over a visiting pet**: the watch sent the default name "Name"
  to its friend. Now it sends the child's name, or nothing (the friend's
  watch then says "a friend"); a watch on an older update that still
  sends "Name" is shown the same way.
- **"hello Name!"** when a pet hatched on a watch with no child's name:
  now "hello friend!".
- **The music button on visits** seemed to do nothing: its song was being
  made on the spot, which froze the watch for most of the dance. Now it is
  made ahead.

## Update 25 - 22 December 2026: Timber the right size on visits, the real touch fix built in

From the owner: "Timber is too small next to the other animals ... mostly
during the visits ... too skinny next to their big bodies", "the website
should load whatever settings were already there ... It's weird it would
just be blank", and the first readings from both real watches through the
phone page.

**Changed**
- **Timber on visits**: for the hug he now sits, with his full chest
  showing, instead of standing up on his back legs, which made him thin
  next to the others. For "catch" he leaps for a disc. On visits, as host
  or guest, he is drawn about 12% bigger, so he matches the cats and
  Dusty.
- **Timber at home** is a little bigger (8%).
- **The phone page fills in what the watch has saved**: when it connects,
  and again when you type a PIN and tap Use, it asks the watch for
  everything and fills in every card: the child's name, screen time,
  screen lock and bedtime times, the pet's kind, name and age, the
  birthdays and countdowns, and the apps. The **Grown-up PIN** card is now
  first, under Connect. If the watch has a PIN and the box doesn't hold
  it, the page says so ("this watch needs its PIN") instead of leaving the
  cards blank. Screen lock times turned off now show as empty.
- **The touch fix**: the average of the two fixes measured on the owner's
  watches (puck 1 t1,0.8376,29.03,0.8709,12.65 and puck 2
  t1,0.8590,25.90,0.8862,13.14) is now every watch's starting fix. A
  watch that has run its own Touch check keeps its own, and "Undo the
  touch fix" goes back to this one. The simulator doesn't use it.

**Fixed**
- Nothing else.

The battery tests from both watches (18-minute stages, so rough), as hours
a full charge lasts, puck 1 / puck 2: screen dark, radio on 5.6 / 2.5;
screen dark, radio off 6.8 / 6.8; bright colours 2.7 / 3.8; pet, radio on
10.0 / 4.8; pet, radio off 8.0 / 10.2. With the radio off the two agree
well; with it on puck 2 drained much faster, so the radio may cost a lot,
but stages this short can't settle it.

## Install pages - 22 December 2026: they ask before erasing

No new firmware. **Fixed**: every install page (B14 friend build, TAP,
Molly's, visualizers, and the Kids Puck) erased the watch on every install,
because the install list said `new_install_prompt_erase: false`, which in
ESP Web Tools means "erase without asking". Now they show an **Erase device**
tick box; leave it unticked to keep the watch's settings, crew name, pet and
saved results.

## Update 24 - 22 December 2026: the phone page hears the watch

From the owner: the phone page showed the battery test and touch cards, but
said "No answer from the watch".

**Fixed**
- The watch's answers to the phone page were mostly lost on the way. It
  sent each answer in small pieces one after another, but the Bluetooth
  part only sent them a moment later, by which time newer pieces had
  replaced older ones, so the phone got scraps. Now every piece is sent
  with its own copy, in bigger pieces where the phone allows, and waits
  for room when the Bluetooth part is busy. This affects every card:
  Today, the pet, screen time, the touch fix, the battery test, birthdays
  and countdowns.

## Update 23 - 22 December 2026: Holidays, Countdown, birthdays; the clock says the time as people do

From the owner: "have things for each holiday. Big ones for kids ... Have a
countdown app ... birthday reminders. Make a bunch of birthday slots ...
the battery symbol is in the face", then "the battery could be to the right
or left of hands instead. Also the ten minutes past isn't really how you say
the time. It's three oh five".

**New**
- **Countdown** (in the Holidays bubble): one thing at a time, soonest
  first: the holidays, the birthdays and dates you add on the phone. A big
  picture (a holiday's own, a birthday cake, or the date's picture), the
  number of **sleeps**, and a little moon for each sleep up to ten, so
  Bjorn can count them. "Today!" with fireworks on the day. Tap the right
  or left side for the next or the one before, the middle to hear it
  (Jingle Bells for Christmas, Happy Birthday for a birthday). The picture
  bounces to the music.
- **Holidays** (in the Holidays bubble): a scene for each big holiday: New
  Year (confetti and fireworks), Valentine's Day (a big heart, hearts
  rising), St. Patrick's Day (a shamrock, gold coins and shamrocks
  falling), Easter (painted eggs), Mother's Day (a flower), Father's Day (a
  tie and stars), the Fourth of July (a red, white and blue star and
  fireworks), Halloween (a smiling pumpkin, friendly ghosts and sweets),
  Thanksgiving (a turkey and falling leaves) and Christmas (a twinkling
  tree and snow). It opens on today's holiday or the next one and says how
  many sleeps until it. Everything floats or falls on its own, jumps on the
  beat, and blows about when the watch tilts; New Year and the Fourth have
  fireworks on the beat. Tap the sides to change holiday, the middle for a
  shower.
- **Birthdays**: up to 24, added on the phone page's new **Birthdays**
  card (a name and a date; each has a Remove button). On the day the clock
  says "Happy birthday" with a pop-up (as before); in the week before, the
  clock shows "Grandma's birthday: 3 sleeps" with a little cake, taking
  turns with the child's name. Phone command `parent <PIN> bday add 12-24
  Grandma`, `bday del <n>`, `bday clear`, `bday list`.
- **Countdowns** card on the phone page: up to 12 dates of your own (school,
  a trip, a visit), each with a picture (school bus, plane, present, sun,
  tent, house, heart, balloon, snowflake or star), once or every year.
  Phone command `parent <PIN> count add 2027-01-06 school First day of
  school` (or `07-15` for every year), `count del <n>`, `count clear`.
- **On a holiday** the clock shows its picture in place of the sun or moon,
  its greeting ("Happy Halloween!") taking turns with the name, and a
  pop-up as the day starts.

**Changed**
- The clock's words say the time the way people read a clock: "three oh
  five", "nine ten", "seven fifteen", "eleven forty-five", "seven
  o'clock" (they were "ten minutes past nine" and "quarter to eight").
- The clock's battery is smaller and sits to the right of the middle,
  beside the hands, instead of under the 12 in the words' way.
- The Christmas bubble is now **Holidays**: Countdown and Holidays first,
  then all the Christmas shows as before.

**Fixed**
- Nothing else.

## Update 22 - 22 December 2026: Woodies the black cat; room to grow; new backgrounds

From the owner: "One more pet": Woodies, the family's black cat, from his
seven sheets and brief (`woodies/WOODIES.md`); then "pare down the
background images ... optimize memory", "remove any that don't look good
behind the watch face", and which backgrounds Bjorn wants.

**New**
- **Woodies**, the family's black cat, as a fifth pet: sleek short black
  fur, tall pointed ears, a long tail and green eyes, in the same painted
  look as Lady, with soft charcoal highlights so he shows on the black
  screen (31 poses from his sheets). Choose him in Settings, Pet (Dusty,
  Paws, Lady, Timber, Woodies) or on the phone's pet card ("Woodies, the
  family's black cat"; phone command `parent <PIN> dusty kind woodies`).
  - He arrives as a kitten in a **cardboard box**: at first just his ears
    and eyes over the edge, then his paws on the edge, then he hops out
    ("tap the box", "he's popping out!").
  - Kitten, juvenile and grown-up from the growth sheet. He sits as a
    picture that bends a little (head, ear twitches, the tip of his tail,
    blinks).
  - **Canned cat food** from his dish (looking, then eyes shut eating,
    then a lick of his lips), and now and then a fish treat. For water he
    hops up on the **bathroom sink** and laps from the faucet.
  - **Slow blink** (one of his tricks, and an idle): his body stays still
    while his eyes go half shut, shut, and open again.
  - **The blep**, now and then when he's left alone: lying relaxed with
    his sleepy half-shut eyes, the tip of his pink tongue peeks out, he
    slow-blinks with it still out, then it goes back in. Body still.
  - On his own he also naps in the sun on the **back of the couch**,
    grooms, stretches, stands to look about, and **meows a lot** (his two
    meows, as Lady's).
  - He doesn't play much: a song is a gentle tap at his yarn and a groom;
    his tricks are a stretch, a slow blink, a meow and a tap at his yarn;
    stroking him gets a **cheek rub** and contented half-shut eyes. Hide
    and seek: find his red yarn ball under a bush.
  - **Bedtime**: he steps onto the pillow and curls up there asleep. The
    kitten walks in and curls up on a small pillow.
  - Visits and play together work with every pet (all 25 pairings
    checked; a hug is his contented half-shut look).
- **Pet backgrounds**: one of each pet (Dusty, Paws, Lady, Timber,
  Woodies) in Settings, Background. The dark pets get their shadows lifted
  and a soft glow so they show behind the clock.

**Changed**
- **More room on the watch.** Paws's pictures are now stored the way
  Lady's and Timber's are (a palette of colours and only the visible part
  of each row): the same pictures in about a third of the space (793 KB
  down to 287 KB).
- **Backgrounds** (the owner's picks): kept Rainbow, Unicorn, Butterfly,
  Mermaid Shell, Garbage Truck, Fire Engine (Bjorn's), Digger, Rocket and
  the Moon, and added the five pets. Taken out: Fairy, Kitten, Puppy,
  Dinosaur and Owl (the owner), Castle, Forest and Night Sky (busy or dark
  behind the clock: the numbers and hands got lost), and six grown-up
  Party Puck pictures (Jellyfish, Moon Jelly, Ornament, Disco Ball,
  Crystal Egg, Fireplace). A watch that had one of the removed backgrounds
  chosen may show a different one; choose again in Settings, Background.
- Settings, Pet now cycles through five pets.

**Fixed**
- Pets with no wings (Lady, Timber, Woodies) no longer say Dusty's moth
  lines ("my wings are sparkly", "I can fly! a little.", "I ate a
  moonbeam").

## Update 21 - 22 December 2026: Timber the dog; Lady's new stylized look

From the owner: "Added another pet", Timber, the family's dog, with six
sheets and a design brief (`timber/TIMBER.md`), then a motion sheet for his
ear perk, head tilt, "ooo" howl and deeper play bow; Lady's new sixth
sheet (bedtime and affection), then Lady "stylized with softer, simpler
fur, bigger green eyes, and more expressive poses".

**New**
- **Timber**, the family's dog, as a fourth pet: mostly black with tan
  brows and cheeks, a cream chest and paws, floppy ears, brown eyes and
  his red paisley bandanna at every age, drawn from his seven sheets (30
  poses). Choose him in Settings, Pet (Dusty, Paws, Lady, Timber) or on
  the phone's pet card ("Timber, the family's dog"; phone command
  `parent <PIN> dusty kind timber`).
  - He starts as a puppy peeking out of a **cardboard box** that wiggles
    more with each tap; halfway there he pops up with his paws on the edge
    ("tap the box", "he's popping out!").
  - He sits as a picture that bends (head turning to look, bobbing to the
    beat, ears, a tail that wags faster when he's happy, blinking, happy
    closed eyes when stroked).
  - **Listening**: when music starts, and now and then on his own, his
    ear bases perk with the tips still floppy, then he tilts his head to
    his own left (your right), torso still, then back. The grown-up uses
    the owner's three keyframes; the puppy bends its own picture the same
    way.
  - **Howl**: one of his tricks, and whenever someone sings with no music
    playing he howls along: first a small lip curl, then the round "ooo"
    with his muzzle up. The trick plays his howl.
  - His foods are **dog food** from his bowl, a **bone biscuit** he
    catches out of the air, and a **carrot** he holds in his paws to chew.
    He drinks from his water bowl. The puppy eats and drinks sitting up.
  - Playing he goes **fetch**: running out, catching the ball, the flying
    disc, carrying a stick back and dropping it. His tricks: paws up to
    hold, the deep play bow, the howl, a disc catch. Dancing is his **wild
    rumpus**: bouncing, the play bow, up on his hind legs. At the disco he
    bounces on the beat. Now and then he stands for a look about, or puts
    his front paws up on the couch.
  - His game: find his **ball** (it peeks out from under a bush); found,
    he dashes for it and comes up with it in his mouth.
  - Hello is a jump up on his hind legs for you to hold his paws.
  - **Bedtime**: grown up, he settles onto his big grey bed and curls up;
    the puppy trots in and curls up on a little one.
  - **Visits** work with every pet: all 16 host and guest pairings checked
    (`previews/timber/every-pet-visiting-every-pet.png`). A watch on an
    older update shows a visiting Timber as Dusty.
- **His voice**: a friendly big-dog **woof** for hellos, **ruff ruff** for
  chirps and giggles, and his **howl** (new sounds 25 to 27, in
  `previews/sounds/`).
- Lady's sixth sheet: a **kitty kiss** when she says hello and for "a big
  hug" playing together, a **cheek rub** when stroked, **nibbling her fish
  treat** from her paw, **curled up** when she naps, and her own hop onto
  the blanket at bedtime.

**Changed**
- **Lady is stylized** (the owner's new pictures): softer, simpler fur,
  bigger green eyes, the same orange coat and white chest blaze. She now
  has 10 pictures: the rug, kitten, young (crouched to pounce), grown-up,
  and the six from sheet 5. Until there are stylized pictures for the rest,
  what she does uses the nearest one, moved: she eats and drinks sitting up
  (food and water now go to her mouth, as with Paws), springs from her
  crouch for leaps and pounces, asks and meows with the kiss picture, and
  both ages hop onto the blue blanket at bedtime. The realistic sheets stay
  in `bjorn/` unused, and update 20's previews are in
  `previews/lady/update-20-realistic/`.
- One picture tool for both pets, `tools/pet_sprites.py lady|timber` (was
  `lady_sprites.py`); Lady's and Timber's pictures share one format
  (`src/patterns/SheetSprite.h`). Timber's are mostly black on a black
  screen, so his cut-outs get a faint rim of light and his darkest fur is
  lifted a little.
- Lady's and Timber's pose state is shared in the code (only one shows at
  a time), and the checks that used to mean "a cat" now mean "a pet drawn
  from pictures" where a dog belongs too (hide and seek, food to the mouth,
  name labels on visits). Only the bedtime purr stays for cats.

**Fixed**
- Tapping Lady's rug or Timber's box said "*crack*", as for an egg; now
  it's "*wiggle*" for the rug and "*rustle*" for the box.

## Update 20 - 22 December 2026: Lady, Bjorn's cat; roomier visits; a phone page that shows what happened

From the owner: Bjorn's pet from his pictures, "make all the same kinds of
edits you made for Artemis's pet", "give her 2 different meows. Standard
and hello", "make sure you have the interactions mapped between all
combinations of pets so all 3 are viable options"; on visits, "swap the
single pet controls for the shared pet controls"; and on the phone page,
"it doesn't show up on the app. The app should show when there is an
error" and that a button should show it has been pressed.

**New**
- **Lady**, Bjorn's own pet: an orange house cat, lighter as a kitten and
  darker grown up, with a white chest blaze and green eyes, drawn from his
  six picture sheets (30 poses). Choose her in Settings, Pet (it now goes
  Dusty, Paws, Lady) or on the phone's pet card ("Lady, Bjorn's orange
  cat"; phone command `parent <PIN> dusty kind lady`).
  - She starts under a **rug** that wiggles more with each tap, then pops
    out ("tap the rug", "she's coming out!").
  - She sits as a picture that bends smoothly (head turning to look,
    bobbing to the beat, ears twitching, tail swishing, blinking, happy
    closed eyes and a blush when stroked), like Paws.
  - For what she does she **changes pose**, one pose dissolving into the
    next: eating cat food from her bowl, drinking from her water bowl (a
    kitten drinks milk), asking for a treat with a paw up, purring with her
    eyes shut when stroked, a meow, yawning when sleepy, and on her own
    every so often licking her fur, stretching or looking about. Playing,
    she bats her toy mouse and reaches up for the ball; dancing she puts
    out a paw to the left, then the right; at the disco she jumps on the
    beat; her tricks are a leap, a pounce, a stretch and a catch.
  - Her foods are **cat food** and a **fish treat** (the food and water
    fly from their buttons into her bowl).
  - Her game is **pounce**: find her toy mouse (its pink tail peeks out
    from under a bush); found, she crouches, springs and lands on it.
  - **Bedtime**: she crouches, jumps off the top of the watch, lands on the
    bed and curls up asleep on the blue quilt over Bjorn's legs, purring.
  - At home she sits on the cushion of her cat tower.
- **Two meows**: a plain "mee-ow", and Lady's two-syllable "mow-mow" that
  sounds like "hello", used when she greets you. Hear them:
  `previews/sounds/23-meow.mp3` and `24-hello-meow.mp3`.
- **Every pet with every pet**: Dusty, Paws and Lady can each visit and
  play with any of the others, or with one of their own kind. A visiting
  Lady joins in hug, catch, dance and bubbles with her own poses.
- Phone page: it says which update the watch has, and a box shows any
  error the watch sends back (or "No answer from the watch" after 6
  seconds). Every button dims with "..." while it waits and shows a tick
  when the watch answers.

**Changed**
- **Visits have more room** (the owner's idea): while friends are together
  the four play-together buttons (hug, catch, dance, bubbles) take the care
  buttons' place at the bottom, so the top is free for the disco ball and
  games, and both pets are drawn bigger. The disco ball now works with a
  guest too, and the guest hops to the beat with its host. Away, the
  thought bubble is bigger.
- A visiting cat's owner's name sits beside its head, not on it.
- The watch's status line to the phone now ends with its update number.

**Fixed**
- **"Show the touch fix" and "Show the battery test" seemed to do
  nothing.** On a watch older than update 18 (touch) or 19 (battery) the
  watch answered with an error, but the next line it sent wiped it off the
  page. The page now keeps the error and explains that the watch needs a
  newer update from the loading page.

## Update 19 - 21 December 2026: longer battery, and a battery test

From the owner: "We also need to analyze for what's pushing the battery down
fastest. Can you estimate or do we need a monitoring code running in the
background to pull data to work with?" and "build the battery update".

**New**
- **Battery test** (Settings, then tap Battery, then Start). Charged and
  unplugged, the watch runs five parts of 20 minutes each (1 hour 40 in
  all) and times how fast the battery falls in each: screen dark with the
  radio on, screen dark with it off, bright colours, the pet with the radio
  on, the pet with it off. At the end it shows about how many hours a full
  charge would last doing only each one. A tap shows how far it has got;
  A stops it. Plugging in pauses it (that part starts again once unplugged).
  The results are saved, and the phone page's new **Battery test** card
  shows them in a table ("Show the battery test", phone command
  `parent <PIN> battery`). The watch can read its battery's voltage but not
  the current, so this is the way to measure it.

**Changed**
- **The radio is off unless it is needed.** It used to stay on all the
  time, and it is likely the biggest drain. Now it runs on the pet screen
  (for visits), in Sleepy Sheep, in the crew apps, and when a watch is lost.
  Features, "Crew messages" is now **Radio always on**, off on every watch
  (a new setting, so it starts off even where it was on). Turning it on
  brings back the old way.
- **Calm screens draw fewer pictures a second.** The clock, the rest screen
  and the menus drop from about 60 to 20 frames a second once nobody has
  touched the watch or pressed a button for a second; a touch brings full
  speed straight back. The pet, games and light shows are unchanged.
- Settings, Battery now says "tap for the battery test".

## Update 18 - 21 December 2026: read a watch's touch fix, and a built-in one for every watch

From the owner: "Is it possible to do the touch check and fix mapping on one
device and then have you read it and apply a basic change on touch mapping
through all updates? You can leave the map fix there but if we set the
baseline fix that would be great."

**New**
- **Show the touch fix**: a new button on the phone page's Touch card. It
  shows the watch's touch fix as a short line ("t1,...") and whether it
  came from that watch's own Touch check. Phone command
  `parent <PIN> touch`.
- The Touch check's result screen also shows that line, under "... was N px
  off", so it can be read off the watch or photographed.
- **A built-in touch fix** for every watch (`kBaseline` in
  `src/app/TouchFix.cpp`), used until a watch does its own Touch check.
  It is empty (no correction) until the owner sends a line from a real
  watch; then it goes in with the next update.

**Changed**
- "Undo the touch fix" now goes back to the built-in fix (forgets the
  watch's own), not to no correction at all. Until the built-in fix is
  filled in, that is the same thing.

## Update 17 - 21 December 2026: play together on visits, disco party, swipe the egg, the kids' own pictures

From the owner, after a visit between the two watches: "the dusty egg is
harder to swipe open"; "once one pet went over to visit with the other pet,
no new menu popped open to facilitate interactions ... I would think that
there would be an interaction button of some kind"; "a button that allows
it to listen to ambient noise and respond to music ... like a strobe disco
ball that drops down ... if the kids are singing or listening to music";
and "forest was just green and there was not a garbage truck".

**New**
- **Play together on visits.** While a pet is visiting, both watches show a
  row of four picture buttons at the top: a **hug** (heart), **catch**
  (ball), a **dance** (notes) and **bubbles**. Either child can tap one, and
  both pets act it out at once: they run together and hug with hearts
  floating up, throw a ball back and forth (each catcher hops), dance side
  to side to Twinkle Twinkle with coloured lights, or watch bubbles float
  up and pop. The host's watch shows both pets; the watch whose pet is away
  shows it in the thought bubble over the nest. Playing counts as play for
  both pets (the guest's own watch hears of it). New in the pet radio
  (beacon version 3): `plays` and `play`, `PetLink::playTogether`,
  `togetherStarted`, `visitOn` (tested).
- **Disco party.** A small disco ball at the top of the pet screen. Tap it
  and the disco ball drops down on its string, spins and glitters, and
  throws coloured spots of light round the screen that flash on the beat.
  The pet listens: it dances and hops to music, and when someone sings (a
  voice with no beat) it sings along, mouth open, with notes floating up.
  Tap the ball again to stop; it goes back up by itself after a minute and
  a half of quiet. The pet keeps its chirps and chatter to itself
  meanwhile, so the microphone keeps listening.
- **The kids' own pictures as backgrounds**: Rainbow, Unicorn, Fairy,
  Butterfly, Castle, Mermaid Shell, Kitten, Puppy, Owl, Dinosaur, Forest,
  Night Sky, Garbage Truck, Fire Engine, Digger and Rocket (the 16 pictures
  in `art/originals/`, kept as received), in Settings, **Background**, right
  after the plain colours. Each moves gently (bobbing, swaying, twinkling,
  fireflies in the forest, bubbles rising from the shell) and is dimmed so
  the clock reads over it. `tools/art_to_header.py` (from the Party Puck)
  makes them.

**Changed**
- **The egg cracks with swipes too**: rubbing or swiping across it counts,
  a crack each good swipe, as well as taps. Dusty's and Paws's eggs alike.
- The plain colours "Forest" and "Night Sky" are now called **Leafy** and
  **Midnight**, so they aren't mixed up with the new Forest and Night Sky
  pictures. A watch set to a picture background before may show a
  different one after updating (the list grew); pick it again in Settings.
- When a friend's pet visits, its owner's name sits a little lower, clear of
  the new play buttons; the thought bubble over the nest sits a little
  lower and smaller.
- The simulator: `STOPWATCH_SIBLING_EVENTS` takes `play:<0-3>@<s>`, and
  `STOPWATCH_SIBLING_KIND=1` makes the pretend sibling's pet Paws.
  `tools/record-video.sh` pads the sound with silence, so a video no longer
  stops when the last sound does.

**Fixed**
- A visit gave the children nothing new to do together (only the care
  buttons and a pat): now the play buttons.

## Update 16 - 21 December 2026: Paws, Artemis's own pet; level water; clearer bedtime apps; "yes!" sounds

From the owner: Artemis's answers for her own creature (`artemis/PAWS.md`
and her two concept pictures), then "your wings could use some work and the
eyes and face are kind of flat emotionally - should look cute and happy",
then "you're using the paws art too literally ... make it smoother". And,
after trying the watch: the fish tank water isn't level, the green light
stays on when the top buttons put it to sleep, the bedtime apps aren't
clear, and the "right!" sounds don't sound like a yes.

**New**
- **Paws**, Artemis's own pet: a cute black, orange and white calico cat
  with black crow wings, made from her concept pictures (kept as received
  in `artemis/`; `tools/paws_sprites.py` turns them into watch pictures).
  Choose it in Settings, **Pet** (Paws, or Dusty the moth), or on the phone
  page's pet card. It is the same pet underneath: feeding, growing up,
  tricks, games, visits, bedtime.
  - Its egg is white with black freckles, in its nest.
  - Baby: green eyes, short whiskers. Growing up: bigger, with longer
    whiskers. Grown-up: blue eyes, tufts on its ears, big crow wings.
  - It moves: the head tilts toward what it's looking at and bobs to the
    beat, the ears twitch, the tail swishes, the wings flutter (wide when
    it's excited), the jaw chews, and the eyelids blink, droop when it's
    sleepy and close in a happy smile with a pink blush when it's stroked.
    The pictures bend smoothly (a soft "rig" for each pose), with no cut
    lines.
  - Its food: pineapple, pepperoni and a cat food hoagie. It drinks water.
  - Its game, **Find the Yarn Ball**: it hides the ball in a bush and
    looks at the right one ("follow my eyes!"); find it and Paws pounces
    on it and purrs.
  - Bedtime: it flaps its wings, flies off the edge of the watch, and is
    found curled up asleep on a lap on a starry pillow, purring.
  - Grown up, it says "I'm all grown up!". A visiting friend's pet shows as
    whatever creature it is (Paws or Dusty).
- **A "yes!" sound** (two bells going up, the second ringing on): when an
  app opens from the picture menu, each corner done in Brush Teeth, and
  each sheep counted.

**Changed**
- **Right-answer sound**: the fanfare is now bells running up to a high
  ring that rings on (the owner: it should have "that uptick ring at the
  end"). Copy Me plays it too when a tune is copied right (was a sparkle).
- **Sleepy Sheep**: sheep cross in 2.6 seconds (was 5), slowing a little
  as it settles. A tap now hurries the sheep over the fence with a big hop
  (and a shooting star). Until the first tap a soft ring round the sheep
  says "tap me". Each counted sheep gets a soft ding and its number swells.
- **Brush Teeth**: a big toothbrush now always scrubs on the glowing teeth,
  so it's clear where to brush. It scrubs faster while the arm moves, and
  grows and wiggles harder when the arm stops.
- **Fish Tank**: the water stays level with the ground however the watch
  is turned, sloshing a little as it settles; upside down, it falls to the
  other side. Lying flat, it stays as it was. Food sinks straight down,
  bubbles rise straight up and the seaweed floats up.

**Fixed**
- Fish Tank: the water tipped the wrong way, and only a little.
- Asleep after holding both top buttons, the green light stayed on (the
  power chip's light), which the owner knows drains the battery. The light
  is turned off now, and so are the speaker, microphone, motion sensor and
  side socket before it sleeps. The watch still has to keep its power chip
  on so a top button can wake it; how much the battery lasts asleep is not
  measured yet.

## Update 15 - 21 December 2026: a rescue for the restarting watch, the child's name from the phone

From the owner: after installing update 13 "it keeps resetting... after like
a second it reboots. It won't connect to the Bluetooth app or computer to
program either." And: "The website needs to have a naming function to name
the Bluetooth and device name and device needs to have the kids name on the
screen."

The cause of the restarts is not known yet: the watch went from update 5
straight to 13, so everything from updates 6 to 13 met a real watch at
once. This update takes out or guards each new thing that runs at start.

**New**
- **Child's name on the phone page** (its own card at the top): sets the
  name shown on the clock, and the watch's Bluetooth name becomes "Kids
  Puck" and the name ("Kids Puck Bjorn"), changed at once. Phone command
  `parent <PIN> name <name>`; the status line ends `|name=...`.
- Bluetooth is "Kids Puck" until a name is set (was "Kids Puck Name").

**Changed**
- The name on the clock shows from the start (no "tap for games" first)
  and big, smaller for long names.

**Fixed (the restarts, not yet confirmed on a watch)**
- Woken by the top buttons, the watch now simply starts. Update 13 went
  back to sleep unless both were held a second, which could loop.
- The hold that wakes it can't turn it straight off again: a hold counts
  only once both buttons have been let go since it started.
- No background sound warm-up at start (from update 12); each sound is made
  when first played, as in update 5.
- The side socket's power goes off after start the Party Puck's way (proven
  on a watch), not during start.
- A safe start (after a start that didn't finish, or holding the top left
  button at power-on) now also turns the buzz off.
- The top buttons can't turn the watch off in its first 15 seconds.
- The start screen always says why the watch last restarted ("power on",
  "woke from sleep", "restart", ...), not only after a crash, and "Last
  time: turned off by both buttons" (or "by Settings") when that is how it
  went off. It shows four lines now, so that fits; the safe start line is
  one line ("Stopped at the first seconds: safe start").

## Update 14 - 21 December 2026: no help button

From the owner: "You can remove the call for help function on these. That
way the help and off won't confuse. They don't need it."

**Changed**
- **No help button.** Holding both top buttons only turns the watch off
  now (4 seconds); letting go early does nothing. The "Help button" switch
  is gone from Settings, Features, and a help switch saved from before is
  ignored.

## Update 13 - 21 December 2026: turn off with the top buttons, bedtime, backgrounds, naming the pet

From the owner: keep Breathe and Meditate; the grip case covers the power
button, so "I want the power button functioning as normal and some other
top button combination to turn off and on"; fast charge from the Party
Puck; backgrounds and colours like Molly's watch, with pictures for kids;
sleep and wake times for the pets and screen lock times for grown-ups,
with the watch looking sleepy at bedtime and Dusty sleepy too; name the
pet when it hatches and change the name later.

Why Sleepy Sheep and the lullaby still open the flashlight on the watch:
the loading page still installs update 5, where Bedtime was the
flashlight. Sleepy Sheep has been in Bedtime since update 7. They reach the
watch once updates 6 to 13 are put on the loading page.

**New**
- **Turn off and on with the two top buttons.** Hold both top buttons for
  4 seconds: a ring fills round a moon, "Zzz", a long buzz, and the screen
  goes dark when you let go. To wake it, hold both top buttons together
  for a second. The power button still works as it always has.
- **Fast charge** (Settings, Features, off at first), from the Party Puck:
  charges faster while the screen stays dim (40% at most). Settings,
  Battery says "fast charging" while it does.
- **Background** (Settings): black, five colours (Night Sky, Grape, Ocean,
  Bubblegum, Forest) or seven moving pictures, dimmed behind the clock and
  the menus: Moon, Jellyfish, Moon Jelly, Ornament, Disco Ball, Crystal
  Egg and Fireplace (from the Party Puck's living art). Light shows and
  games stay on black.
- **Colours** (Settings): Rainbow, Pink, Sky Blue, Mint, Purple, Orange,
  Teal or Gold for the clock's words and numbers and the menu titles.
- **Pet bedtime** (on the grown-ups' phone page, its own card): a time to
  go to sleep and a time to wake. At bedtime the clock turns night blue
  with twinkling stars, a sleepy moon, floating Zzz and "Sleepy time".
  Dusty curls up and sleeps; woken, it yawns and nods off again after
  about 25 seconds; in the morning it wakes with "good morning!" and the
  sun comes up. Phone command `parent <PIN> bedtime 19:30 07:00` (or
  `off`). Until it is set, bedtime follows the screen lock times.
- **Name your pet**: five seconds after the egg hatches, a keyboard opens
  with "Name your pet". B saves the name, A keeps "Dusty". Rename it any
  time in Settings, Pet name, or on the phone page (the pet card's Name
  box, `parent <PIN> dusty name <name>`). Its book, "where's ...?" and the
  phone page use the name. Starting again from an egg clears it, so the
  new one is named when it hatches.
- `CREATURE-QUESTIONS.md`: questions for Bjorn and Artemis to design their
  own pets. `art/originals/README.md`: a ChatGPT prompt for kids' pictures
  (fairy, garbage truck, forest and more), and where to upload them.
- Tested: fast charge (4 tests) and bedtime (2 tests), 471 in all.

**Changed**
- **Meditate** is back in Bedtime (after Brush Teeth, Sleepy Sheep and
  Breathe); its last word is "Well done!".
- Holding both top buttons for help now calls for help when you let go
  between 2 and 4 seconds; past 4 seconds it turns the watch off instead.
- Settings, Turn off now goes to the same sleep as the button hold, and
  says "Hold both top buttons to wake".
- The phone page's "Quiet hours" are called **Screen lock times**; the
  Dusty card is now "The pet" and shows its name.
- The phone status line has the pet's name and the bedtime.

**Fixed**
- Nothing new; see update 12 for why the watch still shows the old menus.

## Update 12 - 21 December 2026: a kids-only clean-up, smoother and faster, six new shows

From the owner: bring over what the Party Puck has that the kids need, take
out anything not for children (Bounce Sesh was still in Games), make
everything load and run smoothly, and fix Copy Me ("says I was getting
things wrong even when I was tapping the right ones") and the slow Picture
Words game.

Why the Banana was still there and the screen calibration missing: both
were done in update 6, but the loading page still installs update 5. They
reach the watch once updates 6 to 12 are put on the loading page.

**New**
- From the Party Puck, in **Christmas**: **Snowman Globe** (101: shake the
  watch and the snow swirls, then settles and piles up on the snowman),
  **Holly** (102) and **Candle** (103), two calm pictures that sway
  gently when the watch tilts.
- From the Party Puck, in **Pretty Lights**: **Koi Pond** (106: fish
  circle under lily pads and swim to your finger), **Firefly Jar** (105:
  fireflies that fall into step with the music) and **Liquid Light** (104:
  glowing liquid that stays level when the watch tilts and sloshes on the
  beat).
- **Your child's name on the clock**, in a colour of its own, so Bjorn's
  and Artemis's watches are easy to tell apart (the name typed on the
  watch; nothing shows until one is set).
- **Settings, Turn off** (tap twice). A press of the power button starts
  the watch again. Settings is behind the code, so only grown-ups can.
- Tested: the Party Puck's tests for the snow globe, the sway, the slosh,
  the jar and the koi come too (29 more tests, 465 in all).

**Changed**
- **Faster**:
  - the pictures in Picture Words, Numbers, Dusty's book, its trick star
    and the Sleepy Sheep moon are painted once and kept, not repainted
    every frame (Picture Words takes about a thirtieth of the time it did
    per frame, on the computer);
  - Dusty's fur and wings are painted in 2 x 2 squares (Dusty takes about
    a quarter of the time it did per frame, on the computer; it looks the
    same, a touch softer);
  - every sound is made ready in the background when the watch starts, on
    its second core, so opening Sleepy Sheep or getting a right answer no
    longer stalls while a song or a cheer is made.
- **Only things for children** (the owner: "make sure only appropriate
  things are on here"):
  - Bounce Sesh is gone from Games (now "Tilt, shake, dance, catch");
  - Triple Moon and Healing Aura (two of Molly's spiritual shows) are gone
    from Pretty Lights; Rose Bloom and Golden Spiral stay;
  - the kids' watches have their own crew channel, "KIDS", so they never
    hear a grown-up's Party Puck notes, cues or follow-the-leader. A watch
    still on the old "B14" moves over by itself;
  - the New Year pop-up says "HUGS ALL ROUND" instead of "MIDNIGHT KISS";
  - the lump of coal says "Oops!" and "Pass it on next time!";
  - the grown-up shows that were still in the code but in no menu (Box,
    Krampus, Grinch Heart, Ho Ho Ho's, Leg Lamp) are deleted;
  - Settings, Features: "Party mode auto-lock" is now "Auto-lock".
- Christmas starts with Snowman Globe, Holly and Candle; Pretty Lights is
  Fish Tank, Koi Pond, Firefly Jar, Liquid Light, Rose Bloom, Golden
  Spiral, Fireflies, Bees, Mood Ring.
- Crew radio: Snowman Globe goes out as Tumble, Holly as Light Strand,
  Candle as Yule Log, Liquid Light as Plasma, Firefly Jar as Fireflies,
  Koi Pond as Star Field.
- For checking speed: the simulator writes each show's first, average and
  worst frame times with `STOPWATCH_BENCH=<file>`.

**Fixed**
- **Copy Me marked right taps wrong.** On a slow frame the watch could
  skip a note of the tune, so the tune it played was not the one it
  checked. Every note now always plays, taps are ignored for a quarter
  second after the tune (so a tap during the last note doesn't count),
  and the nearest pad wins instead of the last one near the finger.
- Picture Words and Numbers were slow (see Faster above).

**Not beat-reactive, on purpose:** Holly and Candle, like the Party
Puck's, are calm pictures with a slow shimmer and sway. The other four
new shows follow the beat.

**Not tried on a real watch yet:** Turn off, the sounds made in the
background, and the new shows' frame rates.

## Update 11 - 17 December 2026: brushing teeth, a battery on the clock, a fish tank

From the owner: "Do the tooth brushing, battery picture and fish tank"
(three of the ideas suggested after the research review).

**New**
- **Brush Teeth** (99), first in **Bedtime**: two minutes of brushing with
  Dusty. Tap the big toothbrush to start. A picture of a mouth shows which
  corner to brush: its teeth glow in that corner's colour and turn from
  cream to sparkling white over 30 seconds. A rainbow ring round the edge
  fills up over the two minutes. Dusty brushes its own teeth at the top,
  foamier and faster the more the watch moves (worn on the brushing arm),
  and a little wiggling toothbrush appears by the corner if the watch has
  been still for 4 seconds. A chirp and a quick buzz move on to the next
  corner; Twinkle Twinkle plays all the way through. At the end: a
  fanfare, two buzzes, a big gold star and the number of stars earned so
  far (kept, key "brushStars"). No words needed. The timer keeps going
  even if the watch is still, so it works on the other wrist too.
- **Fish Tank** (100), first in **Pretty Lights**: six bright, smiling fish
  in a round tank with sand, pebbles, a starfish and swaying seaweed. Tilt
  the watch and the water tips and sloshes back. Tap to drop food flakes:
  the fish race for them, crunch, and show a little heart. Bubbles rise
  all the time and stream up on every beat of the music; the fish glow and
  the surface ripples on the beat.
- **A battery on the clock**: a little battery picture between the 12 and
  the words, green over half full, orange, then red and blinking at 20% or
  less, with a lightning bolt while charging. Pictures, so Bjorn can tell
  when it needs charging. Simulator: `STOPWATCH_BATTERY=<percent>`, with a
  `c` on the end for charging.
- Tested: the brushing timer (`fx/brush.h`, 7 tests) and the fish, food
  and water (`fx/fishtank.h`, 9 tests: fish always eat all the food, never
  leave the tank in two minutes of tilting from 30 starting points, the
  water sloshes past and settles).

**Changed**
- Bedtime is Brush Teeth, Sleepy Sheep, Breathe; Pretty Lights starts with
  the Fish Tank.
- On the crew radio Brush Teeth goes out as the Clock and the Fish Tank as
  Fireflies, like the other kids' apps.

**Not beat-reactive, on purpose:** Brush Teeth, like Sleepy Sheep and the
Clock, is a calm routine timer and keeps the microphone off. The Fish
Tank does follow the beat.

**Not tried on a real watch yet:** whether brushing moves the watch
enough to count (the threshold is a guess), the Fish Tank's frame rate,
and the battery reading on the clock.

## Update 10 - 17 December 2026: gentle buzzes, battery saving

From the owner, after reading the shared research file
(`m5-stopwatch/research/RESEARCH.md`): "Yes" to the two ideas picked from it.

**New**
- **Gentle buzzes.** The watch's vibration motor, which the Party Puck
  left out as too risky to drive by hand, is now run by the watch's own
  library (M5Unified 0.2.29), so the Kids Puck uses it:
  - two short buzzes when one of Dusty's needs first runs low (the moment
    its button starts to bounce), once until it is looked after again;
  - two short buzzes when the friend's pet arrives on a visit;
  - one quick tick when the friend's watch comes close, and when a
    sticker arrives;
  - one long buzz when the Hot Potato goes off;
  - three buzzes when a timer is done.
  About 60% strength. Settings, Features, **Buzz** turns them all off
  (key "buzz"); turning it on gives a sample buzz.
- Tested: the buzz patterns (`fx/buzz.h`, 6 tests). The simulator has no
  motor; `STOPWATCH_BUZZ_LOG=<file>` writes when it would buzz.

**Changed**
- **The side socket's power stays off.** The watch's setup code turned on
  5 V at the Grove socket on its side at every start, using battery with
  nothing plugged in. It now stays off. Found in M5Stack's own documents
  during the research (Kids Puck only; the Party Puck is unchanged).

**Not tried on a real watch yet:** whether the buzzes can be felt at that
strength, and how much battery the socket change saves. The "needs you"
buzz takes hours to come up, so it was checked by reading the code, not in
the simulator; the other four buzzed at the right moments there.

## Update 9 - 14 December 2026: dancing together, goodnight together, sheep counted together

From the owner, who picked the ideas: "The sleep, the dance, the gifts"
(the gifts, the stickers, came in update 8).

**New**
- **Dancing together.** When both pets dance to music with the watches
  close by, they sway in step: one watch keeps time and the other eases
  onto it. They sway a little wider together, the friend's pet in the
  friend bubble dances along with music notes floating up, and Dusty says
  "dancing with Artemis!". A visiting guest dances in step with its host.
- **Goodnight together.** Put one pet to bed while both watches show their
  pets, and the other one yawns and goes to bed too: "night night,
  Artemis!", the lullaby, the quilt and the stars.
- **Sleepy Sheep counted together.** With both watches on Sleepy Sheep
  (anywhere in radio range, other rooms too), they count the same sheep:
  whichever has counted more keeps the count, and the other follows its
  sheep, the dimming and the slowing down. "counting with Artemis" shows
  at the bottom of the hill.
- The pet beacon carries the dance and the sheep (its version 2, so both
  watches need update 9 to visit). Tested (3 more tests); the simulator's
  pretend sibling can now `sleep`, `wake`, `dance`, `still` and `sheep:N`.

**Guide (16 December 2026)**
- New page 9, "A case to print": the M5Stack StopWatch Magnetic Grip
  Case by yetzt on Printables (model 1747065), the one the owner uses (a
  hand grip with a wrist cord). Its link and a QR code, pictures of it
  (with the watch and Dusty in it, empty, and from the back) and a
  measured drawing (front and a cut from the side: 57.9 x 99 x 19 mm,
  the watch's 53 mm hollow, two M2 screw holes 40 mm apart, four 6.2 mm
  pockets, the channel and cord hole), made from yetzt's file
  (`tools/case/`), plus a magnet safety note for the kids. Page 2 points
  to it. (A first try showed the Party Puck's own base by mistake;
  replaced the same day.)

**Fixed**
- A pet put to bed with full energy woke the same moment (with the moon
  button too). Going to bed now always means a nap of at least about 12
  minutes. Tested.

**Changed**
- Previews: `previews/together/dance-then-goodnight` and
  `sheep-together` (MP4 with sound, and GIF).
- The guide's visits page has a "Together" part.

## Update 8 - 14 December 2026: pet visits, and the radio between watches fixed

From the owner: "when linked and within a distance an interact button to
sync... Can one disappear from a screen and appear on the other?"

**New**
- **Pet visits** between the two kids' watches, while both show their pet:
  - A **friend bubble** on the left of Dusty's screen when the other watch
    is close (judged from the radio signal) and on its pet screen too: the
    other pet waving, with best-friend hearts under it. A chirp when it
    appears.
  - Tap it for a **picker**: a green button (your pet flying over) to go
    visit, and four **stickers** (heart, star, flower, rainbow) to send.
  - **Going visiting**: the pet waves "bye! off to see Artemis", flies off
    the top of the screen, and lands on the other watch a moment later.
    At home there's an **empty nest** with a thought bubble of both pets
    together ("at Artemis's"); tap the nest to call it home.
  - **Bump to visit**: bump the two watches together, or shake both at the
    same moment (within about a second). The pet that has visited less
    goes; bump again while it's over there to bring it home.
  - **A guest**: it flies in next to your pet ("Artemis's pet is here!"),
    both a little smaller, hearts floating between them, the guest's
    owner's name over it. The food, water and play buttons feed both, and
    tapping the guest pats it (it purrs); the guest's own watch counts all
    of it for its pet. The star, book, present and games wait until the
    guest has gone.
  - **Always comes home**: after three minutes, when called, or as soon as
    the watches lose each other for eight seconds (too far apart, or one
    switched off). If nobody takes it in within six seconds it comes back
    ("nobody home!").
  - **Best-friend hearts**: each visit of 20 seconds or more adds one, kept
    through power cycles (up to five show under the friend bubble).
  - **Stickers** float down big on the other watch with sparkles and "from
    Bjorn".
  - A visiting pet is drawn with the same painting as Dusty, in its own
    colour: two Dustys from watches with the same colour show the guest
    in rose, so they can be told apart.
  - An egg or a sleeping pet stays home.
- The tested part is `fx/petlink.h` (11 tests): its own small radio
  message (a "pet beacon"), sent alongside the crew message, which is
  unchanged. Both watches must share the crew code (the default unless
  changed).
- Simulator: a pretend sibling watch (`STOPWATCH_SIBLING=Artemis`, with
  `STOPWATCH_SIBLING_EVENTS` for its visits, bumps, stickers and care).
- A guide page about visits (page 7).

**Fixed**
- **The radio between watches**, brought over from the Party Puck
  (its updates 37, 38 and 40), where two watches now hear each other on
  real watches:
  - every watch threw away every crew message it heard (the receive
    buffer held 64 bytes, the message is 94): now 128, and the build
    refuses to compile if a message outgrows it;
  - the radio dozed to save power and slept through the other watch:
    power saving is now kept off, and checked about once a second;
  - it could be left on another Wi-Fi channel: it now goes back to the
    crew's channel.
  This should also make Hot Potato between the kids' watches work. None of
  it has been tried on two Kids Pucks yet.

**Changed**
- Previews: `previews/visits/` (`dusty-visits`, `a-guest-comes`, `bump`,
  each an MP4 with sound and a GIF).
- RAM 23.2% (was 22.9%): the bigger radio buffers.

## Update 7 - 14 December 2026: Settings code 1983, Sleepy Sheep, a flashlight bubble, no hot dog

From the owner: "Just make the settings code 1983. I think no to hot dog as
well. And bedtime just goes to flashlights - just do a flashlight button and
make the bedtime something more bedtime ish."

**New**
- **Settings code 1983.** The gear opens a number pad (1 to 9, rub out, 0)
  with four dots; 1983 opens Settings, a wrong code shakes and clears. A
  goes back to the pictures.
- **Sleepy Sheep** (pattern 98), first in Bedtime: a night sky with the
  moon and twinkling stars over a dark blue hill and a little fence. One
  fluffy sheep at a time trots up and hops the fence, and a big number
  counts them. A lullaby plays when it opens, a tap sends a shooting star,
  and over three minutes it slowly dims and the sheep slow down. It does
  not follow the music's beat, on purpose (it's for going to sleep).
- **A Flashlight bubble** with a flashlight picture, opening the night
  light straight away.

**Changed**
- Bedtime is Sleepy Sheep and Breathe (the flashlight moved to its own
  bubble).
- The install page says Settings asks for the grown-ups' code.
- The guide: update 7 page, the picture table, the code.
- Previews: `previews/bedtime/sleepy-sheep` (MP4 with the lullaby, GIF),
  `previews/menus/code-1983`, a new `picture-home` (the update 6 one is in
  `previews/menus/update-6/`).

**Fixed**
- Nothing broken this time; the hot dog is gone by request: the Hot Dog
  show (28), its Silly bubble (the Flashlight bubble sits in its place so
  saved menu choices still line up) and the July 4th hot dog rain on the
  clock.

## Update 6 - 14 December 2026: easier taps near the bottom, a Touch check, the Banana off

From the owner's first try on a real watch.

**New**
- **Touch check** in Settings (near the bottom of the list): tap five dots
  as they appear (middle, top, right, bottom, left). The watch works out
  how far off its touch is and fixes it, says which dot was furthest off
  ("bottom was 40 px off"), then shows four bubbles where Dusty's buttons
  are to try it, with **again** and **undo**. The fix is saved.
- **Undo the touch fix** on the grown-ups' phone page (phone command
  `parent <PIN> touchreset`), in case the fix ever makes things worse.
- A hot dog picture for the Silly bubble.

**Changed**
- **Taps are more forgiving everywhere**, for the bottom edge most of all:
  - a press stays one press when the touch drops out for a moment;
  - a finger that wobbles or slides a little (up to about 48 pixels, was
    24) still taps, and the point stays where it landed;
  - a long press counts as a tap (except in Timers and Bounce Sesh, which
    use holds);
  - the picture menu and the lists don't take a small slide for a drag;
  - in Picture Words and Numbers, anything below the answers counts for
    the answer above it;
  - Dusty's buttons can be tapped from further away (anywhere off Dusty
    within about a third of the radius).
- **The Banana show is gone** (the owner: "a bit too much"), and with it
  the secret Mega Banana (B B A A B A). Silly now holds the Hot Dog.
- The pages and the guide say it has been tried on a real watch now.

**Fixed**
- Taps near the bottom of the screen (Dusty's care buttons, the word and
  number answers) often didn't register on the real watch. The exact cause
  isn't measured yet; the Touch check will show how far off it is.

## Update 5 - 12 December 2026: Dusty grows up over two weeks, with tricks, games, surprises and a book

**New**
- **Dusty learns tricks** as it grows, one every day or two: wiggle (day
  2), a big jump (3), blowing bubbles (5), flying a loop (6), a dance (8),
  juggling stars (10), magic, shrinking away and popping back (12), and a
  rainbow (15). A **yellow star** button (top right) shows them off in
  turn, each with its own sound and "watch me ...!".
- **Games with Dusty**, on the green play button every other press (it
  sings in between):
  - **Peekaboo** (from hatching): paws over its eyes, then "peekaboo!"
    with a giggle; a tap makes it peek sooner. Three rounds.
  - **Catch the bubbles** (from day 3): it blows bubbles for 12 seconds;
    tap them to pop them, and it counts ("you popped 12 bubbles!").
  - **Hide and seek** (from day 7): it counts "one... two... three...",
    shrinks away and hides behind one of three bushes with its antennae
    peeking out. Tap the right bush ("you found me!"); a wrong one shakes
    ("not there!"). Three rounds.
- **A surprise every day** from its second day: a present (bottom right)
  that opens with sparkles to a picture and a little story (14 of them,
  "I found a shiny star!", "I saw a frog jump!"...). On Christmas Day it's
  a tree and "Merry Christmas! I love you!".
- **Parties for its firsts**: confetti, a fanfare or Happy Birthday, and
  words, for hatching, its first bottle, diaper, song, game and surprise,
  getting its wings, one week old, becoming a big moth, Christmas
  together, and every trick learned.
- **Dusty's book** (top left): a page for each of those, with a picture,
  the words, the day of its life and the date. Tap the left or right half
  to turn pages, the red X to close; it closes itself after 40 seconds.
- **Dusty on the grown-ups' phone page**: how it is (age, needs, asleep,
  tricks and book pages), **set its age** in days with Baby, Moth and Big
  moth shortcuts (tricks, games and pages come back for that age, without
  a party each), **Fill up**, and **Start again from an egg** (asks
  first). Phone commands `parent <PIN> dusty`, `dusty age <days>`, `dusty
  fill`, `dusty egg`.
- Previews with sound: `previews/dusty/tricks`, `games` and
  `surprise-and-book` (MP4 and GIF).

**Changed**
- **Dusty grows up over two weeks** instead of three days: a baby for 3
  days (was 6 hours), a moth until 2 weeks old (was 3 days), then a big
  moth.
- Dusty's grown-ups controls moved from the watch to the phone page: the
  Grown-ups page is gone from Settings, and the sum now opens Settings
  straight away. The old page's picture is in `previews/menus/update-4/`.
- Its progress (tricks, firsts, the book and the day's surprise) is saved
  as "dustyLife" next to "dusty".

**Fixed**
- The phone page said "resting: timeup" instead of "resting: time is up
  for today" when the day's screen time ran out.
- If the phone changes Dusty's age or starts a new egg while Dusty is on
  screen, whatever it was doing stops, so nothing from before carries on.

## Update 4 - 11 December 2026: grown-ups' controls, learning games, a clock to learn on

**New**
- **Grown-ups' controls from your phone**, on a new page,
  jwinco.github.io/Noodling/kids/phone/ (Bluefy on iPhone, Chrome on
  Android), linked from the loading page. The watch keeps the rules itself,
  so the phone doesn't have to stay nearby:
  - **Screen time**: minutes of play a day; when they're used up the watch
    rests until midnight. The clock, the rest screen and the apps allowed
    while resting don't count.
  - **Quiet hours**, for example 7:30 pm to 7:00 am.
  - **Rest now** (stays on until **Let them play**), **+15 minutes**,
    **Play 30 min in quiet hours**, and **Start today's count again**.
  - **Apps**: tick what **still works** while resting (the clock always
    does; the flashlight is ticked to start with) and what **never**
    works.
  - A **PIN** (4 to 8 digits) for every change, so the kids can't change
    it from another phone. The phone remembers it.
  - Every change shows today's play time and minutes left.
- **Resting screen**: a sleepy moon in a nightcap with stars and z's, and
  why ("All done for today!", "Sleepy time, back at 7:00 am", "Resting for
  now"). A tap opens the flashlight when it is allowed, and a button opens
  the picture menu, where only what's allowed is unlocked.
- **A picture menu** instead of the list: a ring of coloured bubbles, each
  with a picture (clock, Dusty, abc 123, game pad, Christmas tree, music
  note, flower, banana, moon, stopwatch, gear), the chosen one big in the
  middle with its name. Tap a bubble to open it. Locked ones are grey with
  a padlock and say "uh oh" when tapped.
- **Learn** group (abc 123 bubble), three games with no reading needed to
  play, a "ta-da" for right and a gentle "uh oh" for wrong, sparkles, a
  row of stars, and a level that goes up after five right in a row (tap
  the dots at the top to pick a level; each game remembers it):
  - **Picture Words**: a picture (cat, dog, sun, bee, hat, car, cup, egg,
    fish, star, moon, cake, duck, frog, tree, ball, apple, carrot, cookie,
    grapes, cheese, honey) and three words; tap the right one. Level 1
    has three-letter words, level 3 longer ones.
  - **Numbers**: count the pictures up to 5, then 10, then adding (to 5,
    then 10), then taking away (the ones taken away are crossed out), with
    the sum written underneath; tap the right number.
  - **Copy Me**: four coloured pads play a tune; copy it. One note longer
    each time; the best is remembered.
- **The clock is for learning to tell the time**: a round face with big
  rainbow numbers 1 to 12, the minutes (5, 10, 15...) round the edge, a
  short red hour hand, a long blue minute hand, a green dot for the
  seconds, the time in words ("quarter past three", "ten minutes to
  four"), the time in numbers with a sun by day or a moon by night. If it
  doesn't know the time: "Ask a grown-up to set the time".
- **Baby Dusty has a bottle and a diaper.** While it's a baby (its first
  6 hours), the red button is a **bottle of milk** (it drinks from the
  teat, which fills its food and drink at once) and the blue button is a
  **diaper**: a fresh one flies onto its bottom with sparkles ("all clean!
  ahhh"). The diaper runs out in about three hours, sooner after a
  bottle; it says "uh oh! stinky!" or "change me please!" when it needs
  changing. Grown up, it's food and water again.
- Previews: `previews/learn/` (each game, with sound),
  `previews/menus/picture-home`, `kids-clock`, `resting`, and
  `previews/dusty/baby-bottle-diaper` (with sound).

**Changed**
- **Easier buttons in the apps**: A (pressed or held) always goes back to
  the picture menu; B is the next app in the group (skipping any that are
  switched off); holding B is still brightness.
- Opening a group goes straight into its first app (or the one last shown
  there), instead of a list of names to read.
- **Settings** is behind the grown-ups' sum now, so little fingers stay
  out. Grown-ups, inside Settings, no longer asks again.
- The clock no longer shows the camp, sunrise, burn night or gate B14
  egg; birthdays, fortunes (shake it), 11:11 and upside down stay.
- Dusty's save line has the diaper on the end; older saves still load.
- Loading page: how to get around, the grown-ups' page, Settings' sum.
- Update number 4 on the welcome screen.

**Fixed**
- The water glass (and now the bottle) tipped away from Dusty's mouth;
  it tips towards it now, the stream of drops running in, and sits a
  little lower so it doesn't cover an eye.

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
