# The totem: a guide for friends

Light patterns that dance to the music, worn as a pin at shows, for the
**M5Stack StopWatch** (model C152). There are two versions:

- **Totem OS** (the full build): a clock, menus, settings, all the light
  shows, breathing and meditation, and tools for a night out with your
  crew: find each other, sync your lights, track your dancing and your
  ears, check set times, and follow a friend's flight into Boise.
- **Just the visualizers**: only the light shows, flipped through with the
  buttons. Simpler, and easiest on the battery. If that's all you want,
  steps 2 onward here don't apply.

Built on Justin Belcher's [Stopwatch firmware](https://github.com/jkbelcher/Stopwatch).

> **Not tried on a real watch yet.** Everything here has been built and
> checked in the simulator on a computer, and the watch's firmware builds,
> but nobody has had the watch in hand yet (December 2026). Expect a few
> things to need fixing once someone does. The light patterns are the safest
> bet; the radio features (crew, phone remote, Wi-Fi) are the least tried.

## What you need

- An **M5Stack StopWatch** (C152). DigiKey, the M5Stack store and OpenELAB
  sell it.
- A **USB-C cable that carries data**. Some cables only charge.
- A **computer** with Chrome or Edge, just once, to put the patterns on.
- Your **phone**, for the remote. On an iPhone, install the free **Bluefy**
  browser from the App Store (Safari can't talk to Bluetooth gadgets).

## 1. Put it on your watch

1. On a computer, open the installer page in Chrome or Edge:
   **https://jwinco.github.io/Noodling/install/**
2. Plug the watch in. Click **Install Totem OS** (or **Install the
   visualizers**), pick the watch from the list, then **Install**.
3. Wait about a minute. The watch restarts with the patterns.

To get updates later, or to switch versions, do the same again. Your
settings (name, crew, set times) are kept.

## 2. Connect your phone

1. Open **https://jwinco.github.io/Noodling/phone/** (on iPhone, in Bluefy).
2. Tap **Connect to my watch** and pick **Totem** with your name from the
   list. Keep the watch close.
3. Type your **name** (friends see it on their watches) and tap **Save**.

The phone also sets the watch's clock each time it connects.

## Using the watch (Totem OS)

It starts on the **clock**. Tap it, or press a button, for the menu.

- **In a menu:** tap a row to open it, or drag to scroll. Button **B** (top
  right) and **A** move down and up; **hold B** opens; **hold A** goes back.
- **In a light show or app:** **B** and **A** flip through the others in
  its group. **Hold A** goes back to the menu. **Hold B** is brightness.
- **Settings** (at the bottom of the menu): brightness, dark or light look,
  silent (no pop-ups), Bluetooth, Wi-Fi, crew sync, ear warnings, 12 or 24
  hour clock, whether to start on the clock or the last app, and the battery.
- The phone remote can switch patterns too, and pick one from a list.

The menu groups everything: Beat Shows, Just for Fun, For Molly, Justin's
Originals, Crew, Festival, Wellness (Breathe, Meditate, Ear Guard) and Boise.
Previews of each are in the [README](README.md#visualizers-only).

With **just the visualizers**, B is the next pattern, A the previous, and
holding B is brightness.

## Breathe and Meditate

Under **Wellness**. They're calm on purpose and ignore the music.

- **Breathe:** a lotus opens as you breathe in and closes as you breathe
  out. Tap to switch between Calm (in 4, out 6), Box (4-4-4-4) and 4-7-8.
- **Meditate:** a timer. Tap the left or right of the screen to choose 1 to
  30 minutes, then the middle to begin (and to pause). At the end a lotus
  blooms and the screen gently brightens. The watch makes no sound.

## Your crew

Everyone in your crew types the **same crew code** on the phone page (it
starts as **B14**, so if you all leave it alone, you're already a crew).
The watches talk to each other directly, with no Wi-Fi or phone signal
needed.

- **Find each other:** pick the **Crew** pattern. Friends' names show on a
  radar, nearer the middle the closer they are. The radio can tell how near,
  but not which direction, so walk around and watch the names move in or out.
- **Call the crew:** tap **CALL CREW** at the top of the Crew screen (or on
  the phone page). Every crew watch flashes "(your name) is looking for the
  crew!" whatever pattern it's on. Hold your totem up high.
- **Sync your lights:** tap **SYNC** at the bottom of the Crew screen. With
  sync on, when anyone in the crew changes pattern, everyone with sync on
  changes too. Sync keeps the radio on, which uses more battery.

## Look after yourself

- **Ear Guard** shows how loud it is and how much of tonight's safe sound
  dose you've used. To make its numbers right and switch on its
  "earplugs?" warnings, calibrate it once: put a sound-meter phone app (such
  as NIOSH SLM) next to the watch on Ear Guard with music playing, compare
  the two, and type the corrected number on the phone page (the page
  explains). Until then the numbers are a rough guess and it won't warn you.
- **Dance Score** counts how hard you've danced since the watch was turned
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
   every 10 seconds and passes it to the watch over Bluetooth, so you don't
   need a hotspot. Keep the page open and on screen; if the phone locks,
   following may pause until you unlock it.
3. Pick **Boise Arrivals** on the watch (under **Boise**). It says "via
   phone" while the phone is feeding it.

If following from the phone doesn't work on your phone, open **Or let the
watch use Wi-Fi itself** on the page, type your phone's hotspot name and
password, save, and turn the hotspot on.

The board shows where the flight is and when it lands. When it touches down,
the **Gate B14** party starts. Leave the flight empty to follow whichever
plane is landing in Boise next.

## Battery

The battery is small (450 mAh). Things that use the most: high brightness,
crew sync left on, and Boise Arrivals using Wi-Fi. Turning Bluetooth off in
Settings saves a little when you don't need the phone. The battery level is
in the top row of the clock and menus. Nobody has timed it yet.

## Questions or fixes

Ask the person who sent you this, or open an issue on
[github.com/jwinco/Noodling](https://github.com/jwinco/Noodling).
