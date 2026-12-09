# 6. Review of our patterns

Patterns 9 to 25 checked against guides 2 to 5 in December 2026. Justin's
patterns 0 to 8 aren't beat patterns and aren't reviewed here.

**Status: every fix below was applied in December 2026.** The tables record
what was found and what was done, as a worked example of the guides.

Numbers come from the code: a "surge" of 5 times means that, with music at
an average level, the speed on a beat reached about 5 times the speed
between beats.

## Fix first: speed surges (the same jolt as the old spin)

| # | Pattern | Found | Done |
|---|---|---|---|
| 11 | Acid Rings | Ripples rush outward at about 7 times their speed between beats. Light and dark swap on **every** beat across the whole screen. | Surge capped at 1.5 times; the beat brightens the rings instead. Light and dark swap every 4 beats (at 180 BPM every beat would be 3 full-screen flashes a second, the photosensitivity limit). |
| 24 | Inner Portal | The inward flow surges to about 5 times its speed between beats. | Capped at 1.5 times; the beat brightens the folds and widens the heart. |
| 9 | Warp Tunnel | The forward rush surges to about 4 times its speed between beats. | Capped at about 2 times (a tunnel can take a bit more); the flash and the core glow show the beat. |
| 19 | Healing Aura | The floating motes speed up about 3 times on a beat. | Steady motes that brighten on the beat. |

## Next: colour churn

Big colour jumps on every beat spin through the rainbow every few seconds.
Guide 2, rule 7: drift slowly, nudge about 0.01 per beat, step on phrases.
Healing Aura and Inner Portal also went from 0.03 and 0.04 to 0.01.

| # | Pattern | Found | Done |
|---|---|---|---|
| 14 | Laser Fan | Hue jumps 0.21 per beat (the whole rainbow every 5 beats). The rig changes every 4 beats. | 0.01 per beat, a palette that eases in every 16, a new rig every 8. |
| 15 | Sacred Geometry | All colours flip to their opposite on every beat. | Only the star flips each beat; the whole flower washes to its opposite colours every 8 beats. |
| 11 | Acid Rings | 0.17 per beat. | 0.01 per beat, a palette that eases in every 16. |
| 9 | Warp Tunnel | 0.13 per beat. | 0.01 per beat. |
| 10 | Mandala | 0.09 per beat. | 0.01 per beat. |
| 13 | Spiral Vortex | 0.07 per beat. | 0.01 per beat. |

## Polish: blend the phrase changes

These changed on a good schedule (every 8 or 16 beats) but cut instantly.
All now ease over about a second (`src/patterns/easing.h`).

| # | Pattern | What cuts |
|---|---|---|
| 22 | Orchid | Bloom colours every 16 beats |
| 21 | Golden Spiral | Flower palette every 16 beats |
| 17 | Triple Moon | Tint every 8 beats |
| 10 | Mandala | Petal count every 8 beats: the old petals now thin away as the new ones fill out |
| 9 | Warp Tunnel | Ring shape every 8 beats: the new shape now sweeps out from the far end |

Also: Kundalini's flow ran up to 3 times faster in loud parts; now at most
30% faster (guide 2).

## Already good

