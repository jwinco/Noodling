# Boise B14 Party Puck

The **Boise B14 Party Puck** (Party Puck for short): beat-reactive light shows
for the [M5Stack StopWatch](https://shop.m5stack.com/products/m5stack-stopwatch-dev-kit-esp32-s3)
(model C152), worn as a totem pin at shows, plus a clock, menus, settings and
party tools for friends who all have these watches.

Built on Justin Belcher's [Stopwatch firmware](https://github.com/jkbelcher/Stopwatch)
(MIT licence). Everything here stands on his work; see [Credits](#credits).

![The Party Puck: the watch on its printed magnet backer](hardware/renders/party-puck-hero.png)

**The device:** an M5Stack StopWatch (about US$45, 52 mm across, 15.5 mm
thick, 39 g) with Justin Belcher's 3D-printed backer screwed on, a 1.26 inch
neodymium magnet in its pocket; a second magnet inside your shirt or jacket
holds it on through the cloth. [hardware/](hardware/) has the links to buy
the watch and the magnets, M5Stack's photos and size drawing, renderings of
the finished Puck, and Justin's print file with the steps.

**For friends:** the illustrated guide, [Party-Puck-Guide.pdf](https://github.com/jwinco/Noodling/releases/latest/download/Party-Puck-Guide.pdf),
covers every feature with screenshots and how to set it up.

**What's new:** [CHANGELOG.md](CHANGELOG.md) lists every update (new, changed, fixed),
and the [Releases page](https://github.com/jwinco/Noodling/releases) keeps the guides and
Windows simulators as they were at each one (see [guide-history/](guide-history/)).

## Pick what you need

| You want | Go to | Download for Windows | Put on the watch |
|---|---|---|---|
| **Just the visualizers**: beat-reactive light shows, nothing else | [Visualizers only](#visualizers-only) | [Stopwatch-Visualizers-Windows.zip](https://github.com/jwinco/Noodling/releases/latest/download/Stopwatch-Visualizers-Windows.zip) | Installer, "Install the visualizers" |
| **The B14 friend build** (the full Party Puck): clock, menus, settings, apps, light shows and party tools | [B14 friend build](#b14-friend-build-the-full-party-puck) | [Stopwatch-Simulator-Windows.zip](https://github.com/jwinco/Noodling/releases/latest/download/Stopwatch-Simulator-Windows.zip) | Installer, "Install the B14 friend build" |
| **TAP**: the full build for another group of friends, all TAP, without the Boise and Celeste parts | [TAP](#tap) | (none yet) | Its own page, /tap/ on the friends' website |
| **Molly's own edition**: the full build plus her shows, colours and living art backgrounds | [Molly's edition](#mollys-edition) | [Molly-Puck-Simulator-Windows.zip](https://github.com/jwinco/Noodling/releases/latest/download/Molly-Puck-Simulator-Windows.zip) | Her own page, /molly/ on the friends' website |
| **To build or change it** | [For builders](#for-builders) | | `pio run -e stopwatch -t upload` |

The installer is the friends' website (see [the guide for friends](FRIENDS.md)):
a computer with Chrome or Edge and a USB-C cable, one click. Both versions
have every light show below; the full build adds everything else. Molly's
shows are only in her edition (update 44).
Every update, newest first, is on the website's
[Updates page](https://jwinco.github.io/Noodling/updates/), made from
[CHANGELOG.md](CHANGELOG.md) each time it changes.

Nothing here has run on a real watch yet, only in the simulator (December 2026).

## Visualizers only

The light shows on their own, as in Justin's original firmware: the buttons
flip through them (B, the top right, is next; A is back; hold B for
brightness). No menus, Bluetooth or Wi-Fi, so it's simpler and easiest on
the battery. Every pattern below is in both versions.

Rotation is always steady: the beat changes colour, size, brightness and
flashes, never the spin speed, which was jarring. The number is the
pattern's place in the list, also used by `record-gif.sh` and
`STOPWATCH_PATTERN`. Click a name to see it move.

### Beat shows

All of these listen to the microphone and find the kick drum. Between drops
they keep moving at a calmer pace. They share one beat detector,
`firmware/lib/fx_core/src/fx/beat.h`, which also gives each pattern the bass,
mid and high levels and the tempo.

| # | Pattern | On the beat |
|---|---|---|
| 9 | [Warp Tunnel](previews/beat-reactive/9-warp-tunnel.gif) | Neon rings rush outward; they flash and lift a little on each kick, and every 8 beats a new ring shape sweeps out from the far end |
| 10 | [Mandala](previews/beat-reactive/10-mandala.gif) | Three rings of petals turn steadily and swell on each kick; every 8 beats they cross-fade to a new petal count |
| 11 | [Acid Rings](previews/beat-reactive/11-acid-rings.gif) | Oil-wheel ripples brighten on each kick, swap light and dark every 4 beats, and wash into a new palette every 16 |
| 12 | [Beat Fireworks](previews/beat-reactive/12-fireworks.gif) | A burst on every kick, a double ring every 4th; hi-hats twinkle |
| 13 | [Spiral Vortex](previews/beat-reactive/13-spiral-vortex.gif) | A steady spin; a wave of light runs out the arms on each kick. Eases round to spin the other way every 16 beats |
| 14 | [Laser Fan](previews/beat-reactive/14-laser-fan.gif) | Laser beams flash white; the rig changes every 8 beats and the palette every 16 |
| 15 | [Sacred Geometry](previews/beat-reactive/15-sacred-geometry.gif) | Flower of Life and star breathe; the star flips colour and a dot chases round, and every 8 beats the flower washes to its opposite colours |

### Just for fun

Gate B14 is the inside joke: partying at gate B14 in Boise airport.

| # | Pattern | What it does |
|---|---|---|
| 26 | [The Burn](previews/just-for-fun/26-the-burn.gif) | A neon stick figure on the playa under the stars. Each beat feeds the fire; after about 48 beats the flames take it, fireworks go off, and it starts again. Inspired by Burning Man, not a copy of its logo. |
| 27 | [Banana](previews/just-for-fun/27-banana.gif) | Update 71: under a warm spotlight it starts drooped and slowly rises, nearly upright, as its peel slides down, a boing on every kick and the odd coy slip back; then it vibrates, explodes into confetti and a fresh one grows in. The update 1 to 70 sunburst banana: [previews/just-for-fun/update-70-banana/](previews/just-for-fun/update-70-banana/27-banana.gif). |
| 28 | [Hot Dog](previews/just-for-fun/28-hot-dog.gif) | A hot dog hopping inside a ring of picnic checks, with little ones orbiting. Each beat adds topping; every 16 beats a new one: mustard, ketchup, relish, everything. |
| 29 | [Gate B14](previews/just-for-fun/29-gate-b14.gif) | Every time you pick it, a plane lands in Boise at dusk. Then the gate B14 sign becomes the party: bulbs chase and flash on the beat, B14 glows, lasers sweep, confetti falls. New colours every 16 beats. |
| 129 | [Hello My Name Is](previews/just-for-fun/129-hello-my-name-is.gif) | Update 54, full builds only (B14, Molly's and TAP). Your name on a "HELLO my name is" sticker that hops on the kick, with heart and star doodles, an underline scribble each bar and glitter; the band colour changes every 16 beats. Since update 71 it shows the phone's Bluetooth name when none is typed, and you hold a finger on it for a second to type one ([hold](previews/just-for-fun/129-hello-my-name-is-hold.gif)). |
| 30 | [Eye](previews/just-for-fun/30-eye.gif) | An eye whose iris is a spectrum analyser: fibres light out from the pupil as far as their band of the music is loud, bass to treble and back round the ring. The iris turns slowly and changes colour every 16 beats; the pupil opens wide on each kick, and the eye blinks every 32 beats. |

### Justin's originals

| # | Pattern | Driven by |
|---|---|---|
| 0 | [Orbits](previews/justin-original/0-orbits.gif) | Time; the dots swell on the beat |
| 1 | [Plasma](previews/justin-original/1-plasma.gif) | Time; brightens on the beat |
| 2 | [Disco Ball](previews/justin-original/2-disco-ball.gif) | Touch (spin it); the spots flare on the beat |
| 3 | [VU Meter](previews/justin-original/3-vu-meter.gif) | Sound |
| 4 | [Analog VU](previews/justin-original/4-analog-vu.gif) | Sound |
| 5 | [Star Field](previews/justin-original/5-star-field.gif) | Sound (some stars swell with the bass) |
| 6 | [Name Plinko](previews/justin-original/6-name-plinko.gif) | Your name, typed on the watch; pins flash on the beat |
| 7 | [Tumble](previews/justin-original/7-tumble.gif) | Motion (tilt and shake); the squares swell on the beat |
| 8 | [Marble Maze](previews/justin-original/8-marble-maze.gif) | Motion (a tilt maze game) |

### Devin's Fun Meter

Last in the visualizers build since update 64 (in the full builds it is number 131, in Light Shows,
Beat Shows and in Party). By our friend Devin Throngard, from his PartyPack branch of Justin's
Stopwatch ([deeveaux/Stopwatch](https://github.com/deeveaux/Stopwatch/tree/PartyPack)).

| # | Pattern | Driven by |
|---|---|---|
| 21 in the visualizers build | [Devin's Fun Meter](previews/party-tools/131-devins-fun-meter.gif) | Sound and motion: an old-style dial that measures laughs, the beat and dancing, 0 to 100. Tap to switch between the best 3-second average, live and the peak. Records nothing. |

### Try the visualizers on a Windows PC

The simulator shows the watch face in a window on your computer. Nothing to
install:

1. Open [Stopwatch-Visualizers-Windows.zip](https://github.com/jwinco/Noodling/releases/latest/download/Stopwatch-Visualizers-Windows.zip)
   (the newest, from the project's Releases page); it downloads straight away.
2. In your Downloads folder, right-click the zip, choose **Extract All**, then
   **Extract**. It won't run from inside the zip.
3. Open the folder and double-click **Start with drum loop**. If Windows says
   it protected your PC, click **More info**, then **Run anyway**.

| Key | Does |
|---|---|
| Right arrow | Next pattern (button B on the watch) |
| Left arrow | Previous pattern (button A) |
| Click or drag on the face | Touch |

Each time you switch, the bottom of the face shows the pattern's number,
name and file for a few seconds, such as "23 Sacred Yoni" and
`SacredYoniPattern.cpp`. To change a pattern, ask Claude for it by name or
file. The watch itself never shows this.

**Start with drum loop** plays a built-in drum beat. **Stopwatch Simulator**
listens to the microphone instead. The beat patterns react to the thump of a
kick drum, not to voices or claps, so play dance music with real bass near
the mic. To check the mic itself, go to VU Meter (press Right 3 times) and
talk: its bars move with any sound. If they don't, turn on Settings >
Privacy > Microphone > "Allow desktop apps to access your microphone".

## B14 friend build (the full Party Puck)

(Called simply the full build until update 45.)

Everything above, organised into menus, plus a clock, settings, Molly's
breathing and meditation apps, the party tools, crew messages and a help
button, a lost-and-found mode, timers, Bounce Sesh, a fun meter and a pile of
Easter eggs.

| | |
|---|---|
| ![The clock](previews/totem-os/clock.gif) | ![The menus](previews/totem-os/menus.gif) |
| **The clock** is home: time, date, battery and what's connected. Tap it for the menu. | **The menus**: the home menu, a category, an app, then back out. |
| ![The update 52 menus: home, Light Shows, back](previews/totem-os/menus-update-52/walk-sim.gif) | ![Molly's update 52 menus](previews/totem-os/menus-update-52/walk-sim-molly.gif) |
| **Update 52 menus**: home, into the Light Shows folder, a show, then back out one level at a time. | **Molly's update 52 menus**: For Molly first, then Light Shows. |
| ![Settings](previews/totem-os/settings.gif) | ![Breathe](previews/totem-os/breathe.gif) |
| **Settings**, switching to the light theme and turning on Silent. | **Breathe**, for Molly. |
| ![Timers](previews/totem-os/timers.gif) | ![Bounce Sesh](previews/totem-os/bounce-sesh.gif) |
| **Timers**: John, Molly and Justin's, then adding one with the dial. | **Bounce Sesh**: start, count, stop, rate, tag with an emoji. |
| ![Fun Meter](previews/totem-os/fun-meter.gif) | ![Find](previews/totem-os/find.gif) |
| **Fun Meter**: up to 10, then dancing hard cracks it to 11. | **Find**: hotter and colder, and SHOUT. |
| ![Messages](previews/totem-os/messages.gif) | ![Help](previews/totem-os/help.gif) |
| **Messages**: pick who and what, send; Molly answers. | **Help**: Molly asks for help, then you do (hold A + B). |
| ![Lost](previews/totem-os/lost.gif) | ![Easter eggs](previews/totem-os/easter-eggs.gif) |
| **Lost**: it falls off, lies still a minute, then says whose it is. | **Easter eggs**, all nine. |
| ![Lost lock](previews/totem-os/lost-lock.gif) | ![Dusty](previews/totem-os/92-dusty.gif) |
| **Lost lock**: locked on the If Lost screen; a wrong code does nothing, ABBA unlocks it. | **Dusty**: hatching, stroking, eyes following a finger, feeding and watering. |
| ![Dusty grown up](previews/totem-os/92-dusty-dust-moth.gif) | ![Dusty as an Elder](previews/totem-os/92-dusty-elder.gif) |
| **Dusty as a Dust Moth**: dancing, stroked (it purrs), petted, walking with the tilt, shaken (dizzy). | **Dusty as an Elder**, sulking: silver fur, a third eye on its cheek; stroking brings it round. |
| ![Dusty tickled](previews/totem-os/92-dusty-tickle.gif) | ![Gizmoth's gremlin rules](previews/totem-os/92-gizmoth-gremlin.gif) |
| ![Gizmoth's care buttons (update 50)](previews/totem-os/92-gizmoth-care.gif) | **Gizmoth's care buttons** (update 50): always there in an arc at the bottom, with need rings; it eats, drinks, plays with a ball and goes to bed under a quilt. |
| **Gizmoth's voice** (update 35): with sound, [happy](previews/totem-os/92-gizmoth-voice.mp4) (purr, giggles, munch, play, slurp) and [gremlin](previews/totem-os/92-gizmoth-gremlin-sounds.mp4) (growl, cackle, eek, splash). Every sound on its own: [previews/sounds/gizmoth](previews/sounds/gizmoth/). | |
| **Dusty remembers you** (update 32): tickled (it giggles), hearts for a friend, then off to another app and back: it carries on where it was. | **Gizmoth** (Dusty's new name, update 34) and its three rules: fed after midnight it turns gremlin, a camera flash (hold a finger on the empty space) makes it hide its eyes, watered when full it splits into little fuzzballs. Santa hat in December. |
| ![Stopwatch](previews/totem-os/stopwatch.gif) | ![Tally](previews/totem-os/tally.gif) |
| **Stopwatch**, with laps. | **Tally**: water, drinks and gifts. |
| ![Swarm](previews/totem-os/swarm.gif) | ![Lighter](previews/totem-os/lighter.gif) |
| **Swarm**: you pulse, then Molly sends a wave, a countdown and a colour. | **Lighters up**: Molly's cue opens the Lighter, which sways as the watch rocks. |
| ![Bees](previews/totem-os/bees.gif) | ![Flashlight](previews/totem-os/flashlight.gif) |
| **Bees**: a swarm with a big bee for each friend, scattered by a shake. | **Flashlight**: white at full brightness, tap for red. |
| ![Features](previews/totem-os/features.gif) | ![Follow the Leader](previews/totem-os/follow-the-leader.gif) |
| **Features and Show in menu** (before update 60, when the switches were one Features page): turning off swarm cues, then hiding two groups from the menu. | **Follow the Leader**: Molly leads, so this watch follows her. |
| ![Fireflies](previews/totem-os/fireflies.gif) | ![Heartbeat](previews/totem-os/heartbeat.gif) |
| **Fireflies**: three watches blinking out of step fall into blinking together. | **Heartbeat**: one heart at the crew's average tempo. |
| ![Mood Ring](previews/totem-os/mood-ring.gif) | ![Constellation](previews/totem-os/constellation.gif) |
| **Mood Ring**: Molly's and Justin's moods, blended in the middle. | **Constellation**: friends as stars, nearer when closer. |
| ![Hot Potato](previews/totem-os/hot-potato.gif) | |
| **Hot Potato**: Molly starts it, throws it here, and it burns this watch. | |

### New light shows (update 53)

In Light Shows, Beat Shows, in every full build (B14, Molly's and TAP). Ideas
from the research file's look at other StopWatch projects; none of their
code is used.

| # | Show | What it does |
|---|---|---|
| 123 | [Liquid Light](previews/beat-reactive/123-liquid-light.gif) | Glowing liquid half fills the watch. It stays level as you tilt it, lags behind a quick turn and sloshes back, with waves running across it. Every kick throws up a wave from alternate sides, a burst of bubbles and a brighter glow; the colours step every eight beats. Shake it to splash it about. |
| 124 | [Firefly Jar](previews/beat-reactive/124-firefly-jar.gif) | A glass jar of fireflies. Each one wanders and flashes on its own clock, and every other kick pulls the clocks together, so over a few bars the whole jar flashes on the beat and the glass lights up; when the music stops they drift apart and twinkle. Shake it and they scatter and lose the beat, then find it again. Their colour changes every 16 kicks. |
| 125 | [Koi Pond](previews/beat-reactive/125-koi-pond.gif) | Four koi circle a dark pond under three lily pads, bodies bending through slow, steady turns. Every kick drops a ripple and flicks their tails; the ripples' colour moves on every eight beats. Touch the water and they swim to your finger. |

### DJ Booth (update 54)

For the Hot Santa Rave, where N2N is headlining: three shows the DJ can
steer live from the phone page's **DJ Booth** card, in the B14 friend
build and Molly's (not TAP). Each runs by itself on the beat too, changing
scene and colour as it goes. From the card the DJ can switch every crew
Puck in range to one show (the DJ shows, Celeste's piggy shows, or party
picks like Snow Globe Rave, Ho Ho Ho's, Mirror Ball and Laser Fan), then
pick a scene, a colour, **DROP**, **Strobe** or **Breakdown**. Since update
57 DROP, Strobe, Breakdown and the colours work over every show, not only
the DJ shows: a white flash and rings for DROP, a strobe, a dimmed
breakdown, and a ring of the chosen colour round the edge. Scenes still
only change the DJ shows ([preview over Dragon Piggy](previews/dj-booth/dj-controls-over-dragon-piggy.gif)). Each button on the card has a small picture of its show ([the card](previews/dj-booth/phone-dj-card.png)).

| # | Show | What it does |
|---|---|---|
| 126 | [N2N](previews/dj-booth/126-n2n.gif) ([scenes](previews/dj-booth/126-n2n-scenes.png)) | For N2N's headline set. Four scenes, 32 beats each: his name in neon tubes over a heartbeat trace drawn from the real kicks, a beating heart with "DANCE THERAPY" (his label), a striped retro sunset with neon palms, and a tunnel of neon frames flying out. Original lettering, not his logo. |
| 127 | [Rampage DJ](previews/dj-booth/127-rampage-dj.gif) ([scenes](previews/dj-booth/127-rampage-dj-scenes.png)) | Six Santa Rampage scenes, 16 beats each: the sleigh across the moon, HO HO HO, a candy cane spiral, a snowstorm, presents, and SANTA RAMPAGE in chasing lights. |
| 128 | [Santa Strip](previews/dj-booth/128-santa-strip.gif) ([stages](previews/dj-booth/128-santa-strip-stages.png)) | Santa at a pole under club beams, losing a piece every two bars: the hat flies, then the coat (hairy belly and braces), then the trousers (heart boxers and stripy socks), then a NAUGHTY bar and a HO HO HOT finale with candy canes and hearts. Goofy, nothing shown. |
| 133 | [Turntable](previews/dj-booth/133-turntable.gif) ([scenes](previews/dj-booth/133-turntable-scenes.png)) | Update 57: a DJ deck from above, spinning at a steady 33 1/3. Three scenes: a black record whose played grooves glow with the music and a needle that creeps inward, a see-through coloured record with rings for the bands, and a CDJ-style jog wheel with a ring of lights, BPM and PLAY and CUE. The tone arm, strobe dots, pitch fader and a "DJ" label that turns with the record. Kicks flash the grooves. Also in Just for Fun (TAP too, with a TAP label). |

### Holiday

Quiet, realistic pieces for a work party or a family dinner, first in the
home menu (update 42). Painted pixel by pixel, like Gizmoth. These don't
follow the music: they drift slowly on their own and sway a little when you
move.

| # | Show | What it does |
|---|---|---|
| 94 | [Holly](previews/holiday/94-holly.gif) | A sprig of holly: four waxy, spiny leaves and glossy red berries. The light drifts slowly so the shine slides over the leaves, each leaf trembles on its own, the berries swing a touch behind the sprig, and now and then one catches the light. Tilt or move the watch and it sways. |
| 95 | [Candle](previews/holiday/95-candle.gif) | A cream pillar candle. The flame flickers, stays upright when you tilt the watch and trails when you move; now and then a draught makes it dance. Warm light glows through the wax near the top, the melted pool reflects the flame, and every so often a new drip runs down the side. |

| 108 | [Ornament](previews/holiday/108-ornament.gif) | A red glass ornament on a brass cap and thread, swinging gently, light drifting over it and sparkles twinkling (update 43, from ChatGPT's winter artwork). |
| 109 | [Fireplace](previews/holiday/109-fireplace.gif) | Two glowing logs; the embers flicker and sparks rise (update 43, from ChatGPT's winter artwork). |
| 135 | [Nutcracker Badge](previews/holiday/135-nutcracker-badge.gif) | Update 66 (the owner: "well rendered and life like"): a wooden nutcracker soldier in a gold badge, a 3D model lit like a studio photo (glossy lacquer, brushed gold, a fur beard; [art/nutcracker/](art/nutcracker/)). His jaw cracks down on every kick, his painted eyes glance from side to side, a glint runs round the gold rim (brighter on the beat), the star on his hat flashes every fourth beat, and snow falls behind him. In quiet music he chomps now and then by himself. Tap him and he chomps and looks your way. In every full build, TAP too (Seasonal Lights there). |

More are on the way from paintings (frosted window, poinsettia, pine and
snow, an ornament, a wreath, cocoa, gingerbread): see
[art/originals/holiday/](art/originals/holiday/README.md).

### Santa Rampage

For **Boise Santa Rampage** on **Saturday, December 19th, 2026**: the
costumed bar crawl (Pengilly's Saloon at 7:30, Neurolux at 9:00) that ends at
the **Hot Santa Rave** in the Shrine Social Club basement (10:30 to 2:30: N2N,
Leo Summers, LEGZ b2b SISO, DEEVEAUX b2b Chad Clubb; a fundraiser for the
Idaho Burners Alliance). Since update 62 it is all in the **Seasonal** folder at the bottom of the home menu:
**Santa Rampage** holds the tools, and the fourteen Rampage light shows are in **Holiday Lights**. Everything
hits on the kick.

| | |
|---|---|
| ![Rampage](previews/santa-rampage/rampage.gif) | ![North Pole](previews/santa-rampage/north-pole.gif) |
| **Rampage**: the countdown, then which bar, when the sleigh leaves, who's here and who's missing, the lineup. | **North Pole**: the Rampage cues for every crew Puck. |
| ![Rampage cues](previews/santa-rampage/rampage-cues.gif) | ![Mistletoe](previews/santa-rampage/mistletoe.gif) |
| **The cues**: Ho Ho Ho, Snowstorm, Sleigh's leaving, Spell it out, Rudolph, Naughty or Nice. | **Mistletoe**: Molly holds hers up too, comes close, and it drops. |
| ![Naughty-o-meter](previews/santa-rampage/naughty-o-meter.gif) | ![Naughty Dares](previews/santa-rampage/naughty-dares.gif) |
| **Naughty-o-meter**: dance harder, get naughtier; tap to be judged. | **Naughty Dares**: shake for a dare; hold for Secret Santa. |
| ![Lump of Coal](previews/santa-rampage/lump-of-coal.gif) | |
| **Lump of Coal**: Hot Potato with Krampus's coal. Whoever's left holding it buys a round or takes a dare. | |

| # | App | What it does |
|---|---|---|
| 70 | [Rampage](previews/santa-rampage/rampage.gif) | Tap through three pages. **The route**: a countdown to the night, then "Stop 2 of 3: Neurolux, sleigh leaves in 12m", with the three bars and their times. **The crew**: "7 of 10 elves here", who's missing and for how long (it remembers everyone it heard tonight), and a big **SLEIGH'S LEAVING** button that rallies every crew Puck. **The rave**: the lineup and times. Ten minutes before each move, every Puck pops up "Sleigh leaves in 10!" by itself. |
| 71 | [North Pole](previews/santa-rampage/north-pole.gif) | Six buttons, each a cue every crew Puck in range does at once: **Ho Ho Ho** (three big HOs), **Snowstorm** (a white strobe and a blizzard, for the drop), **Sleigh!** (red and green "SLEIGH'S LEAVING", with the next bar's name), **Spell** (line the crew up: each Puck shows one letter of HOHOHO, RAMPAGE, NAUGHTY, SANTA, XMAS, SLEIGH, BOISE or B14; the button shows the next word), **Rudolph** (a red nose races round the crew, slows and stops on one Puck: they lead) and **Naughty?** (every Puck gets a verdict: NAUGHTY with horns or NICE with a halo). |
| 72 | [Mistletoe](previews/santa-rampage/mistletoe.gif) | A sprig of mistletoe swaying on the beat. When someone in the crew also has Mistletoe open and comes right up close, it drops on both screens with floating hearts: "You and Molly. Kiss, hug or high five: your call. Ask first." A tap waves it off with them for two minutes. |
| 73 | [Naughty-o-meter](previews/santa-rampage/naughty-o-meter.gif) | A dial from NICE to NAUGHTY that climbs as you dance and the music hits, from Angelic to Krampus-level. Tap and Santa judges you. |
| 74 | [Naughty Dares](previews/santa-rampage/naughty-dares.gif) | Shake or tap for a dare card: 16 bar-friendly ones, plus 16 spicy ones (marked SPICY) unless **Spicy dares** is off. Hold the screen for Secret Santa roulette: it spins through everyone in the crew tonight and picks who chooses the next dare. |
| 75 | [Lump of Coal](previews/santa-rampage/lump-of-coal.gif) | The Hot Potato game with a glowing lump of coal. Whoever holds it when it goes off is NAUGHTY: buy a round or take a dare. |

| # | Light show | On the beat |
|---|---|---|
| 93 | [Snowman Globe](previews/santa-rampage/93-snowman-globe.gif) | A snowman in a red scarf and top hat inside a glass globe. Shake the watch: the snow flies up and swirls, more the harder you shake, his scarf streaming in the current; then it drifts down slowly and piles up on the floor, his hat and his shoulders. Tilt it and the pile slides; tap the glass to stir it. On the beat the flakes glint, the lights at his feet blink and the snow gets a small knock. Since update 42 each flake moves on its own (its own weight, a flutter as it falls, its own knocks when shaken) and the piles are smoother and flatter, like Snow Globe Rave's snow ([update 33 version](previews/santa-rampage/update-33-snowman-globe/93-snowman-globe.gif)). |
| 76 | [Ho Ho Ho's](previews/santa-rampage/ho-ho-hos.gif) | "I DO IT FOR MY HO HO HO'S", each HO jumping on its beat, then every four beats it flips to Santa in shades dancing: raise the roof, knee up, hips swaying, "HO!" on the kick. And back. |
| 77 | [Leg Lamp](previews/santa-rampage/leg-lamp.gif) | A fishnet leg lamp in a black heel under a fringed shade, glowing warm on every kick, its shade swaying in time and the fringe swinging. Every eight beats it becomes a kickline of four lamps doing the can-can, alternate legs on alternate beats. It's a major award. |
| 58 | [Dick in a Box](previews/santa-rampage/dick-in-a-box.gif) | A red present with a gold bow bouncing on the kick, little presents going round. Every eighth beat the lid blows off and the gift pops out, censored, with "DICK IN A BOX" in lights. |
| 59 | [Disco Ornament](previews/santa-rampage/disco-ornament.gif) | A mirror-ball Christmas bauble turning, its facets glinting on the kick and throwing flecks of light. A new colour every 16 beats. |
| 60 | [Yule Log Inferno](previews/santa-rampage/yule-log-inferno.gif) | A log fire that roars up on each kick, sparks flying. |
| 61 | [Snow Globe Rave](previews/santa-rampage/snow-globe-rave.gif) | A Boise snow globe floating on black: the kick blasts the snow up and it settles in the breakdowns. Shake the watch to stir it too. |
| 62 | [Light Strand](previews/santa-rampage/light-strand.gif) | Big old-fashioned bulbs on a sagging wire, chasing round on the beat, an inner strand turning the other way. |
| 63 | [Candy Cane Hypno](previews/santa-rampage/candy-cane-hypno.gif) | A peppermint spiral turning steadily, its stripes swelling on the kick; mint green joins every 16 beats. |
| 64 | [Krampus Eyes](previews/santa-rampage/krampus-eyes.gif) | Krampus's slit eyes and horns, a grin that bares its teeth on the kick, and eyes opening in the dark all round. "been naughty?" |
| 65 | [Grinch Heart](previews/santa-rampage/grinch-heart.gif) | The Grinch's heart, floating in a furry green glow, grows one size a beat, three sizes, then bursts into little hearts. |
| 66 | [Ugly Sweater](previews/santa-rampage/ugly-sweater.gif) | Knitted bands of reindeer, snowflakes, trees and hearts scrolling by; red and green trade places every four beats. |
| 67 | [Santa's Belly](previews/santa-rampage/santas-belly.gif) | Santa's belly, belt and buckle, jiggling on every bass hit. HO HO HO. |
| 68 | [Reindeer Stampede](previews/santa-rampage/reindeer-stampede.gif) | Six reindeer and the sleigh across a moonlit sky, galloping in time with the music, Rudolph's nose glowing on the kick. |
| 69 | [Unwrap Me](previews/santa-rampage/unwrap-me.gif) | A present that unwraps a little each beat, ribbon sliding off, bow coming undone, until it bursts: XOXO. |

**North Pole Control** on the phone page has the same cues as big buttons,
plus "3, 2, 1, Snowstorm" for the drop, so the DJ booth can fire them at
every Puck in range of the phone's watch. The watch radio reaches tens of
metres, less through a packed crowd; Pucks further off miss it.

### New Year's Eve

A countdown to midnight from whatever the time is now, then the new year
on every Puck in the crew at once. It goes by the watch's clock, so open the
phone page once that day to set the time (it sets itself when the phone
connects).

| | |
|---|---|
| ![New Year](previews/new-year/new-year.gif) | ![The evening](previews/new-year/countdown-evening.gif) |
| **The last seconds and midnight** (update 72): a champagne bottle shakes through 10 to 1, the cork pops at midnight, then ChatGPT's animated fireworks, confetti and toast, still pictures with twinkling glints, HAPPY NEW YEAR 2027 and a midnight kiss (ask first). The update 21 version: [previews/new-year/update-71/](previews/new-year/update-71/new-year.gif). | **Earlier in the evening**: hours, minutes and seconds to go over ChatGPT's dimmed gold clock, a ring of lights for the minute, sparkling on the beat. |

| # | App | What it does |
|---|---|---|
| 78 | [New Year](previews/new-year/new-year.gif) | In the Party group. Counts down to midnight on the 1st of January from the time now ("2:17:57", or "23d 04:05:06" earlier in the month), sparkling on the beat. The last minute is just the seconds, getting hotter; the last ten are huge, a ring of lights running out each second. At midnight: a white flash, fireworks, HAPPY NEW YEAR and 2027, and every few seconds big red lips for the midnight kiss ("MWAH!", "ask first") with hearts floating up. It keeps celebrating for the first hour of the year. Tap for a practice run. |

**Every Puck at once:** for the last ten seconds and the first minute of the
year, every Puck with its clock set shows the countdown and the fireworks
over whatever it was showing, so the whole crew counts down together.
Silent mode keeps it away, and Settings, Crew, **New Year countdown**
switches it off.

**Easy to find** (update 72): on 31 December and 1 January **New Year's Eve**
is on the home menu under the Clock, and from noon on the 31st the Clock
shows the time left; tap it, then tap again ([GIF](previews/new-year/72-clock-to-countdown.gif)).
At 11:50 pm the countdown opens by itself on every Puck (Settings, Crew,
**New Year at 11:50**). The pictures are ChatGPT's (`art/originals/new-year/`),
made into Puck-sized pieces by `art/new-year/make-art.py`.

### Living Art

Nine paintings ChatGPT made for the Party Puck, brought to life on the
watch: the bright parts swell with light on the beat, waves of light
ripple through each painting in its own direction, gentle tints ease in
every sixteen beats and sparks drift on top. The originals are in
[`art/originals/`](art/originals/), the versions on the watch in
[`art/updated/`](art/updated/).

| | | |
|---|---|---|
| ![Painted Bardo](previews/living-art/83-painted-bardo.gif) | ![Painted Faultline](previews/living-art/84-painted-faultline.gif) | ![Painted Rose](previews/living-art/85-painted-rose.gif) |
| **83 Painted Bardo**: the ring of skulls rocks round the eye, the iris turns and the pupil widens on the beat; light runs out and gold sparks fly. | **84 Painted Faultline**: light pours out through the cracks; a ripple runs through the stone after each beat as it turns slowly. | **85 Painted Rose**: glows from the middle out, breathing in on the beat with a ripple running out through the petals. |
| ![Jellyfish](previews/living-art/86-jellyfish.gif) | ![Mycelium](previews/living-art/87-mycelium.gif) | ![Painted Kundalini](previews/living-art/88-painted-kundalini.gif) |
| **86 Jellyfish**: floats up and down, its bell squeezing on the beat, its tentacles swaying. | **87 Mycelium**: light runs down into the swaying roots; spores rise. | **88 Painted Kundalini**: the serpents slither as light rises up them; gold sparks climb. |
| ![Painted Burn](previews/living-art/89-painted-burn.gif) | ![Painted Disco Ball](previews/living-art/90-painted-disco-ball.gif) | ![Sacred Lotus](previews/living-art/91-sacred-lotus.gif) |
| **89 Painted Burn**: the flames waver and lick upward, surging on the beat; embers rise. | **90 Painted Disco Ball**: swings gently from its top as light sweeps round it; star glints twinkle on the beat. | **91 Sacred Lotus**: glows from its heart out, a ripple running through the petals on the beat; motes of light rise. |

### Gallery

More living art (update 43): twelve photographic pieces ChatGPT made on its own branch, each cut out, set on black and brought to life by the Living Art engine. They react to the beat.

| # | Show | What it does |
|---|---|---|
| 96 | [Iris](previews/gallery/96-iris.gif) | A blue-green iris; it turns slowly and the pupil opens on each beat as a ripple runs out. |
| 97 | [Skull](previews/gallery/97-skull.gif) | An old bone skull; the jaw sways and light rises through it on the kick. |
| 98 | [Moon Jelly](previews/gallery/98-moon-jelly.gif) | A glowing moon jellyfish; the bell squeezes on the beat and its frilled edge drifts. |
| 99 | [Crystal Egg](previews/gallery/99-crystal-egg.gif) | A purple and teal crystal egg; light runs round it and sparkles twinkle. |
| 100 | [Alien Glow](previews/gallery/100-alien-glow.gif) | A soft, furry glowing dome that breathes on the beat. |
| 101 | [Obsidian](previews/gallery/101-obsidian.gif) | A rough purple obsidian stone turning slowly, light catching its edges. |
| 102 | [Serpent](previews/gallery/102-serpent.gif) | A glowing serpent head; waves slither through it. |
| 103 | [The Man](previews/gallery/103-the-man.gif) | A carved wooden effigy, arms raised; it flickers like flame and embers rise. |
| 104 | [Flip Lighter](previews/gallery/104-flip-lighter.gif) | An open purple flip lighter; the top flickers and sparks rise. |
| 105 | [Honeybee](previews/gallery/105-honeybee.gif) | A honeybee hovering and swaying, golden pollen drifting. |
| 106 | [Mirror Ball](previews/gallery/106-mirror-ball.gif) | A purple and teal mirror ball swinging gently, its tiles twinkling. |
| 107 | [Grill Dog](previews/gallery/107-grill-dog.gif) | A grilled hot dog in its bun, bobbing, light rippling out on the kick. |

### Dragon Piggy

For our friend Celeste (update 45, redone in 47): the piggy herself, two
badges, two name signs and four photos as living art, all on the beat, in
the B14 friend build and Molly's (not TAP). The piggy is an original drawing.
The rest are pictures: the owner's photos of Celeste and ChatGPT's badges
and lettering, as received in
[art/originals/celeste/](art/originals/celeste/) (ChatGPT's round crops of
the photos are the ones used since update 47). Since update 47 they are
drawn at full detail ("sharp"), and the photos keep skin tones out of the
beat's brightest flash. Earlier versions are kept: update 45's crops in
[art/updated/celeste/update-45-claude-crops/](art/updated/celeste/update-45-claude-crops/),
their previews in [previews/celeste/update-45/](previews/celeste/update-45/),
and the first drawn badges (taken out in update 46) in
[previews/celeste/removed-update-46/](previews/celeste/removed-update-46/).

| # | Pattern | What it does |
|---|---|---|
| 115 | [Dragon Piggy](previews/celeste/115-dragon-piggy.gif) | **Archived in update 73** (off the menus, kept: `archive/light-shows/`). A round pink piglet with little horns, bat wings that flap steadily and a spiky tail that wags. She hops on each kick and snorts puffs of fire, a big burst every fourth beat; the fire changes colour every 16 beats (orange, blue, pink, green). She blinks and looks about, and embers drift in quiet music. |
| 114 | [Team Celeste](previews/celeste/114-team-celeste.gif) | **Archived in update 73** (off the menus, kept: `archive/light-shows/`). Living art: ChatGPT's Team Celeste badge, a glowing orb with a star and a crescent moon, swinging gently; light sweeps round it on the beat and stars twinkle. |
| 116 | [Piggy Badge](previews/celeste/116-piggy-badge.gif) | **Archived in update 73** (off the menus, kept: `archive/light-shows/`). Living art: ChatGPT's little red dragon piggy over the words "dragon piggy"; light rises through it on the kick, it pops out a little and embers float up. |
| 121 | [Celeste Letters](previews/celeste/121-celeste-letters.gif) | Living art: "Team Celeste" in cyan to lilac letters that pop on each kick, with light rising through them and twinkles round them. |
| 122 | [Piggy Letters](previews/celeste/122-piggy-letters.gif) | Living art: "Dragon Piggy" in fire-coloured letters that waver like heat, with embers rising. |
| 117 | [Laser Piggy](previews/celeste/117-laser-piggy.gif) | Living art: a purple dragon pig shooting rainbow lasers under a disco ball, swaying gently from the ball; light runs out from the middle on each kick and sparkles twinkle. |
| 118 | [Fight For Love](previews/celeste/118-fight-for-love.gif) | Living art: Celeste dancing in a web of golden light; the light lines ripple out on each kick and gold sparks fly outward. |
| 119 | [Laser Halo](previews/celeste/119-laser-halo.gif) | Living art: Celeste in shades and a fur coat under a halo of lasers; the rays ripple out on the kick and the sequins sparkle. |
| 120 | [Shades Duo](previews/celeste/120-shades-duo.gif) | Living art: Celeste and a friend in party shades on a burst of colour rays; light sweeps round the rays with the beat. |

### ChatGPT's Takes (no longer in the menu)

ChatGPT's own code, added so it could be compared with Claude's. The owner
took the group off the menu in update 36; the pattern stays in the code and
its preview stays here.

| # | Pattern | What it does |
|---|---|---|
| 82 | [Bardo Reimagined](previews/chatgpt/82-bardo-reimagined.gif) | ChatGPT's version of Bardo: 160 layered iris fibres in cyan, violet, magenta and gold, a deep black pupil with reflections, and 18 skulls whose eyes light as a wave runs round them. Added as written. |

![The three Bardos](previews/comparisons/bardo-three-ways.gif)

Left to right: Claude's Bardo (79), ChatGPT's Bardo Reimagined (82), and
ChatGPT's painting brought to life by Claude (83).

### How to use it

| On | Tap the screen | Press B (top right) or A | Hold B | Hold A |
|---|---|---|---|---|
| The clock | Opens the menu | Opens the menu | Brightness | **Flashlight** (can be switched off in Settings, Extras) |
| A menu | Opens that row (or drag to scroll) | Moves down or up | Opens the highlighted row | Back |
| An app or light show | Goes to the app (some react to touch) | Next or previous in its group | Brightness | Back to its menu |
| Anywhere | | | Hold **A and B together**, let go after 2 seconds: **ask the crew for help** (again to cancel). Let go after 4 seconds: **sleep**, and a top button wakes it (update 61) | |

Holding A from the home menu goes back to the clock. The watch starts on the
clock; Settings can make it start on the last app instead.

### The menu

Update 52 tidied the home menu: all the light shows live in one **Light
Shows** folder, similar groups were merged, the lists no longer wrap round,
and **Settings is always the last row**. Holding A goes back one level.
Update 62 moved everything for the holidays (New Year, the Christmas lights and Santa Rampage)
into a **Seasonal** folder, so the rest of the menu is for any night out.

| Group | What's in it |
|---|---|
| Clock | Time and date |
| For Molly | Molly's edition only, first there: patterns 16 to 25, Bardo, Faultline, Living Faultline, Moon, Radiance, Rose Petal, Orchid Petal, Teal Slate |
| **Light Shows** (folder) | Opens a smaller list of the groups below |
| - All Light Shows | Every light show in one long list (minus any group hidden in Show in menu) |
| - Beat Shows | Patterns 9, 10 and 12 to 15, Devin's Fun Meter (131, since update 63), then Justin's 1 to 4 (update 71: 0, 5 and 11 archived; 6 to 8 and 123 to 125 moved to Games) |
| - Living Art | Living art 83 to 87, 89 and 91, and the photographic pieces 96 to 99, 101 and 107 (the rest archived in update 71) |
| - Just for Fun | Banana, Hot Dog, Eye, Gate B14, Hello My Name Is, Turntable (The Burn archived in update 71) |
| - Dragon Piggy | For Celeste: Celeste Letters, Piggy Letters, Laser Piggy, Fight For Love, Laser Halo, Shades Duo (Dragon Piggy, Team Celeste and Piggy Badge archived in update 73) |
| - N2N and the Turntable | N2N and Turntable, which the DJ booth can steer (not TAP) |
| Crew | Crew (radar and sync), Find, Messages, If Lost, and the Swarm apps: Swarm Cues, Follow the Leader, Fireflies, Heartbeat, Mood Ring, Constellation, Hot Potato, Lighter, Bees |
| Party | Fun Meter, Devin's Fun Meter, Dance Score, Bounce Sesh, Gizmoth, Set Times, Tally |
| Games | Update 71: Marble Maze, Tumble, Name Plinko, Liquid Light, Firefly Jar, Koi Pond |
| Tools | Boise Arrivals, Flashlight, Timers, Stopwatch |
| Wellness | Breathe, Meditate, Ear Guard |
| **Seasonal** (folder) | Update 62. Not in All Light Shows |
| - New Year | The countdown to midnight |
| - Holiday Lights | Holly, Candle, Ornament, Fireplace, Nutcracker Badge, Snowman Globe, the fourteen Rampage light shows (Ho Ho Ho's, Leg Lamp, 58 to 69), Rampage DJ, Santa Strip. TAP: Seasonal Lights |
| - Santa Rampage | Rampage, North Pole, Mistletoe, Naughty-o-meter, Naughty Dares, Lump of Coal. TAP: North Pole, without Rampage |
| Settings | Always the last row. See below |

### Settings

Since update 60 (copied from the Kids Puck's update 28) Settings is ten
rows: Brightness, then a page for each topic. Tap a page to open it, hold A
to go back. Each switch is on its topic's page; the switches, what they're
saved as and the phone commands didn't change.

| Page | What's on it |
|---|---|
| Brightness | Opens the brightness screen |
| Screen | Theme, Background, Colours (Molly's edition), Clock, Name on clock, Start with, Show in menu |
| Sound and beat | Beat sensitivity, Deep bass mic, Keep time, Pet sounds, Meditation bell (Molly's edition), Ear warnings, Buzz for alerts |
| Crew | Party night, Silent, Crew sync, Crew messages, Swarm cues, Follow the leader, DJ booth, Rampage cues (Seasonal cues in TAP), New Year countdown, New Year at 11:50 |
| Safety | Help button, Fall alert, Lost screen, Lost lock, Party mode auto-lock, Water reminder |
| Battery and power | Battery, Battery saver, Off at 3%, Calm screens, Fast charge, Port power, Top buttons sleep, Turn off |
| Connections | Bluetooth, Wi-Fi |
| Gizmoth | Stage, Fill up, New egg |
| Extras | Easter eggs, Flashlight shortcut, Mistletoe, Spicy dares |
| System checks | This Puck has (the update), Puck log, Speed check, Battery, Touch check, About |

The rows that aren't on/off switches:

| Row | What it does |
|---|---|
| Theme | Dark (the default, kind to the battery) or Light, for the clock and menus. The light shows stay as they are. |
| Background | Behind the clock and menus: Black (the default), Midnight, Plum, Teal, Wine or Forest, pale versions with the light theme. Tap to step through (update 44). The light shows stay on black. |
| Clock | 12-hour or 24-hour |
| Start with | The last app (the default since update 67; the Clock after a crash), or the Clock |
| **Show in menu** | Hide any group (Beat Shows, Crew, Holiday Lights, ...). Tap a group to switch between Shown and Hidden. A hidden light show group also leaves All Light Shows. Updates 52 and 62 reset everyone's choices to all shown. |
| Silent | No pop-ups over the patterns (crew calls, ear warnings) and no swarm cues |
| Bluetooth | On so the phone page can connect; off saves battery. Shows whether a phone is connected. |
| Wi-Fi | Whether Boise Arrivals may use Wi-Fi, and which network is set up |
| Battery | How full, and whether it's charging (also always in the top row). Since update 53 it times each run: "2h 40m off charger" while running, and while charging how long the last full run lasted. A run that started before the watch was turned on shows as "on for". |
| **Puck log** (Watch log in TAP; called Watch log until update 68) | Update 65 (from the Kids Puck's update 29): what the watch has done since it started (apps opened, alerts, slow frames, free memory every 20 s), newest first, and on a tap the last crash it saved: after a crash or freeze the start screen says "Saved: Settings, System checks, Watch log". Drag to scroll. The phone page's Watch log card shows it and downloads it as a file to send. Update 67 (Kids Puck update 31): a third page, **Speed check** (the slowest frames, drawing, sounds, speaker and mic since the start; its own row in System checks, phone `speed`), the log kept in two memories, and Copy on the phone page. [Preview](previews/totem-os/134-watch-log.gif) |
| **Archived light shows** | Update 71: 25 shows off the menus, not deleted. [archive/light-shows/](archive/light-shows/README.md) has the PDF of every show as it was in update 70, a picture of each archived one and how to bring it back. |
| **Hold to change the name** | Update 71: on Hello My Name Is and Name Plinko, hold a finger for a second to open the keypad; a tap only shows how. Hello My Name Is shows the phone's Bluetooth name when none has been typed. |
| **Off at 3%** | Update 70, from the Kids Puck (Settings, Battery and power, on): at 3% for 20 s and not plugged in, a 10 s "Charge me!" picture, then it turns itself off so the clock keeps the time (its own backup lasts only seconds). Plugging in stops it. |
| **Party night** | Update 69: one switch for a night out (Settings, Crew, off to start). Silent off; fall alert, crew messages, Buzz for alerts, battery saver and party mode auto-lock on. Off puts each back as it was. |
| **Calm screens** | Update 69 (Settings, Battery and power, on): the Clock and other still screens draw 30 times a second instead of 60, to save battery. |
| **Buzz for alerts** | Update 65 (the owner asked): the watch vibrates for messages and alerts. Two buzzes for a message, a meet-up or any pop-up; a long one for a fall, the hot potato or someone looking for the crew; three for a timer, a SHOUT or a call for help. Silent stops them, except a call for help. Off here stops them all. Untested on a watch: tell us if it is too strong or too weak. |
| **Touch check** | Update 56 (from the Kids Puck): tap five dots as they appear and the watch works out how far off its touch is and fixes it, says which dot was furthest off, then shows four bubbles where Gizmoth's buttons are to try it, with again and undo. The phone command `touchreset` undoes it. Since update 61 every watch starts with a built-in fix, the average of two of the owner's watches, and "undo" goes back to that. [Preview](previews/totem-os/132-touch-check.gif) |
| About | Party Puck, on Justin Belcher's Stopwatch |
| Turn off | Tap twice to turn the watch off (a true power-off: the power button starts it again) |

**Beat** (Settings, Sound and beat, since update 39), for when the lights miss kicks or
flash on the wrong things. Try one change at a time during a song.

| Row | What it does |
|---|---|
| Sensitivity | 1 to 5; tap to step through. 3 is normal. Lights missing kicks in a quiet room or from a phone speaker: turn it up. Flashing on talking or on the bass line: turn it down. |
| Deep bass mic | Off at first. On lets the microphone hear the deep bass under 200 Hz that the watch normally cuts. May help in a club with big subwoofers; may make things worse. |
| Keep time | Off at first. On: once the kicks come steadily, a kick the watch misses still gets its flash (a moment late, up to four in a row), and a hit between beats is ignored. |

The light shows build (the visualizers) has no Settings, so it always uses
3, with both switches off.

![Settings, Beat](previews/totem-os/39-settings-beat.gif) (recorded before update 60, when these were their own Beat page)

![Settings, every page](previews/totem-os/60-settings-pages.gif)

**The switches** (each on its page of Settings, in brackets). Each is on to
start with unless it says otherwise; tap one to turn it off or on again. All
are remembered when the watch turns off.

| Switch | What turning it off does |
|---|---|
| Crew sync (Crew) | Your lights stop changing with the crew's (shows the crew code) |
| Crew messages (Crew) | The crew radio only runs in the crew apps: messages, help calls, meet-up spots and swarm cues only reach you there. Saves battery. |
| Swarm cues (Crew) | Friends' cues (pulse, wave, countdown, lighters, bees, colour) no longer play on your watch. You can still send them. |
| Follow the leader (Crew) | Your watch no longer copies a crew leader's pattern. You can still lead. |
| Help button (Safety) | Holding A and B does nothing (if help is on, it's cancelled) |
| Fall alert (Safety) | A drop no longer tells the crew or the phone page |
| Lost screen (Safety) | The If Lost screen no longer comes up by itself after a fall (the If Lost app still works) |
| Ear warnings (Sound and beat) | No "earplugs?" warnings. Off to start; since update 56 it can be turned on here without the phone page (set for 98, which matched a phone) |
| Water reminder (Safety) | No hourly nudge from Tally to drink water |
| Battery saver (Battery and power) | The screen no longer dims below 20% battery |
| Off at 3% (Battery and power) | Runs until flat; the clock may lose the time (update 70) |
| Calm screens (Battery and power) | Still screens draw 60 times a second again (update 69) |
| Party night (Crew) | Off to start; on sets the night's alerts and safety switches, off puts them back (update 69) |
| Fast charge (Battery and power) | Off to start (update 58). On, the watch charges at 425 mA (normal is 185 mA) while plugged in and under 80%, and dims its screen meanwhile to stay cool; Settings, Battery says "fast charging". A quick top-up before a night out; leave it off for everyday charging |
| Flashlight shortcut (Extras) | Holding A on the clock opens the menu instead of the Flashlight |
| Lost lock (Safety) | Lost mode no longer locks the watch, even with an unlock code set |
| Party mode auto-lock (Safety) | Off to start. On, the watch locks after lying still with no phone connected for the time chosen on the phone page (15 to 120 minutes) |
| Rampage cues (Crew) | Friends' Santa Rampage cues (Ho Ho Ho, Snowstorm, ...) and the "Sleigh leaves in 10" pop-ups no longer play on your watch |
| Mistletoe (Extras) | Mistletoe never drops on your watch, whoever comes close |
| Spicy dares (Extras) | Naughty Dares deals only the bar-friendly deck |
| New Year at 11:50 (Crew) | The countdown no longer opens itself at 11:50 pm on the 31st |
| New Year countdown (Crew) | The last ten seconds and the midnight fireworks no longer take over your screen. The New Year app still works |
| Buzz for alerts (Sound and beat) | No vibration for messages and alerts (update 65) |
| Pet sounds (Sound and beat) | Gizmoth stops chirping through the speaker (Silent mode quiets it too) |
| DJ booth (Crew) | On to start (update 54). Off, the DJ's phone can't switch your show or steer the DJ shows. Not in TAP |
| Top buttons sleep (Battery and power) | On to start (update 61, from the Kids Puck). Holding both top buttons 4 seconds and letting go puts the watch in its deepest sleep; either top button wakes it. Not while locked or in the first 15 seconds. Off, holding both only asks for help, at 2 seconds as before. Sleep battery use unmeasured. [Preview](previews/totem-os/61-top-buttons-sleep.gif) |
| Port power (Battery and power) | Off to start (update 53). On powers the accessory (Grove) port on the side for an add-on such as a light; it uses battery. Off, the watch switches the port's power off at start, since nothing uses it yet |
| Name on clock (Screen) | On to start (update 56). Off, the clock doesn't show the watch's name under the battery |
| Easter eggs (Extras) | No secret code, fortunes, upside-down view, 11:11, 14:14, burn night or July 4th hot dogs. Birthdays still show. |

The top row of the clock and menus shows Bluetooth, Wi-Fi, how many of the
crew are near, a crossed-out bell when silent, and the battery.

### The apps

The **Clock, Breathe and Meditate** are calm on purpose: they ignore the
music and keep the microphone off. Everything else reacts to the beat.

| # | App | What it does |
|---|---|---|
| 36 | [Clock](previews/totem-os/clock.gif) | The watch's own name under the battery (update 56, [preview](previews/totem-os/36-clock-name.gif)): its Bluetooth name, "Puck Justin", or a code like "Puck 3F7A" until a name is set, so friends can tell whose is whose. The time and date, with a dot sweeping round for the seconds. Under the date: your camp (from "If lost" on the phone page), how long to the next sunrise or sunset, and the moon's phase. It gets the time from the phone page each time the phone connects. |
| 37 | [Breathe](previews/totem-os/breathe.gif) | For Molly: a lotus opens as you breathe in and closes as you breathe out, with the words and a countdown. Tap to change the rhythm: Calm (in 4, out 6), Box (4, hold 4, out 4, hold 4) or 4-7-8. |
| 38 | [Meditate](previews/totem-os/meditate.gif) | A meditation timer (Molly's edition has her own, below). Tap the left or right to choose 1 to 30 minutes, the middle to begin or pause. A ring of light empties round a softly breathing glow; at the end a lotus blooms and the screen gently brightens, a bell for the eyes. |
| 42 | [Timers](previews/totem-os/timers.gif) | Up to ten named countdowns at once ("John 1:00", "Molly 1:00", "Justin 0:30"). Tap **+**, type a name of up to 10 letters, press B, then tap one of the times round the dial (5, 15, 30, 45 minutes, 1, 1:15, 1:30, 1:45, 2 hours) or turn the dial with a finger for any time up to 12 hours, and tap START. In the list, tap a timer to pause it, hold it to delete it. They keep running in any app (and while the watch is off, once the clock is set), and pop up "Time's up!" when done. Can also be started from the phone page. |
| 43 | [Fun Meter](previews/totem-os/fun-meter.gif) | How much fun you're having, 1 to 10: tap the middle's left or right side, or put a finger on the dial. Cool blue at 1 to hot red at 10, pulsing on the beat. At 10, dance hard for three seconds and it cracks open to **11**, with sparks and THIS ONE GOES TO 11. The crew sees your level on Find. |
| 131 | [Devin's Fun Meter](previews/party-tools/131-devins-fun-meter.gif) | Update 55, made by our friend Devin Throngard (his PartyPack branch of Justin's Stopwatch, [deeveaux/Stopwatch](https://github.com/deeveaux/Stopwatch/tree/PartyPack)), brought in as he wrote it. An old-style dial that measures the fun around you, 0 to 100. **LAUGH** lights for bursts of laughter, **BEAT** for a steady beat, **MOVE** for dancing in a steady rhythm, and dancing in time with the music scores extra. Tap the dial to switch between the best 3-second average, live, and the all-time peak. It listens on the watch only and records nothing. In the simulator, hold **D** to dance. Every full build, in Party and (since update 63) Light Shows, Beat Shows. Update 63 has Devin's newest dial with the straight-edged window (18 December); the update 55 preview is in [previews/party-tools/update-55/](previews/party-tools/update-55/). |
| 44 | [Bounce Sesh](previews/totem-os/bounce-sesh.gif) | Counts thrusts or bounces from the motion sensor. Tap START, hold the screen (or press a button) to stop. Shows the count, time and pace live, then rates the session out of 10 (from "Just stretching" to "LEGENDARY") with its pace, top pace, power, rhythm and longest run. Tag it with an emoji (heart, fire, star, laugh, wow, sweat, crown, 100); add a comment on the phone page. History keeps the last 40, with the date and time. It only counts while it's on screen. |
| 92 | [Gizmoth](previews/totem-os/92-dusty.gif) (called Dusty until update 34) | A pet that lives on the watch: a fluffy, glowing playa dust moth, painted pixel by pixel for the OLED. Its fur is lit like a real ball of fluff, with glowing tips that shift colour; its eyes are big, deep and glossy, with real highlights. Cute at first glance, then a little off: the eyes don't match and one wanders, now and then it blinks sideways with a milky inner lid, its legs have one joint too many, its wings have eyes on them, and sometimes it smiles with far too many tiny teeth. Tap the egg five times to hatch it; it grows from **Grub** to **Dust Moth** (after 6 hours, with wings and feathery antennae) to **Elder** (after 3 days: silver fur, and a third eye on its cheek). Its eyes follow your finger. **Stroke** it and it purrs, squints and blushes, its fur rippling; **tap** it to pet it (now and then it nips). Tilt the watch and it walks to the low side; shake it and its eyes spin. Music makes it dance: a steady sway and fluttering wings, with its fur tips, antennae and pupils flaring on the beat. In a quiet room it dozes off. Its care buttons are always there in an arc at the bottom (since update 50, ideas from the Kids Puck): **Feed** (a burrito; you see the snack, a sequin, half a burrito, a lost earring, eaten in three bites), **Water** (a glass it tips up and drains), **Play** (a beach ball bounces on its head) and **Sleep** (a quilt, moon and stars; a sun to wake it). The ring round each shows how full that need is, and a needed one bounces and flashes. A tap anywhere else pets it (hearts float up). Settings, Gizmoth sets its stage, fills it up or starts a new egg. [Care buttons](previews/totem-os/92-gizmoth-care.gif). It never dies: neglected, it sulks (matted fur, more nipping) until it's looked after. Back after an hour or more away, it hops and greets you. [Dust Moth](previews/totem-os/92-dusty-dust-moth.gif), [Elder](previews/totem-os/92-dusty-elder.gif). Since update 34 it has three rules. Fed between midnight and 6 am it turns into a **gremlin** for about 45 minutes (green, spiky, red-eyed, rude, headbanging; strokes and light calm it). Hold a finger on the empty space round it for a **camera flash**: it hides its eyes. **Water** it when it's full and little fuzzballs pop out; tap them to pop them. Santa hat in December. [Gremlin rules](previews/totem-os/92-gizmoth-gremlin.gif). The first, cartoon Dusty (update 27) is kept in `previews/totem-os/dusty-update-27-cartoon/`. |
| 45 | [Stopwatch](previews/totem-os/stopwatch.gif) | Tap the middle to start and stop, the bottom for a lap or to reset. Keeps running in other apps. The ring pulses on the beat. |
| 46 | [Tally](previews/totem-os/tally.gif) | Four counters for the night: water, drinks, gifts given, gifts got. Tap to add one, hold to take one off. If no water's been counted for an hour it reminds you to drink some. Resets 12 hours after the last change. |
| 48 | [Swarm Cues](previews/totem-os/swarm.gif) | Tap a cue and every crew watch in range does it at the same moment: **Pulse** (four flashes together), **Wave** (a flash that goes round the crew three times), **Countdown** (3, 2, 1, then a big flash, for the drop), **Lighters up** (everyone's watch opens the Lighter), **Bees** (everyone's opens the Bees) and **Colour** (every screen glows the colour the button shows when you tap it). It shows who started it. Friends' watches join in while their crew radio is on (Crew messages or Crew sync on, plus Swarm cues on and Silent off, all in Settings, Crew). The radio can't tell where people stand, so the wave goes round in a fixed order rather than across the room. Also on the phone page. |
| 49 | [Lighter](previews/totem-os/lighter.gif) | Hold it up. The flame always burns upward whichever way the watch is tilted, and trails behind and swings back when you wave it. It flares and throws sparks on the beat, gutters when shaken, and a tap snaps it off and on. Each crew member with their Lighter up makes yours burn taller ("+2 lighters"). |
| 50 | [Bees](previews/totem-os/bees.gif) | A swarm over a honeycomb: a dozen bees of your own and five more for each crew member in range, with each friend as a big bee carrying their name. The swarm bursts out and the comb glows on every beat; a shake scatters them, a finger leads them, and tilting the watch sideways drifts them. |
| 51 | [Flashlight](previews/totem-os/flashlight.gif) | The whole screen white at full brightness, whatever the brightness setting; tap for red (easier on eyes used to the dark) and back. Brightness goes back to normal when you leave. Steady on purpose, not beat-reactive: a light to see by. In Tools, and **holding A on the clock** opens it straight away. Full white is the biggest battery drain there is. |
| 52 | [Follow the Leader](previews/totem-os/follow-the-leader.gif) | Tap **LEAD** and every crew watch in range switches to whatever you pick, as you pick it, until you tap **STOP**. Followers see "Following (name)". Someone who changes pattern by hand stops following until the leader leads again, or until they tap **FOLLOW** here. Rings pulse and names bob on the beat. Needs "Follow the leader" and "Swarm cues" on in Settings, Crew. |
| 53 | [Fireflies](previews/totem-os/fireflies.gif) | A meadow at night. Your firefly blinks in the middle on its own clock; each friend on Fireflies blinks around it on theirs. Every watch nudges its clock toward the blinks it hears, so within half a minute the whole crew blinks as one, the way real fireflies do. A bar shows how in sync you are; the grass sways and little fireflies spark on the beat. |
| 54 | [Heartbeat](previews/totem-os/heartbeat.gif) | Finds the music's tempo (BPM) and shares it. The big heart beats at the average of everyone on Heartbeat, with each friend's tempo in a small heart below, and jumps on every kick. |
| 55 | [Mood Ring](previews/totem-os/mood-ring.gif) | Tap a colour on the ring for your mood; the crew sees it. Friends' moods are dots with names, and the middle glows everyone's blended: a strong colour when the crew agrees, pale when it doesn't. Tap the middle to clear yours. Throbs on the beat. |
| 56 | [Constellation](previews/totem-os/constellation.gif) | You are the bright star in the middle; each friend in range is a star, nearer the middle and brighter the closer their watch is, joined into a constellation. The radio can't tell direction, so each friend keeps their own spot in the sky. Twinkles on the beat. |
| 57 | [Hot Potato](previews/totem-os/hot-potato.gif) | Tap **START** to hold a hot potato; tap or shake to throw it to a random friend in range, who must throw it on. Nobody knows when it goes off (15 to 40 seconds). When it does, every crew watch pops up who got burned. It throbs on the beat and smokes more the longer you hold it. Needs a friend in range. |

### Party tools

#### Your crew

For friends who all have these watches. Everyone in a crew types the same
crew code on the phone page (it starts as B14). The watches talk to each other
directly by radio, so this works with no Wi-Fi or phone signal. How far it
reaches in a crowd hasn't been measured yet; expect tens of metres, less
through bodies and pockets.

| # | Pattern | What it does |
|---|---|---|
| 40 | [Find](previews/totem-os/find.gif) | **Hot and cold** for one crew member: the arc fills and turns from blue to red as you get closer (from their radio signal, so it's rough and can't tell which way). Tap the left or right to choose who. **SHOUT** makes their watch strobe and flash HERE! for 30 seconds; a tap or either button on their watch stops it ([GIF](previews/totem-os/41-shout-tap-to-stop.gif)). Anyone who has asked for help, or whose watch is lost, comes first. |
| 41 | [Messages](previews/totem-os/messages.gif) | Ready-made messages to one friend or the whole crew: Where are you?, I'm OK, You OK?, Meet at camp, On my way, Need water, Leaving soon, Come dance!, Love you, Bathroom run. Tap the top to choose who, the arrows for the message, SEND. What comes in pops up on any app and is listed below. |
| 39 | [If Lost](previews/totem-os/lost.gif) | "If found, please return to": your name, phone, email and camp, typed on the phone page. It also shows by itself if the watch falls off (see the fall alert and Lost screen in Settings, Safety), and locks there if you set an unlock code (the lost lock). Not beat-reactive: it should be easy to read. |
| 31 | [Crew](previews/party-tools/31-crew.gif) | **Find my crew**: a radar showing friends' names, closer to the middle the closer they are (it can tell how near, not which way). Tap **Call crew** at the top and every crew watch flashes "(your name) is looking for the crew!" Tap **Sync** at the bottom to turn **crew sync** on: then when anyone changes pattern, every crew watch with sync on changes too. The rings pulse on the beat. |

**Help button**: hold A and B together for two seconds, anywhere, and let go
(since update 61; past four seconds it sleeps instead). Every
crew watch in range shows "(your name) NEEDS HELP" with how close you are,
again every 20 seconds and even on Silent, until you hold A and B again; a
red ring shows on your own watch while it's on. Open **Find** to walk
toward them.

**Meet-up spot**: type one on the phone page and it pops up on every crew
watch.

**Fall alert**: if the watch drops (a moment of falling, a knock, then lying
still), the crew's watches say so, and the phone page if it's open. After a
minute lying still it shows the If Lost screen until a button is pressed.
It can be fooled, so it can be turned off in Settings, Safety (and the
Lost screen separately).

**Lost lock** (update 15): choose an unlock code of 4 to 8 presses of A and
B in the phone page's Lost lock section. Lost mode then locks the watch on
the If Lost screen, with a padlock: a finder can read who to return it to
but can't use it, and turning it off and on stays locked. Press the code on
the watch (a dot lights for each press) or tap **Unlock my watch** on the
phone page. Holding A and B for help still works. **Party mode** also locks
it after 15 to 120 minutes lying still with no phone connected, showing
"Lost?". The phone page has no password yet, so anyone who connects could
unlock it: it stops a stranger using it, not a determined thief.

#### Look after yourself

| # | Pattern | What it does |
|---|---|---|
| 32 | [Ear Guard](previews/party-tools/32-ear-guard.gif) | How loud it is, and how much of tonight's safe sound dose you've used (85 dB for 8 hours, half the time for every 3 dB louder). Blue is fine, amber loud, red damaging. Once calibrated on the phone page, any pattern shows an "earplugs?" warning at each half dose and when it stays above 105 dB. |
| 33 | [Dance Score](previews/party-tools/33-dance-score.gif) | Counts how hard you've danced since the watch was turned on, from its motion sensor, whatever pattern is showing. The ring fills with how hard you're dancing right now, sparks fly on the beat, and it rates you from "chilling" to "LEGEND". |

#### Festival info

| # | Pattern | What it does |
|---|---|---|
| 34 | [Set Times](previews/party-tools/34-set-times.gif) | The time, who's on now and who's up next on each stage, with a countdown ring that fills over the last hour before the next set and glows on the beat. Paste the schedule in on the phone page. |

#### Easter eggs

| Egg | How to find it |
|---|---|
| Gate B14 | The clock at 14:14 lights up the gate sign. |
| 11:11 | The clock sparkles: make a wish. |
| G'day mate | Turn the watch upside down on the clock. |
| Fortune | Shake the watch on the clock. |
| Birthdays | Add them on the phone page; the clock wishes them happy birthday all day. |
| Burn night | On the Saturday before Labor Day the clock says BURN NIGHT and The Burn burns every 16 beats instead of 48. |
| Fourth of July | For ten seconds at the top of each hour, hot dogs rain down over whatever is showing. |
| Mega Banana | Press B B A A B A on the clock (the first B opens the menu; keep going). Any button goes back. |
| Banana for scale | Tap Dance Score 11 times quickly. |
| These go to 11 | When 11 of the crew are in range: THIS ONE GOES TO 11. And the Fun Meter, of course. |

#### Boise

| # | Pattern | What it does |
|---|---|---|
| 35 | [Boise Arrivals](previews/party-tools/35-boise-arrivals.gif) | An arrivals board following a friend's flight into Boise, live: how far, how high, how long, with a little plane creeping toward BOI. The gate is, of course, B14. When it touches down, the Gate B14 landing intro and party start. Set the flight number on the phone page, then turn on **Follow flights** there: the phone looks the flight up and passes it to the watch over Bluetooth, no hotspot needed. (Or give the watch Wi-Fi, such as your phone's hotspot, and it looks flights up itself.) With no flight set, it follows whichever plane is landing in Boise next. |

Flight positions come from [adsb.lol](https://adsb.lol), a free community
feed of the radio beacons planes send out. The preview uses a pretend flight.

### The phone remote

A web page that talks to the watch over Bluetooth: next and previous pattern,
pick one from a list, brightness, your name, your crew code, crew sync, call
the crew, set times, the clock, the Boise flight, the ear guard's
calibration, **Find my watch** (makes it strobe), **If lost** details,
timers, a meet-up spot for the crew, birthdays, your location (for sunrise
and sunset), the **Bounce Sesh** history with emoji and comments, the **Swarm** cues, and the **DJ Booth** card (put every crew Puck on one show and steer it live: DROP, Strobe, Breakdown and colours on any show, scenes on the DJ shows; not on TAP's page). What
the watch has to tell you (a crew member needs help, a fall, time's up) shows
at the top while it's connected. Its **Follow flights** switch looks the flight up on the phone
and passes it to the watch, so no hotspot is needed; keep the page open
while it follows. It's [`web/phone/index.html`](web/phone/index.html), online
with the installer (see [the guide for friends](FRIENDS.md)). On an iPhone it
has to be opened in the free **Bluefy** app, because Safari doesn't let web
pages use Bluetooth.

**Without signal:** once the page has been opened with internet, it keeps a
copy of itself on the phone and opens with no signal at all (flight look-ups
and sunrise and sunset still need internet). On Android, Chrome's menu then
**Add to Home screen** makes it an app icon. This works in Chrome and Edge;
whether Bluefy on an iPhone keeps the copy has not been tried, so open the
page once in Bluefy before you lose signal and check it opens in flight mode.

### Try Party Puck on a Windows PC

The same steps as for the visualizers, with
[Stopwatch-Simulator-Windows.zip](https://github.com/jwinco/Noodling/releases/latest/download/Stopwatch-Simulator-Windows.zip)
and its **Stopwatch Simulator** folder. The arrow keys are the two buttons
(Right is B, Left is A), held or pressed as in [How to use it](#how-to-use-it),
and a click is a tap. In the simulator a pretend crew (Molly and Justin) is
always near. Press both arrow keys together for two seconds for the help
button.

## TAP

The full build for another group of friends (update 45, all TAP since
update 48). TAP stands for Team Ass Pop. It's everything in the B14 friend
build except the parts that are ours: no Boise group (Boise Arrivals, Gate
B14), no Rampage route app (Boise's bar crawl), no Dragon Piggy group
(Celeste), and no B14 Easter eggs (the 14:14 clock sign says TAP, "pop
o'clock"). Its numbers hold similar shows instead, as Molly's do in the
friends' builds.

- **Seasonal** (update 49) is TAP's holiday group, in place of Holiday,
  Santa Rampage and Naughty Lights. Since update 52 it holds the apps
  (North Pole, Mistletoe, Naughty-o-meter, Naughty Dares, Lump of Coal),
  and Holly, Candle, Ornament, Fireplace, the Nutcracker Badge, Snowman Globe and the fourteen
  Christmas light shows are in Light Shows, **Seasonal Lights**. The cues
  are "Seasonal cues" in Settings, Crew, and Spell it out spells TAP, POP and
  CHEERS instead of B14, RAMPAGE and BOISE.
- **Its own guide**: [TAP-Guide.pdf](https://github.com/jwinco/Noodling/releases/latest/download/TAP-Guide.pdf), made from the
  friends' guide by `guide-source/tap-guide.js` with TAP's pictures
  (`guide-source/img/tap/`, `guide-source/phone-tap/`), without Boise,
  B14, Rampage or Celeste. Each update's copy is on its release.

- **Startup**: a champagne bottle trembles, its cork pops ("POP!"), foam
  sprays out and bubbles rise, over a big gold **TAP**
  ([previews/tap/welcome.gif](previews/tap/welcome.gif)).
- The home menu is called **TAP** ([previews/tap/home-menu.gif](previews/tap/home-menu.gif)), About
  says "TAP, on Justin's Stopwatch", the watch calls itself a "watch" (not a
  Puck) on screen and in phone alerts, and on Bluetooth it shows up as
  **TAP** and the wearer's name.
- Its crew code starts as **TAP**, so TAP watches are a crew of their own.
- Its installer page, `/tap/` on the friends' website (`web/tap/`), has a
  champagne logo, TAP throughout, only the TAP install button (the
  visualizers build is Boise-branded), and when it was built. It links the
  phone remote as `phone/?tap`, which shows "TAP remote" without the Boise
  flight card, with the North Pole card in TAP's words, and links the TAP
  guide.

Anything just for TAP goes behind `TOTEM_TAP`. Build it with `pio run -e
stopwatch-tap` (simulator: `sim-tap`).

Every installer page (B14, TAP, Molly's) and the phone remote links its
latest guide (TAP's links the TAP guide), and each installer shows
when its firmware was built, the update number and the last few updates;
the website's build writes those into `web/build-info.json` as it publishes.

## Molly's edition

The Party Puck began as a Christmas present for Molly. Since update 44 she
has an edition of her own: everything in the full build, plus

- **For Molly**, first in her menu: the shows below. Nobody else's watch
  has them; at those numbers the others' builds hold a similar show, so
  following her watch on the crew radio still works.
- **Colours** (Settings): Teal to start, Moonlight, Rose, Lavender, Sea
  Glass or Gold, for the titles, menu highlights and the clock's sweep.
- **Background** (Settings): living art behind the clock and menus, calm
  and dimmed: Moon to start, Teal Slate, Orchid Petal or Rose Petal, or the
  plain colours everyone has.
- **Her clock** shows tonight's moon and its name under the date.
- **Her own Meditate** (app 38, Wellness; update 51): 1 to 60 minutes over
  her Background painting, which glows softly once a second; a ring of the
  time left; a gentle prompt every 45 seconds; tap to pause, hold 2 seconds
  to finish early; a singing bowl at the start and end (Settings, Sound and beat,
  Meditation bell; hear it in [previews/sounds/meditate/](previews/sounds/meditate/));
  and her streak (days in a row), best run and minutes in all, saved.
  [Preview](previews/for-molly/38-molly-meditate.gif). Calm on purpose: no
  beat, no microphone.
- "Molly's Puck" on the home menu, "Molly's edition" on the welcome.

| | |
|---|---|
| Watch | `pio run -e stopwatch-molly` |
| Simulator | `pio run -e sim-molly -t exec` |
| Install | `/molly/` on the friends' website (`web/molly/`) |
| Windows | [Molly-Puck-Simulator-Windows.zip](https://github.com/jwinco/Noodling/releases/latest/download/Molly-Puck-Simulator-Windows.zip) |

![Molly's clock](previews/for-molly/44-molly-clock.gif) ![Her colours and backgrounds](previews/for-molly/44-molly-colours-and-backgrounds.gif)

### For Molly (her shows)

Nature, the sacred feminine and energy work. These pulse to the music too,
but more gently, and keep flowing in quiet music.

| # | Pattern | What it does |
|---|---|---|
| 16 | [Rose Bloom](previews/for-molly/16-rose-bloom.gif) | A rosebud unfurls into a full rose, rests, lets its petals drift away, and a new bud in another colour begins. Each beat warms it and opens it a little further. |
| 17 | [Triple Moon](previews/for-molly/17-triple-moon.gif) | The Triple Goddess: waxing, full and waning moons in a starry sky. Ripples of moonlight on the beat; a new tint eases in every 8 beats. |
| 18 | [Kundalini](previews/for-molly/18-kundalini.gif) | The seven chakras up the spine, with the two serpent channels. Energy rises a chakra each beat and bursts from the crown. |
| 19 | [Healing Aura](previews/for-molly/19-healing-aura.gif) | A breathing aura in teal, blue, violet and rose. **Touch it** and the light gathers under your finger. |
| 20 | [Akashic Records](previews/for-molly/20-akashic-records.gif) | Rings of golden runes around a star; on each beat a rune flares and sends its light to the centre. |
| 21 | [Golden Spiral](previews/for-molly/21-golden-spiral.gif) | Seeds in a sunflower's Fibonacci spiral, with a wave of light on each beat. Fades into lavender, wild rose and meadow every 16 beats. |
| 22 | [Orchid](previews/for-molly/22-orchid.gif) | An orchid seen face on, its frilled lip and soft inner folds opening on each beat, with a glowing heart. Fades to a new colour every 16 beats. |
| 23 | [Sacred Yoni](previews/for-molly/23-sacred-yoni.gif) | The vesica piscis: two golden circles, and in their overlap nested folds from deep crimson to glowing pink, resting in a lotus. Each beat sends a wave in through the folds and golden rays out. |
| 24 | [Inner Portal](previews/for-molly/24-inner-portal.gif) | Endless soft folds flowing inward to a glowing centre, drifting between crimson, rose and violet, framed by two rings of lotus petals turning opposite ways, with golden sparkles drifting in. The folds and petals glow brighter and the heart widens on each beat. |
| 25 | [Sri Yantra](previews/for-molly/25-sri-yantra.gif) | The Sri Yantra, the tantric emblem of the Goddess: nine interlocking triangles in a ring of lotus petals. A triangle lights on each beat while the lotus turns slowly. |
| 79 | [Bardo](previews/for-molly/79-bardo.gif) | Inspired by The Bardo card from the Wild Unknown Archetypes deck (an original drawing, not the card's art): a watercolour eye in blue, green and gold round a mirror-black pupil, ringed by turning skulls. Each beat the iris breathes and a light runs round the skulls, lighting their eyes. |
| 80 | [Faultline](previews/for-molly/80-faultline.gif) | Inspired by The Faultline card from the same deck: pale stipple stone split by a branching crack. Each beat pours light down the crack, in rose gold, violet, teal and rose. A new crack each time. |
| 81 | [Living Faultline](previews/for-molly/81-living-faultline.gif) | The same stone with a crack that lives, spreading side cracks right across the stone: it glows all along, grows a step on each beat, swells wider on the beat and narrows between, rests at the edge, then heals back and a new crack begins. |
| 110 | [Moon](previews/for-molly/110-moon.gif) | A full moon turning very slowly, stars twinkling round it, light swelling gently on the beat (update 43, from ChatGPT's artwork). |
| 111 | [Rose Petal](previews/for-molly/111-rose-petal.gif) | A single velvet rose petal floating and swaying, pink sparks drifting (update 43). |
| 112 | [Orchid Petal](previews/for-molly/112-orchid-petal.gif) | A pink orchid petal floating and swaying (update 43). |
| 113 | [Teal Slate](previews/for-molly/113-teal-slate.gif) | Teal slate filling the circle, light rippling across it like water (update 43). |
| 130 | [Radiance](previews/for-molly/130-radiance.gif) | An oval of fine grooves gathering to a glowing centre, like a pressed metal pin. Light flows inward along them on every kick and the centre blooms when it arrives; in quiet music it breathes. Gold, rose and teal, changing every 16 beats (update 54). |

The Rose Bloom preview is 32 seconds long, the time one rose takes, at a lower
frame rate. Healing Aura's touch can't show in a preview.

## For builders

| Folder | What it's for |
|---|---|
| [`firmware/`](firmware) | The code that goes on the watch: Justin's project with everything here added. Builds and flashes as one piece. |
| [`FRIENDS.md`](FRIENDS.md) | **The guide for friends**: getting it on their watch, and how to use it. |
| [`web/`](web) | The friends' website: the one-click installer and the phone remote. |
| [Releases](https://github.com/jwinco/Noodling/releases) | The guides and the three simulators as ready-to-run Windows programs, built by GitHub for every update (update 54; before that they were kept in `guide-history/` and `windows-simulator/`). |
| [`previews/`](previews) | Animations of every pattern and screen. |
| [`guides/`](guides) | **Design guides**: what makes visualizers good to watch, rules for new patterns, and a review of ours. |
| [`research/`](research) | Notes on other people's StopWatch builds, and the script that measured 9,795 MilkDrop presets for the guides. |
| [`tools/`](tools) | `record-gif.sh` records a pattern from the simulator as a GIF; `build-windows-sim.sh` rebuilds both Windows simulators. |

`firmware/` keeps Justin's full commit history. His work ends at commit
"Add two marble maze levels". Everything after that is new here, so his
original code can always be recovered.

### The builds

| | B14 friend build | TAP | Visualizers only | Molly's edition |
|---|---|---|---|---|
| Watch | `pio run -e stopwatch` | `pio run -e stopwatch-tap` | `pio run -e stopwatch-visualizers` | `pio run -e stopwatch-molly` |
| Simulator | `pio run -e sim -t exec` | `pio run -e sim-tap -t exec` | `pio run -e sim-visualizers -t exec` | `pio run -e sim-molly -t exec` |

Molly's edition is the full build with `TOTEM_MOLLY` set (update 44): her
shows, colours and backgrounds; everyone else's builds leave her shows out.
The visualizers build is the same code with `TOTEM_VISUALIZERS_ONLY` set:
the 21 light shows 0 to 15 and 26 to 30 plus Devin's Fun Meter (update 64), no menus, and none of the night-out features. The
menu's groups are in [`registry.cpp`](firmware/src/patterns/registry.cpp);
the menus themselves in [`src/os/`](firmware/src/os) and `App.cpp`.

### Getting it on the watch by hand

Use a USB-C cable that carries data (some only charge).

**On Windows** (not yet tried): install [Visual Studio Code](https://code.visualstudio.com)
and its **PlatformIO IDE** extension. In VS Code, click **File > Open Folder**
and open `m5-stopwatch/firmware` from a copy of this repository (on the
repository's GitHub page, **Code > Download ZIP**, then Extract All). Plug in
the watch, click the PlatformIO ant icon on the left, then under
**stopwatch** (or **stopwatch-visualizers**) click **Upload**. The first
build downloads the watch's tools and takes several minutes.

**On a Mac or Linux**, in a terminal:

```bash
git clone https://github.com/jwinco/Noodling.git
cd Noodling/m5-stopwatch/firmware
./flash.sh
```

That puts Party Puck on. The first run downloads its own tools (about 700 MB),
so it takes a few minutes. If the watch isn't found, press its power button
once. If that doesn't help, hold the power button until the green light
blinks. `firmware/README.md` covers the rest, including the desktop simulator.

Before the first flash, consider backing up the factory firmware. See the
first entry in [research/other-builds.md](research/other-builds.md).

### Making more

Follow the [design guides](guides) and their checklist: they say what to tie
to the beat and what to leave steady, how to use colour on this screen, and
how to keep a pattern interesting for minutes at a time.

Every pattern is a pair of files in
[`firmware/src/patterns/`](firmware/src/patterns), such as
`SacredYoniPattern.h` and `SacredYoniPattern.cpp`, and
[`registry.cpp`](firmware/src/patterns/registry.cpp) in the same folder is
the list of which ones are on the watch, in order, and of the menu's groups
(a new one needs a place in a group too). Patterns are small
programs, not pictures, so a new one has to be built in before it shows up.
To add, change, reorder or remove one, ask Claude, then get the rebuilt
Windows simulator.

With Claude Code, open `firmware/` and use the `/new-pattern` skill with a
description, such as "a pattern that strobes on the beat". Then record it:

```bash
tools/record-gif.sh 16
```

After adding or changing a pattern, rebuild the Windows simulators so the zips
include it (on Linux, with the MinGW-w64 compiler installed):

```bash
tools/build-windows-sim.sh
```


The patterns have only been run in the simulator, not on a watch yet. Things
to check on the real watch: that beats are caught in a loud room, and that
every pattern runs smoothly (Acid Rings does the most work per frame).

## Credits

**Justin Belcher** ([jkbelcher](https://github.com/jkbelcher)) wrote the
firmware this is built on, and the patterns here would not exist without it:

- the app that runs the patterns, the buttons, brightness and name screens
- the desktop simulator, its screenshots and its drum loop
- `flash.sh`, which flashes a watch with nothing installed
- the sound analysis (FFT, auto gain, level meters) that the beat detector
  is built on, and the motion sensor handling
- the physics and game engines, the unit tests and the build checks
- the `/new-pattern` skill and the notes that let Claude write patterns
- the first nine patterns

His code is MIT licensed; [`firmware/LICENSE`](firmware/LICENSE) keeps his
copyright notice, and `firmware/` keeps his commit history.

Added in this fork: Party Puck (the clock, menus, Settings, light and dark themes, in `src/os/` and `App.cpp`), Molly's Breathe and Meditate, the beat detector (`fx::BeatTracker`), patterns 9 to 35,
the crew radio, phone remote, ear guard, dance meter, set times and flight
tracker (`src/app/Party.cpp` and `lib/fx_core/src/fx/crew`, `party`, `command`
and `flight`), the friends' website in `web/` (with its follow-flights relay),
the petal and fold helpers in `shapes.h`, the easing helpers in `easing.h`,
the design guides, the frame-sequence options and the pattern
caption in the simulator, `tools/record-gif.sh`, the previews, and the Windows build of his
simulator (`tools/build-windows-sim.sh`). SDL (libsdl.org, zlib licence)
draws the Windows simulator's window. NimBLE-Arduino (h2zero, Apache 2.0
licence) runs the watch's Bluetooth. ESP Web Tools (Nabu Casa, Apache 2.0)
runs the installer page. Flight positions: adsb.lol (ODbL). The Living Art
paintings and Bardo Reimagined were made by ChatGPT for this project.
**Devin Throngard** ([deeveaux](https://github.com/deeveaux)) wrote Devin's Fun
Meter (update 55): its laugh, beat and dance detectors (`fx/fun_signals`), its
three modes (`fx/fun_meter`), their tests, the dial artwork and the 16 ms
audio blocks (`Pattern::audioBlock`), from his PartyPack branch of Justin's
Stopwatch. His originals and notes are in
[art/originals/devin-fun-meter/](art/originals/devin-fun-meter/).

