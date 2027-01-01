# Archived light shows (update 71, 31 December 2026)

The owner went through every light show in
`Party-Puck-Light-Shows-update-70.pdf` (this folder: all 98, numbered, with a
picture of each, as they were in update 70) and picked these 25 to set aside. In update 73 they set aside three of
Celeste's too (Dragon Piggy, Team Celeste, Piggy Badge).
They are **off the menus, not deleted**: their code, paintings and previews
are all still in the project, and every Puck still knows their numbers, so a
crew friend on an older update showing one is still copied with it.

`pictures/` has a still of each, named by its PDF number and code number.

To bring one back, put its code number back in its group's list in
`allCategories()` in `firmware/src/patterns/registry.cpp` (the lists say
which numbers came out in update 71). The four that were in the
visualizers-only build (Orbits, Star Field, Acid Rings, The Burn) also go
back in that build's `shows` list in `allPatterns()`, with
`kVisualizerShows` in `registry.h` raised to match.

| PDF number | Code number | Show | Was in | Builds | Code |
|---|---|---|---|---|---|
| 3 | 16 | Rose Bloom | For Molly | Molly | `RoseBloomPattern.h` |
| 21 | 11 | Acid Rings | Beat Shows | B14, Molly, TAP, Visualizers | `AcidRingsPattern.h` |
| 30 | 0 | Orbits | Beat Shows | B14, Molly, TAP, Visualizers | `OrbitsPattern.h` |
| 35 | 5 | Star Field | Beat Shows | B14, Molly, TAP, Visualizers | `StarFieldPattern.h` |
| 44 | 88 | Painted Kundalini | Living Art | B14, Molly, TAP | `art/ArtShows.cpp` |
| 46 | 90 | Painted Disco Ball | Living Art | B14, Molly, TAP | `art/ArtShows.cpp` |
| 52 | 100 | Alien Glow | Living Art | B14, Molly, TAP | `art/ArtShows.cpp` |
| 54 | 102 | Serpent | Living Art | B14, Molly, TAP | `art/ArtShows.cpp` |
| 55 | 103 | The Man | Living Art | B14, Molly, TAP | `art/ArtShows.cpp` |
| 56 | 104 | Flip Lighter | Living Art | B14, Molly, TAP | `art/ArtShows.cpp` |
| 57 | 105 | Honeybee | Living Art | B14, Molly, TAP | `art/ArtShows.cpp` |
| 58 | 106 | Mirror Ball | Living Art | B14, Molly, TAP | `art/ArtShows.cpp` |
| 60 | 26 | The Burn | Just for Fun | B14, Molly, TAP, Visualizers | `TheBurnPattern.h` |
| 77 | 94 | Holly | Holiday Lights | B14, Molly, TAP | `holiday/HolidayShows.h` |
| 78 | 95 | Candle | Holiday Lights | B14, Molly, TAP | `holiday/HolidayShows.h` |
| 79 | 108 | Ornament | Holiday Lights | B14, Molly, TAP | `art/ArtShows.cpp` |
| 80 | 109 | Fireplace | Holiday Lights | B14, Molly, TAP | `art/ArtShows.cpp` |
| 81 | 135 | Nutcracker Badge | Holiday Lights | B14, Molly, TAP | `holiday/NutcrackerPattern.h` |
| 87 | 60 | Yule Log Inferno | Holiday Lights | B14, Molly, TAP | `rampage/RampageShows.h` |
| 90 | 63 | Candy Cane Hypno | Holiday Lights | B14, Molly, TAP | `rampage/RampageShows.h` |
| 92 | 65 | Grinch Heart | Holiday Lights | B14, Molly, TAP | `rampage/RampageShows.h` |
| 93 | 66 | Ugly Sweater | Holiday Lights | B14, Molly, TAP | `rampage/RampageShows.h` |
| 94 | 67 | Santa's Belly | Holiday Lights | B14, Molly, TAP | `rampage/RampageShows.h` |
| 96 | 69 | Unwrap Me | Holiday Lights | B14, Molly, TAP | `rampage/RampageShows.h` |
| 66 | 115 | Dragon Piggy (update 73) | Dragon Piggy | B14, Molly | `celeste/CelesteShows.h` |
| 67 | 114 | Team Celeste (update 73) | Dragon Piggy | B14, Molly | `art/ArtShows.cpp` |
| 68 | 116 | Piggy Badge (update 73) | Dragon Piggy | B14, Molly | `art/ArtShows.cpp` |
| 97 | 127 | Rampage DJ | Holiday Lights | B14, Molly | `dj/DjShows.h` |

## Moved, not archived

The owner: "38, 37, 36, 28, 26, 27 are all interactive games of sorts and
can stay but out of the visualizers and into games". They left Beat Shows
for a new **Games** group on the home menu (and the visualizers-only build,
which has no games):

| PDF number | Code number | Show |
|---|---|---|
| 26 | 123 | Liquid Light (tilt) |
| 27 | 124 | Firefly Jar (shake) |
| 28 | 125 | Koi Pond (touch) |
| 36 | 6 | Name Plinko |
| 37 | 7 | Tumble (shake) |
| 38 | 8 | Marble Maze (tilt) |
