# Saved for later

Ideas from the owner, December 2026, not started yet.

## Smoother and faster (24 December 2026, not built yet)
From the list the owner was given after update 66. Done since: the Speed
check (update 67) and the Kids Puck's watchdog check (nothing needed).
Measure with the Speed check on a real Puck before building these:
- Draw the next frame while the screen is still being sent (a second
  canvas and a DMA push in `platform::present`).
- Redraw only what changed, for calm screens; the Nutcracker first (C-051).
  Needs a way to know when alerts or the DJ overlay drew over the last
  frame.
- A lower frame rate for calm screens (the Clock, Holiday, Breathe) to
  save battery.
- The bigger program area from the Kids Puck's update 30: needs the
  owner's OK, as it erases every Puck's settings once and changes the
  live installer.
- A slimmer page 2 in the guide (a short list per update).
- More 3D-rendered pictures, made the Nutcracker's way.
- "Gizmoth needs you" pop-up (with a switch).
- A party night switch (one tap for the night's settings).

## Contacts and favourites
- Today the crew is whoever is in radio range with the same crew code;
  nothing is saved. Find and Messages only list who is near right now.
- Idea: a saved contact list on the watch (from the phone page), with
  favourites listed first in Find and Messages, and shown greyed out when
  out of range.

## Lost mode lock
Built in update 15 (December 2026): the lost lock with an unlock code of A
and B presses, Unlock on the phone page, and party mode auto-lock. Still
open: a PIN for the phone link, so only the owner's phone can unlock (see
below).

## Private crews and Bluetooth
- Today the crew radio (ESP-NOW, not Bluetooth) joins anyone with the same
  crew code (B14 by default) and is not encrypted. The phone page connects
  over Bluetooth with no PIN.
- Idea: pairing a crew by invitation (watches touched together or a code
  shown on one and typed on the other), with an encrypted crew key, so
  crews are findable by members but not open to anyone.
- Idea: on the phone page, list watches nearby and add or remove crew
  connections.
- Idea: let the owner set the watch's Bluetooth name (today it is "Totem"
  plus the name typed on the watch), and maybe a Bluetooth PIN for the
  phone link.

## More swarm ideas (December 2026)
All built: Swarm cues (pulse, wave, countdown, lighters up, bees, colour),
the Lighter, the Bees, Follow the Leader, Fireflies, Heartbeat, Mood Ring,
Constellation and Hot Potato (apps 48 to 57, in the Swarm group).
Still open, smaller follow-ons:
- **Follow the leader, brightness and colour too:** today followers copy
  the leader's pattern only.
- **Hot potato on the drop:** go off when the beat tracker hears a drop,
  rather than after a hidden time.
- **Fireflies on any pattern:** blink the whole screen's edge in step with
  the crew's fireflies whatever pattern is showing.

## Santa Rampage, still to build (December 2026)

Built in update 19: the route, North Pole cues, Mistletoe, Naughty-o-meter,
Naughty Dares, Lump of Coal and twelve light shows. Not yet:

- **Pick Your Character**: Santa, Mrs Claus, Elf, Abominable Snowman,
  Reindeer, Krampus, Gingerbread, Grinch. Your Puck takes its colours and
  icon, and friends' radar shows your character (needs a crew message field).
- **Holiday magnet bases**: candy-cane stripes, an ornament cap with a loop,
  a little Santa hat or antlers that clip on top.
- **December mode**: snow falling on the clock all month and a countdown to
  the Rampage under the date.
- **Present Swap**: tap two Pucks together to trade a costume sticker;
  collect one of each.
- **Elf on the Shelf**: one Puck is secretly the elf; everyone hunts it with
  hot and cold.
- **Rave schedule** pushed from the organisers' phone to every Puck.
