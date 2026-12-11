# Makes the 466 x 466 squares on black (soft edges) from the originals.
# Run from m5-stopwatch/; writes sq-<name>.png to the scratch folder S.
# Square, on black, for the round screen: (crop box, square side, paste offset)
from PIL import Image, ImageDraw
import sys
D='art/originals/celeste/'; S='/tmp/claude-0/s/177615078440/scratchpad/'
plan={'laser-piggy':((0,0,1402,1122),1290,(-56,110)),
      'fight-for-love':((0,0,712,1100),860,(74,-20)),
      'laser-halo':((0,0,1024,1536),1180,(78,-10)),
      'shades-duo':((160,0,1440,1024),1280,(0,190))}
tiles=[]
for n,(box,side,off) in plan.items():
    c=Image.open(D+n+'.png').convert('RGB').crop(box)
    w,h=c.size; F=int(side*0.022)
    fm=Image.new('L',(w,h),255); px=fm.load()
    for y in range(h):
        for x in range(w):
            d=min(x if off[0]+x>0 else F, y if off[1]+y>0 else F,
                  w-1-x if off[0]+w<side else F, h-1-y if off[1]+h<side else F)
            if d<F: px[x,y]=int(255*(d/F)**1.5)
    sq=Image.new('RGB',(side,side)); sq.paste(c,off,fm)
    sq=sq.resize((466,466),Image.LANCZOS); sq.save(S+'sq-'+n+'.png')
    m=Image.new('L',(466,466),0); ImageDraw.Draw(m).ellipse((0,0,465,465),fill=255)
    out=Image.new('RGB',(466,466)); out.paste(sq,(0,0),m); tiles.append(out)
sheet=Image.new('RGB',(466*4,466)); [sheet.paste(t,(466*i,0)) for i,t in enumerate(tiles)]
sheet.save(S+'celeste-crops.png')
