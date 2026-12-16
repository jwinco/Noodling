# Pictures of the case for guide page 9

The case is yetzt's **M5Stack StopWatch Magnetic Grip Case**
(printables.com/model/1747065). Its file is not kept here (it is yetzt's;
download it from Printables). With the 3MF downloaded:

```bash
mkdir work && cd work && unzip ../counterclock-m5-case-v2.3mf -d x
python3 ../load3mf.py x/3D/3dmodel.model .      # v.npy, f.npy
python3 ../drawing.py . drawing.svg             # the measured drawing (numpy)
mkdir r && cp ../scene.html ../shot.js r/ && python3 ../tostl.py . r/case.stl
cp ../../../guide-source/img/moth.png r/screen.png
cd r && npm install three@0.170.0 && node shot.js "hero|view=hero" "empty|view=hero&watch=0" "back|view=back&watch=0"
```

Then crop the renders onto white and copy them and `drawing.svg` into
`guide-source/img/case/` (`case-hero.png`, `case-empty.png`,
`case-back.png`, `case-drawing.svg`).
