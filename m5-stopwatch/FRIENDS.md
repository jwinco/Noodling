# The Boise B14 Party Puck: a guide for friends

Light patterns that dance to the music, worn as a pin at shows, for the
**M5Stack StopWatch** (model C152). There are two versions:

- **Party Puck, the B14 friend build** (the full build): a clock, menus, settings, all the light
  shows, breathing and meditation, and tools for a night out with your
  crew: find each other, sync your lights, track your dancing and your
  ears, check set times, and follow a friend's flight into Boise.
- **Just the visualizers**: only the light shows, flipped through with the
  buttons. Simpler, and easiest on the battery. If that's all you want,
  steps 2 onward here don't apply.

Built on Justin Belcher's [Stopwatch firmware](https://github.com/jkbelcher/Stopwatch).

> **Not tried on a real Puck yet.** Everything here has been built and
> checked in the simulator on a computer, and the Puck's firmware builds,
> but nobody has had the Puck in hand yet (December 2026). Expect a few
> things to need fixing once someone does. The light patterns are the safest
> bet; the radio features (crew, phone remote, Wi-Fi) are the least tried.

**What's new?** Every update is listed in [CHANGELOG.md](CHANGELOG.md), and the
guide's second page shows the latest.

## What you need

![The Party Puck](hardware/renders/party-puck-hero.png)

