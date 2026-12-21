#!/usr/bin/env bash
# Takes every watch picture in the guide (img/*.png) from the simulator.
# Build it first: (cd ../firmware && pio run -e sim). Then node phone.js for
# the phone pictures, and topdf.js for the PDF (see README.md).
set -euo pipefail
cd "$(dirname "$0")"
T="1797093000 -420"   # 9:30 am, 15 December 2026, in Boise
age() { echo "parent 1 dusty age $1;parent 1 dusty fill"; }
python3 shoot.py img/clock.png 3 PATTERN=36 PHONE="time $T" BATTERY=80 &
python3 shoot.py img/home.png 2.5 SCREEN=home PHONE="time $T" &
python3 shoot.py img/egg.png 2 PATTERN=92 &
python3 shoot.py img/baby.png 3 PATTERN=92 PHONE="$(age 0.5)" &
wait
python3 shoot.py img/bottle.png 3.3 PATTERN=92 PHONE="parent 1 dusty age 0.5" PRESS="2:T101/329" &
python3 shoot.py img/moth.png 3 PATTERN=92 PHONE="$(age 4)" &
python3 shoot.py img/food.png 3.1 PATTERN=92 PHONE="parent 1 dusty age 4" PRESS="2:T101/329" &
python3 shoot.py img/sleep.png 6 PATTERN=92 PHONE="parent 1 dusty age 4" PRESS="2:T365/329" &
wait
stars="1:T373/105,4:T373/105,7:T373/105,10:T373/105,13:T373/105,16:T373/105,19:T373/105,22:T373/105"
play="1:T283/388,4:T283/388,13:T283/388,15:T283/388,31:T283/388,33:T283/388"
python3 shoot.py img/rainbow.png 23.4 PATTERN=92 PHONE="$(age 15)" PRESS="$stars" &
python3 shoot.py img/juggle.png 17 PATTERN=92 PHONE="$(age 15)" PRESS="$stars" &
python3 shoot.py img/peekaboo.png 5.4 PATTERN=92 PHONE="$(age 7)" PRESS="$play" &
python3 shoot.py img/bubbles.png 19.5 PATTERN=92 PHONE="$(age 7)" PRESS="$play" &
wait
python3 shoot.py img/hide.png 37.6 PATTERN=92 PHONE="$(age 7)" PRESS="$play" &
python3 shoot.py img/surprise.png 3.6 PATTERN=92 PHONE="$(age 9)" PRESS="2:T350/256" &
python3 shoot.py img/party.png 8 PATTERN=92 PHONE="$(age 9)" PRESS="2:T350/256" &
python3 shoot.py img/book.png 3 PATTERN=92 PHONE="$(age 9)" PRESS="2:T93/105" &
wait
python3 shoot.py img/words.png 3 PATTERN=94 &
python3 shoot.py img/numbers.png 3 PATTERN=95 &
python3 shoot.py img/copyme.png 3 PATTERN=96 &
python3 shoot.py img/rest.png 3 PATTERN=93 PHONE="time $T;parent 1 lock" &
wait
python3 shoot.py img/snowman.png 10 PATTERN=101 SHAKE=2-3 &
python3 shoot.py img/clock-name.png 8 PATTERN=36 NAME=Bjorn BATTERY=64 &
python3 shoot.py img/fish.png 6 PATTERN=100 MIC=demo PRESS="2:T170/200,2.3:T300/200" &
python3 shoot.py img/brush.png 40 PATTERN=99 PRESS="1:T233/300" SHAKE=30-40 &
python3 shoot.py img/brush-star.png 124 PATTERN=99 PRESS="1:T233/300" &
wait
# Update 13
python3 shoot.py img/bedtime-clock.png 6 PATTERN=36 NAME=Artemis PHONE="time $T;parent 1 bedtime 0:00 23:59" &
python3 shoot.py img/backdrop.png 6 PATTERN=36 NAME=Bjorn SETTING_backdrop=8 SETTING_palette=2 &
python3 shoot.py img/name-pet.png 14 PATTERN=92 PHONE="parent 1 dusty egg" PRESS="1:T233/233,1.5:T233/233,2:T233/233,2.5:T233/233,3:T233/233" &
wait