| # | Pattern | Why it works |
|---|---|---|
| 12 | Beat Fireworks | A burst per beat, an extra ring every 4th, sparkle on the hi-hats, and its own bursts in quiet parts. |
| 16 | Rose Bloom | A life cycle on the slow clock, the beat nudging it open, steady turn. |
| 17 | Triple Moon | Calm base, ripples on the beat, glow layers. |
| 18 | Kundalini | One clear beat action (energy climbs a chakra), keeps rising in quiet. |
| 20 | Akashic Records | Steady rings, one rune flares per beat with a beam to the centre. |
| 21 | Golden Spiral | A wave of light per beat across a steady spiral. |
| 23 | Sacred Yoni | A wave in, rays out, steady lotus. |
| 25 | Sri Yantra | One triangle lights per beat; layers turning opposite ways. |
| 79 | Bardo | Steady skull ring and slow turn; the beat breathes the iris and sends a light round the skulls, which drifts on its own in quiet; hue eased every 16 beats. |
| 80 | Faultline | Steady stone; each beat a wave of light runs down the crack (one every 3.5 s in quiet); hue eased every 8 beats. |
| 82 | Bardo Reimagined | ChatGPT's code. Steady orbit; the beat brightens fibres, widens the iris and lights a wave of skull eyes; hue eased every 16 beats. |
| 92 | Dusty (pet) | An app, not a show, but still beat-reactive: fur tips, antennae and pupils flare and the body squashes on the beat; the sway and wing flutter run at a steady rate while music plays. Pure black background; painted per pixel with local glow only (update 28). |
| 83 to 91 | Living Art | Painted base; the beat lifts the bright parts most (dark parts barely change), waves of light run through in one direction per painting, a slow wave in quiet; tints eased every 16 beats; steady turn or bob; size only swells. Update 26: the painting itself is warped each frame so shapes move (ring rocks, tentacles sway, serpents slither, flames waver, ball swings, ripples after the beat); warp speed is steady, the beat only sets how far. |
| 81 | Living Faultline | Wide laterals fill the disc. A slow story clock: the crack grows a step per beat (creeps in quiet), rests 16 beats, heals, renews. Width swells on the beat; steady glow with bright tips; hue eased every 8 beats. |
| 26 | The Burn | Built to the guides: a slow story clock (the fire grows over 48 beats), one beat action (flames lift), steady embers in quiet. |
| 27 | Banana | Steady sunburst; each beat squashes the banana and peels it further. |
| 28 | Hot Dog | Steady ring and orbit; a hop, steam puff and more topping per beat; topping changes every 16. |
| 29 | Gate B14 | A one-off intro, then bulbs chasing at a steady pace that all flash on the beat; colours eased every 16 beats. |
| 30 | Eye | Steady turn; the spectrum drives fibre length, the beat the pupil and the ring round it; iris colour eased every 16 beats. |
| 31 | Crew | Steady sweep; rings, dots and the sync button pulse on the beat. A tool more than a show, so the beat is the accent, not the point. |
| 32 | Ear Guard | The lit gauge flashes on the beat; the number hops slightly. |
| 33 | Dance Score | Steady colour turn; the score hops and sparks fly on the beat, more the harder you dance. |
| 34 | Set Times | Steady chase round the ring; lit ticks and the clock glow on the beat. |
| 35 | Boise Arrivals | Header and board lights pulse on the beat; hands over to Gate B14 on landing. |
| 40 | Find | The hot/cold arc and SHOUT pill pulse on the beat; colour follows closeness, not the music. |
| 41 | Messages | The SEND pill and the recipient pill glow on the beat. A tool: the beat is a small accent. |
| 42 | Timers | Each timer's bar and the + button brighten on the beat; the dial's lit arc pulses while setting. |
| 43 | Fun Meter | The background throbs and the lit segments swell on the beat; the needle eases. At 11 the colours cycle steadily and sparks burst from the 11 on each beat. |
| 44 | Bounce Sesh | The screen and ring pulse on the beat; the ring also flashes with each counted bounce. |
| 45 | Stopwatch | The ring thickens and brightens on the beat; the sweep is steady (one turn a minute). |
| 46 | Tally | The tiles swell slightly on the beat and bump when tapped. |
| 47 | Mega Banana | Banana's show (peels on the beat) with bananas raining faster on each kick and the title growing on the beat. |
| 48 | Swarm | The cue buttons glow on the beat. The cues themselves keep their own timing (so every watch flashes together), not the beat. |
| 49 | Lighter | The flame grows and brightens and throws sparks on each beat; the sway follows the watch's motion, never the music. |
| 50 | Bees | The swarm bursts outward and the comb glows from the middle on each beat; their circling speed stays steady. |
| 51 | Flashlight | Not beat-reactive, at the owner's request: a steady white or red light to see by. |
| 52 | Follow the Leader | Rings swell and names bob on each beat; the LEAD button glows with it. A tool, so the beat is an accent. |
| 53 | Fireflies | The fireflies keep their own slow clock (that is the point: they sync to each other, not the music); the grass sways and little sparks flash on each beat. |
| 54 | Heartbeat | The big heart beats at the crew's average tempo and jumps on every kick heard; friends' small hearts beat at theirs. |
| 55 | Mood Ring | The wheel's dots, friends' dots and the blended middle swell on each beat; the colours change only when someone picks a mood. |
| 56 | Constellation | Stars swell and the dust twinkles on each beat; the sky turns slowly and steadily. |
| 57 | Hot Potato | The potato and the START button throb on each beat; its jitter and smoke follow how long it has been held, not the music. |