- An **M5Stack StopWatch** (C152), about US$45:
  [the M5Stack store](https://shop.m5stack.com/products/m5stack-stopwatch-dev-kit-esp32-s3)
  ([M5Stack's page and photos](https://docs.m5stack.com/en/core/StopWatch)).
  DigiKey, Mouser and OpenELAB sell it too.
- To wear it: **Justin's 3D-printed backer**, two **neodymium magnets**
  (N52, 1.26 inches across, 1/8 inch thick; [these on Amazon](https://www.amazon.com/dp/B093G7WYY9)) and two M2 screws about 2 mm
  longer than the Puck's own. The print file, shopping list and steps are
  in [hardware/](hardware/): the backer screws onto the back of the Puck
  with one magnet in its pocket, the other magnet goes inside your shirt or
  jacket, and they hold each other through the cloth.
- A **USB-C cable that carries data**. Some cables only charge.
- A **computer** with Chrome or Edge, just once, to put the patterns on.
- Your **phone**, for the remote. On an iPhone, install the free **Bluefy**
  browser from the App Store (Safari can't talk to Bluetooth gadgets).

## 1. Put it on your Puck

1. On a computer, open the installer page in Chrome or Edge:
   **https://jwinco.github.io/Noodling/install/**
2. Plug the Puck in. Click **Install the B14 friend build** (or **Install
   the visualizers**), pick the Puck from the list, then **Install**. When it
   asks whether to erase the Puck, leave **Erase device** unticked and
   click **Next**: that keeps your settings, name, crew and Gizmoth. The
   page also links the latest guide and says when that version was built.
3. Wait about a minute. The Puck restarts with the patterns.

To get updates later, or to switch versions, do the same again, with
**Erase device** unticked. Your settings (name, crew, set times, Gizmoth)
are kept.

## 2. Connect your phone

1. Open **https://jwinco.github.io/Noodling/phone/** (on iPhone, in Bluefy).
2. Tap **Connect to my Puck** and pick **Puck** with your name from the
   list. Keep the Puck close.
3. Type your **name** (friends see it on their Pucks) and tap **Save**.

The phone also sets the Puck's clock each time it connects.

**No signal at the festival?** Open the page once while you still have
internet and it saves itself on your phone; after that it opens with no
signal (only flight look-ups and sunrise times need internet). On Android,
Chrome's menu then **Add to Home screen** gives you an app icon. On iPhone,
open it once in Bluefy, then try it in flight mode to be sure it opens.

## Using the Puck (Party Puck)

It starts on the **clock**. Tap it, or press a button, for the menu.

- **In a menu:** tap a row to open it, or drag to scroll. Button **B** (top
  right) and **A** move down and up; **hold B** opens; **hold A** goes back.
- **In a light show or app:** **B** and **A** flip through the others in
  its group. **Hold A** goes back to the menu. **Hold B** is brightness.
- **On the clock, hold A** for the **Flashlight**.
- **Settings** (at the bottom of the menu): brightness, then a page for
  each topic: **Screen** (dark or light look, background, 12 or 24 hour
  clock, start on the clock or the last app, **Show in menu** to hide
  groups you don't use), **Sound and beat** (how easily the lights flash
  on the kick drum, 1 to 5, plus two switches to try), **Crew** (silent,
  no pop-ups, and the crew switches), **Safety**, **Battery and power**
  (the battery, fast charge, turn off), **Connections** (Bluetooth,
  Wi-Fi), **Gizmoth**, **Extras** and **System checks**. Each feature's
  on/off switch is on its topic's page. Hold A to go back.
- **Hold A and B together for 2 seconds and let go, anywhere, to ask your
  crew for help.** Do it again to cancel. Hold them **4 seconds** and let go
  to put the Puck to sleep; a press of either top button wakes it.
- The phone remote can switch patterns too, and pick one from a list.

The menu groups everything: Holiday, Santa Rampage, Beat Shows, Just for
Fun, Living Art, Gallery, Justin's Originals, Crew (radar, Find, Messages, If Lost), Swarm (everything the
crew does together, below), Party Games (Fun Meter, Dance Score, Bounce
Sesh), Festival (Set Times, Tally), Utilities (Flashlight, Timers,
Stopwatch), Wellness (Breathe, Meditate, Ear Guard) and Boise.
Previews of each are in the [README](README.md#visualizers-only).
Settings, Background puts a colour behind the clock and menus (update 44).
Dragon Piggy (update 45) is Celeste's group: Dragon Piggy, the Team
Celeste and Piggy badges, the two name signs and four photos as living art,
all on the beat.
Molly's own shows are only on her Puck, in her edition.

With **just the visualizers**, B is the next pattern, A the previous, and
holding B is brightness.

## Breathe and Meditate

Under **Wellness**. They're calm on purpose and ignore the music.

- **Breathe:** a lotus opens as you breathe in and closes as you breathe
  out. Tap to switch between Calm (in 4, out 6), Box (4-4-4-4) and 4-7-8.
- **Meditate:** a timer. Tap the left or right of the screen to choose 1 to
  30 minutes, then the middle to begin (and to pause). At the end a lotus
  blooms and the screen gently brightens. The Puck makes no sound.

## Holiday

In the **Seasonal** folder at the bottom of the home menu (since update 62), under Holiday Lights: **Holly**, **Candle**, **Ornament** and **Fireplace**, quiet, realistic pieces
for a work party or a family dinner. They don't follow the music; they drift
slowly and sway a little when you move.

## Santa Rampage (Saturday, December 19th)

In the **Seasonal** folder at the bottom of the home menu (since update 62). **Santa Rampage**: **Rampage**
(countdown, which bar and when the sleigh leaves, who's here and who's
missing, the Hot Santa Rave lineup; tap to change page), **North Pole**
(cues for every crew Puck: Ho Ho Ho, Snowstorm, Sleigh's leaving, Spell it
out, Rudolph, Naughty or Nice), **Mistletoe** (drops when two crew Pucks
showing it come close: your call, ask first; a tap waves it off),
**Naughty-o-meter**, **Naughty Dares** (shake for a dare, hold for Secret
Santa) and **Lump of Coal** (hot potato: the loser buys a round or takes a
dare). **Naughty Lights**: fourteen Christmas light shows, from Ho Ho Ho's, Leg Lamp and Dick in a Box
to Reindeer Stampede. The phone page's **North Pole Control** card sends the
same cues, plus "3, 2, 1, Snowstorm" for the drop. Ten minutes before each
move, every Puck says "Sleigh leaves in 10!". Don't want some of it?
Settings, Crew: **Rampage cues**; Settings, Extras: **Mistletoe**, **Spicy dares**.

**New Year's Eve**: the **New Year** app (in Festival) counts down to
midnight from the time now, then fireworks, 2027 and a midnight kiss (ask
first). For the last ten seconds and the first minute of the year, every
Puck with its clock set does it over whatever it's showing, so the crew
counts down together. Open the phone page once that day so the clock is
right. Settings, Crew, **New Year countdown** turns the takeover off.

## Your crew

Everyone in your crew types the **same crew code** on the phone page (it
starts as **B14**, so if you all leave it alone, you're already a crew).
The Pucks talk to each other directly, over their own radio, with no
pairing, Wi-Fi or phone signal needed. Crew messages (Settings, Crew)
must be on, as it is to start with. If friends don't show up, open
**Crew**: under "Looking for the crew..." it shows your code and what the
radio hears ("Heard nothing" means the radios aren't reaching each other;
"from a different code" means the codes don't match).

- **Find each other:** pick the **Crew** pattern. Friends' names show on a
  radar, nearer the middle the closer they are. The radio can tell how near,
  but not which direction, so walk around and Puck the names move in or out.
- **Call the crew:** tap **CALL CREW** at the top of the Crew screen (or on
  the phone page). Every crew Puck flashes "(your name) is looking for the
  crew!" whatever pattern it's on. Hold your totem up high.
- **Sync your lights:** tap **SYNC** at the bottom of the Crew screen. With
  sync on, when anyone in the crew changes pattern, everyone with sync on
  changes too. Sync keeps the radio on, which uses more battery.
- **Hot and cold:** **Find** shows how close one friend is, filling up and
  turning red as you get nearer. Tap the sides to pick who. **SHOUT** makes
  their Puck strobe so you can spot it. On the flashing Puck, a tap or
  either button stops it (otherwise it stops after 30 seconds).
- **Messages:** send a ready-made message (Where are you?, I'm OK, You OK?,
  Meet at camp, On my way, Need water, Leaving soon, Come dance!, Love you,
  Bathroom run) to one friend or everyone. Tap the top for who, the arrows
  for what, then SEND.
- **Help:** hold **A and B together** for 2 seconds and let go. Every crew Puck in
  range shows "(your name) NEEDS HELP" and how close you are, even on Silent,
  until you hold A and B again. Open **Find** to walk toward someone who
  needs help.
- **Meet-up spot:** type one on the phone page and it pops up on every crew
  Puck.

## Swarm: everyone at once

The **Swarm** group in the menu is everything the crew does together.
**Swarm Cues** makes every crew Puck in range do the same thing at the
same moment. Tap one:

- **Pulse:** four big flashes, on every Puck together.
- **Wave:** a flash that runs round the crew, one Puck after another, three
  times.
- **Countdown:** 3, 2, 1, then everyone flashes. Time it for the drop.
- **Lighters up:** every Puck opens the **Lighter**. Hold them up: the flame
  always points up, sways when you wave it, flares on the beat, and burns
  taller for each friend with theirs up. Tap it to snap it off and on.
- **Bees:** every Puck opens the **Bees**, a swarm with a big bee for each
  friend nearby. Shake to scatter them, touch to lead them.
- **Colour:** every screen glows the same colour for a few seconds (the one
  the button shows when you tap it, or pick any colour on the phone page).

Your friends' Pucks join in as long as **Crew messages** or **Crew sync**
and **Swarm cues** are on (Settings, Crew) and **Silent** is off. The phone page has the same buttons.

The rest of the Swarm group:

- **Follow the Leader:** tap **LEAD** and every friend's Puck switches to
  whatever you pick, as you pick it. Tap **STOP** to hand it back. If you
  change pattern yourself while following, you stop following; tap
  **FOLLOW** to join back in.
- **Fireflies:** a meadow at night. Everyone who opens it blinks out of
  step at first, then the Pucks nudge each other until the whole crew
  blinks as one, like real fireflies. The bar shows how in sync you are.
- **Heartbeat:** the Puck finds the music's tempo and shares it; one big
  heart beats at the whole crew's average.
- **Mood Ring:** tap a colour on the ring for your mood. Friends' moods
  show inside it, and the middle glows the crew's blend (strong when you
  agree, pale when you don't). Tap the middle to clear yours.
- **Constellation:** you are the star in the middle and each friend is a
  star, nearer and brighter the closer they are.
- **Hot Potato:** tap **START** and you're holding it. Tap or shake to throw
  it to a random friend, who has to throw it on. Nobody knows when it goes
  off; when it does, everyone's Puck says who got burned.
- **Lighter** and **Bees**, as above.

## Turning things off

Don't like something, or it's acting up? Every feature has an on/off
switch, on its topic's page in Settings: **Crew** (crew sync, crew
messages, swarm cues, follow the leader, DJ booth, cues, New Year),
**Safety** (the help button, the fall alert, the lost screen, the lost
lock, party mode auto-lock, the water reminder), **Sound and beat** (pet
sounds, ear warnings), **Battery and power** (the battery saver, fast
charge, port power) and **Extras** (the Easter eggs, the flashlight
shortcut, mistletoe, spicy dares). Tap one to switch it.
**Settings, Screen, Show in menu** hides whole groups you don't use (tap a group to
hide it, again to show it). Everything is remembered.

## Flashlight

**Utilities, Flashlight**, or **hold A on the clock**: the whole screen white at full brightness. Tap for
red, which keeps your eyes used to the dark; tap again for white. The
brightness goes back to normal when you leave. Full white uses a lot of
battery, so don't leave it on.

## If it falls off, or you lose it

**Set it up first,** on the phone page:

1. Under **If lost, return to**, fill in your name, phone, email and camp
   (or address), and tap **Save**. They're in the **If Lost** app (Crew
   menu), and your camp shows on the clock.
2. Under **Lost lock**, choose an **unlock code**: 4 to 8 presses of A and
   B, like `ABBA` (B is the top right button, A the other). Tap **Save
   code**. Write it down somewhere safe. Without a code, the Puck never
   locks.
3. Optional: under **Party mode**, pick how long the Puck may lie still
   with no phone nearby before it locks by itself (15 minutes to 2 hours).
   Leave it off at home, where the Puck sits on a desk.

**What happens when it falls:**

1. **The moment it drops,** every crew Puck in range pops up "(your name)'s
   totem fell! Find shows how close", and your phone page says "Your totem
   fell!". In **Find** your Puck is marked **WATCH LOST**.
2. **If you pick it up within a minute,** that's the end of it.
3. **If it lies still for a minute,** it switches to the **If Lost** screen
   by itself: "I fell off! Please return me to", then your name in big
   letters, your phone, email and camp, and a slowly glowing ring so it's
   easy to spot on the ground. It stays on, and keeps telling the crew.
4. **With an unlock code set, it also locks.** A padlock shows at the
   bottom. Whoever finds it can read your details, but the buttons and the
   screen do nothing, and turning it off and on comes back locked.
5. **To unlock it:** press your code on the buttons. After the first press,
   "Owner: your code" and dots show how many presses it has. Wrong presses
   don't matter: it unlocks as soon as the last presses match. Or open the
   phone page and tap **Unlock my Puck**.
6. **Without a code,** any button press puts the If Lost screen away.

**Party mode:** if the Puck lies still with no phone connected for the time
you chose, it locks the same way, with "Lost?" on top instead of "I fell
off!".

**Finding it:** **Find my Puck** on the phone page (in Bluetooth range), or
**SHOUT** on a friend's **Find**, makes it strobe. Holding A and B for 2
seconds still asks the crew for help, even when locked.

**Switches** (Settings, Safety): **Fall alert** (the crew and phone
alerts), **Lost screen** (the If Lost screen coming up by itself), **Lost
lock**, and **Party mode auto-lock**. The fall alert can be fooled now and
then; turn it off if it bothers you.

**Good to know:** the phone page has no PIN yet, so someone who opens the
phone page next to your locked Puck could tap Unlock. The code on the
buttons is the safer key.

## Timers, Bounce Sesh and the rest

- **Timers** (Utilities): up to ten at once, each with a name. Tap **+**, type
  a name (up to 10 letters), press B, then tap a time on the dial (5 minutes
  to 2 hours) or turn it with a finger for any time, and tap START. Tap a
  timer to pause it, hold it to delete it. They can be started from the
  phone page too.
- **Bounce Sesh** (Party Games): counts thrusts or bounces, rates the session
  and keeps a history with dates. Tap an emoji to tag it; add comments on the
  phone page under **Bounce Sesh history**. It only counts while it's on the
  screen.
- **Fun Meter**: set your fun from 1 to 10. At 10, dance hard and it goes to
  11.
- **Tally** (Festival): water, drinks, gifts given and got. It nags you to
  drink water if you haven't counted any for an hour.
- **Stopwatch** (Utilities), with laps.
- The clock also shows your camp, the next sunrise or sunset (tap **Use my
  location** on the phone page once you arrive) and the moon. There are
  Easter eggs: try the clock at 14:14 and 11:11, upside down, and shaken.

## Look after yourself

- **Ear Guard** shows how loud it is and how much of tonight's safe sound
  dose you've used. It starts set to 98, which matched a phone's sound
  meter on a real Puck. Its "earplugs?" warnings start off: turn them on in
  Settings, Sound and beat, Ear warnings, or on the phone page. To check your own
  Puck, put a sound-meter phone app (such as NIOSH SLM) next to it on Ear
  Guard with music playing, compare the two, and type the corrected number
  on the phone page (the page explains).
- **Dance Score** counts how hard you've danced since the Puck was turned
  on, whatever pattern is showing.

## Set times

On the phone page, under **Set times**, type or paste the schedule, one set
to a line: day, time (24-hour), artist, then `@` and the stage if you want.

```
Fri 21:30 Opener @ Main Stage
Fri 23:00 Headliner @ Main Stage
Sat 0:30 Late Night DJ @ Tent
```

Tap **Send set times**, then pick the **Set Times** pattern: the time, who's
on now, who's up next and how long until they start.

## Following a flight into Boise

1. On the phone page, under **Boise flight**, type the flight number, like
   `WN 1234` (Southwest) or `Alaska 512`. Smaller planes often fly under
   another code: look the flight up on FlightAware and type the code it
   shows, like `SKW3344`.
2. Tap **Save**, then **Start following**. Your phone looks the flight up
   every 10 seconds and passes it to the Puck over Bluetooth, so you don't
   need a hotspot. Keep the page open and on screen; if the phone locks,
   following may pause until you unlock it.
3. Pick **Boise Arrivals** on the Puck (under **Boise**). It says "via
   phone" while the phone is feeding it.

If following from the phone doesn't work on your phone, open **Or let the
Puck use Wi-Fi itself** on the page, type your phone's hotspot name and
password, save, and turn the hotspot on.

The board shows where the flight is and when it lands. When it touches down,
the **Gate B14** party starts. Leave the flight empty to follow whichever
plane is landing in Boise next.

## Battery

The battery is small (450 mAh). Things that use the most: high brightness,
crew sync or crew messages left on (they keep the radio on), and Boise
Arrivals using Wi-Fi. The battery saver (on unless you turn it off) dims the
screen below 20%. Turning Bluetooth off in
Settings saves a little when you don't need the phone. The battery level is
in the top row of the clock and menus. Nobody has timed it yet.

## Questions or fixes

Ask the person who sent you this, or open an issue on
[github.com/jwinco/Noodling](https://github.com/jwinco/Noodling).
