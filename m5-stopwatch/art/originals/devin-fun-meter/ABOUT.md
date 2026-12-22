# Devin's Fun Meter, as received

Devin Throngard's Fun Meter from his PartyPack branch of Justin Belcher's
Stopwatch (github.com/deeveaux/Stopwatch, branch PartyPack, commit 2663414,
17 December 2026). Brought into the Party Puck in update 55 at the owner's
request. These files are kept unchanged:

- `README.md`: Devin's notes (modes, lamps, room test, how to add a mode).
- `console.png`: the dial artwork; `bake.mm` and `bake.sh` turn it into
  `FunMeter.rgb565` and `FunMeterArt.h` (macOS only).
- `FunMeterPattern.cpp` / `.h`: his pattern as he wrote it.
- `check.cpp` / `check.sh`: his rendering check.

In the firmware: `firmware/src/patterns/partypack/DevinFunMeterPattern.*`
(his pattern, class renamed, since ours already has a Fun Meter), the logic
in `firmware/lib/fx_core/src/fx/fun_signals.*` and `fun_meter.*` and his
tests in `firmware/test/test_fun_signals/` and `test_fun_meter/`
(unchanged), and `DevinFunMeterArt.cpp`, the artwork as a plain array made
by `tools/rgb565_to_cpp.py` (his build linked the .rgb565 file with an
assembler `.incbin`, which our Windows simulator build can't follow). After
re-baking the art, run that script again.

## Update 63: the straightened bezel

Devin's newest artwork (commit b6e49df, 18 December 2026, "Straighten Fun
Meter bezel"): `console.png`, `FunMeter.rgb565` and `FunMeterArt.h` are now
that version, as received. The update 55 artwork is kept unchanged in
`update-55/`. His pattern, logic, notes and tools did not change in that
commit.
