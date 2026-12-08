# The Party Puck: the watch and its magnet base

The Boise B14 Party Puck is an **M5Stack StopWatch** sitting in a
**3D-printed base with neodymium magnets** glued into it. A second printed
disc with its own magnets goes inside your shirt or jacket, and the two pull
together through the cloth. No pin holes, and it comes off in a second.

![The Party Puck](renders/party-puck-hero.png)

![Turning round](renders/party-puck-spin.gif)

These pictures are renderings (made on a computer, December 2026), not
photos: nobody has the watch in hand yet. The watch is drawn to M5Stack's
own measurements, and the base and backer are the real print files in this
folder.

## The watch

**M5Stack StopWatch, SKU C152**, about US$45 (December 2026).

- Buy it: [shop.m5stack.com: M5Stack Stopwatch Dev Kit (ESP32-S3)](https://shop.m5stack.com/products/m5stack-stopwatch-dev-kit-esp32-s3)
- M5Stack's page for it (specs, photos, pin-out): [docs.m5stack.com/en/core/StopWatch](https://docs.m5stack.com/en/core/StopWatch)
- M5Stack's size drawing (PDF): [C152-StopWatch-model-size.pdf](https://m5stack-doc.oss-cn-shenzhen.aliyuncs.com/1242/C152-StopWatch-model-size.pdf)
- Also sold by Mouser: [M5Stack C152 Stopwatch Dev Kit](https://www.mouser.com/new/m5stack/m5stack-c152-stopwatch-dev-kit/)

**Size:** 52.0 mm across (51.95 on the drawing) and 15.5 mm thick, about
the size of a big poker chip, 39 g (49.5 g in its box, which is 70 x 70 x
23.6 mm).

**What's on it:** a 1.75 inch round AMOLED touch screen (466 x 466), two
buttons on the top edge (**A**, yellow, top left; **B**, blue, top right),
the power button (red, lower left: press to turn on, press twice to turn
off), USB-C at the bottom with a small Grove (HY2.0) socket beside it, a
1 W speaker and a microphone, a motion sensor, a clock chip, Wi-Fi and
Bluetooth, and a 450 mAh battery. The case is black. On the back: the
speaker grille (a raised triangle near the top), two screws, two rows of
pin sockets and a printed pin-out sticker. There is a lanyard hole.

### M5Stack's own photos

These belong to M5Stack, so they are linked here rather than copied:

| | |
|---|---|
| [Front, with the button and port labels](https://m5stack-doc.oss-cn-shenzhen.aliyuncs.com/1242/C152_stopwatch_mainpictures_01.webp) | [Front, at an angle](https://m5stack-doc.oss-cn-shenzhen.aliyuncs.com/1242/C152_stopwatch_mainpictures_02.webp) |
| [The box](https://m5stack-doc.oss-cn-shenzhen.aliyuncs.com/1242/C152_stopwatch_mainpictures_03.webp) | [The back, at an angle](https://m5stack-doc.oss-cn-shenzhen.aliyuncs.com/1242/C152_stopwatch_mainpictures_04.webp) |
| [USB-C side](https://m5stack-doc.oss-cn-shenzhen.aliyuncs.com/1242/C152_stopwatch_mainpictures_05.webp) | [Straight on](https://m5stack-doc.oss-cn-shenzhen.aliyuncs.com/1242/C152_stopwatch_mainpictures_06.webp) |
| [The back, straight on](https://m5stack-doc.oss-cn-shenzhen.aliyuncs.com/1242/C152_stopwatch_mainpictures_07.webp) | [Top edge (A and B)](https://m5stack-doc.oss-cn-shenzhen.aliyuncs.com/1242/C152_stopwatch_mainpictures_10.webp) |
| [Bottom edge (power, USB-C, Grove)](https://m5stack-doc.oss-cn-shenzhen.aliyuncs.com/1242/C152_stopwatch_mainpictures_09.webp) | [Side](https://m5stack-doc.oss-cn-shenzhen.aliyuncs.com/1242/C152_stopwatch_mainpictures_11.webp) |
| [Front, another angle](https://m5stack-doc.oss-cn-shenzhen.aliyuncs.com/1242/C152_stopwatch_mainpictures_12.webp) | [The back, another angle](https://m5stack-doc.oss-cn-shenzhen.aliyuncs.com/1242/C152_stopwatch_mainpictures_13.webp) |
| [The size drawing as a picture](https://m5stack-doc.oss-cn-shenzhen.aliyuncs.com/1242/C152-StopWatch-model-size_page_01.png) | [On the scales](https://m5stack-doc.oss-cn-shenzhen.aliyuncs.com/1242/C152-weight.jpg) |

## How it goes together

![Exploded view](renders/party-puck-exploded.png)

From the top: the watch; the printed base it sits in; four magnets glued
into the base's underside; your shirt or jacket; and the backer, a printed
disc with four more magnets, inside the clothing.

| | |
|---|---|
| ![From behind](renders/party-puck-back.png) | ![The two printed parts](renders/party-puck-parts.png) |
| From behind: the four magnets, the two screws and the slots that let the speaker out. | The base (left, upside down) and the backer, magnets in. |
| ![Worn](renders/party-puck-worn.jpg) | ![Side on](renders/party-puck-side.png) |
| On a denim jacket. | Side on: the base's lip stays below the buttons and USB-C. |

![A crew](renders/party-puck-crew.png)

*A crew of five, each base printed in a different colour.*

## Making the base

### What to get

- The two print files in this folder:
  [party-puck-base.stl](party-puck-base.stl) and
  [party-puck-backer.stl](party-puck-backer.stl). Any 3D printing shop or
  a friend's printer can do them; they are small (about 9 and 6 cm3).
- **8 neodymium disc magnets, 10 mm across and 3 mm thick** (N52 is the
  strongest; N42 is fine for a light shirt).
- Glue for the magnets: two-part epoxy, or superglue (CA) gel.
- To screw the watch in (optional, see step 4): two **M2** screws, 2 mm
  longer than the ones in the back of the watch.

### Printing

PETG or PLA, 0.2 mm layers, 3 walls, 30% infill. Print both parts flat side
down, as the files are laid out: no supports needed. Pick a bright colour:
it shows round the edge of the watch.

### Putting it together

1. **Try the fit first.** Press the watch into the base. It should go in
   firmly and not fall out when you turn it over. Too tight or too loose?
   Change `FIT_CLEARANCE` in `make_base.py` (0.35 mm now; smaller is
   tighter) and print another.
2. **Mark the magnets' sides.** Stack all 8 magnets in one column, then draw
   a line with a marker down one side of the stack, so you know which way
   each one faces.
3. **Glue the magnets in.** Put the base's four in with the marked side
   down (towards the cloth) and the backer's four with the marked side up
   (towards the cloth), so they pull together. Check by holding the backer
   under the base before the glue sets: they should snap together, not push
   apart. Let the glue set fully (epoxy: overnight).
4. **Hold the watch in.** Either
   - screws: take out the two screws on the back of the watch, put the watch
     in the base and screw it in from underneath with the longer M2
     screws; or
   - tape: a disc of strong double-sided tape (3M VHB) between the watch
     and the base, if you'd rather not touch the screws.
5. **Wear it.** Base on the outside, backer on the inside of the cloth. The
   USB-C stays free, so it charges without coming out of the base.

The slot at the top right of the base's lip is for a thin safety cord, in
case it gets knocked off in a crowd.

### Good to know

- **Not tried yet:** the base is drawn from M5Stack's measurements but
  hasn't been printed or fitted. Expect to adjust the fit once.
- Strong magnets: keep them away from pacemakers, bank cards and small
  children (swallowed magnets are dangerous). They pinch: slide them apart
  rather than pulling.
- A thick jacket weakens the pull. Four 10 x 3 mm N52 magnets hold the
  39 g watch through a shirt or denim with plenty to spare; for a thick
  coat, try 12 x 3 mm magnets (change `MAGNET_D` and print again).

## Changing the design

`make_base.py` writes both files. Everything you might want to change is
near the top: the fit, the lip height, the floor, magnet size and places,
the screw holes. To run it: `pip install manifold3d trimesh`, then
`python3 make_base.py`.

The renderings come from `render/` (three.js in a browser): `npm install`
there, then `node render.js`, then `python3 make_gif.py` for the spinning
GIF. They use the real STL files and the watch's screens from the guide's
pictures.