Not beat-reactive, on purpose (the owner's exception, December 2026): the
Party Puck **Clock** (36), and Molly's **Breathe** (37) and **Meditate** (38).
They are a watch face and calm tools, so they ignore the music and keep the
microphone off. They follow the guides otherwise: slow, eased motion, soft
glowing colour, no sudden changes. Breathe's lotus opens and closes with a
smoothstep; Meditate's ring empties steadily and its glow breathes about six
times a minute.

Also not beat-reactive: **If Lost** (39), so the return details stay still
and easy to read for whoever finds the watch. The Clock's Easter eggs
(14:14, 11:11, G'day mate, fortunes, birthdays, burn night) follow the
Clock: calm, no music.

## Still to check on the real watch

- Frame rate of the heavy fills: Acid Rings, Healing Aura, Inner Portal,
  and Banana (drawn a row at a time).
- Whether beats are caught in a loud club (the detector was tuned on the
  simulator's drum loop).
- How everything looks at the lowest brightness setting.
- Whether the fall alert goes off from dancing, and whether Bounce Sesh
  counts right when worn (both were only tried with simulated motion).
- The light theme of the clock and menus outdoors, and whether the menus'
  small detail text is readable on the watch.

## Santa Rampage shows (58 to 69, update 19)

Built to the same rules: steady spins (the ornament, the strands, the candy
cane and the sweater scroll never speed up with the music), the kick drives
size, brightness and flashes, and phrase changes come every 4, 8 or 16 beats
(the box pops every 8, the ornament changes colour every 16, the sweater
swaps red and green every 4). They share `RampageShow`, which ticks softly
every 0.6 s when there is no beat, so they stay alive in a quiet room.
Still to check on the real watch: Ugly Sweater draws about 700 rounded
squares a frame and Disco Ornament about 200 facets, the heaviest of the
twelve; the Snow Globe's snow on a real shake.

## Ho Ho Ho's (76, update 20)

Two cards that trade every four beats, which is the phrase clock: the words
(each HO jumps on its own beat, all three on the fourth) and Santa dancing
(arms swap on alternate beats, a knee on each beat, the hips sway with the
beat's phase). A gold burst covers the flip. Pure black behind both.

## Floating on black (update 20)

After Justin's first rave test, every pattern was checked for whether its
background lights the round edge. Measured in the simulator: the share of
the outer ring that is lit, and the share of the screen in a dark tint.

- Moved to pure black, so they float: Triple Moon, Akashic Records, Sacred
  Yoni, Sri Yantra, The Burn, Laser Fan (shorter flash), and Rampage shows
  58 to 62, 64, 65, 68 and 69; every app that had a tinted background (a
  beat glow is kept where it throbbed before).
- Kept filling the circle, because the circle is the picture: Plasma,
  Analog VU, Marble Maze, Acid Rings, Healing Aura, Inner Portal, Banana,
  Hot Dog, Gate B14, Eye, Mega Banana, Flashlight, Candy Cane Hypno, Ugly
  Sweater, Santa's Belly; and the crew cues, which are flashes.
- Justin's Orbits, Plasma, Disco Ball, Name Plinko and Tumble now react to
  the beat (size, brightness, flares; never speed), so every light show
  does. The deliberate exceptions stay: Clock, Breathe, Meditate,
  Flashlight, If Lost.

## Leg Lamp (77) and New Year (78), update 21

Leg Lamp: one idea at a time, on black. The solo lamp sways with the beat's
phase and its glow throbs on the kick; the phrase clock is 8 beats (solo,
then the kickline) and 16 (the award). The fishnet is two families of
diagonal threads clipped to the leg's outline, about 500 short lines a leg:
the kickline draws five netted legs, so check it for stutter on the watch.

New Year: the countdown's ring of sixty lights is the second hand, the
digits pulse a little on the beat, and the last ten seconds and midnight
are drawn by `NewYearDraw` so the app and the all-Puck pop-up look the
same. The pop-up has no beat tracker of its own (the pattern under it may
not listen), so it throbs at a steady 124 a minute.

