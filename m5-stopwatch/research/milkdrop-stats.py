#!/usr/bin/env python3
"""Measures how MilkDrop presets tie sound to motion, for guides/1.

Usage: python3 milkdrop-stats.py <folder of .milk presets>
for example a clone of github.com/projectM-visualizer/presets-cream-of-the-crop.
The first part counts direct uses of the sound; the second also follows it
through helper variables (q1 = bass; rot = q1 * 0.1).
"""
import re,sys,glob,statistics as st,collections
root=sys.argv[1]
files=glob.glob(root+'/**/*.milk',recursive=True)
N=len(files)
c=collections.Counter(); decays=[]; zooms=[]; rots=[]
audio_raw=re.compile(r'\b(bass|mid|treb|vol)\b(?!_)'); audio_att=re.compile(r'\b(bass_att|mid_att|treb_att|vol_att)\b')
timef=re.compile(r'\b(time|frame)\b')
for f in files:
  t=open(f,encoding='latin-1').read()
  m=re.search(r'^fDecay=([\d.]+)',t,re.M)
  if m: decays.append(float(m.group(1)))
  pf=[l.split('=',1)[1] for l in re.findall(r'^per_frame_\d+=.*$',t,re.M)]
  pp=[l.split('=',1)[1] for l in re.findall(r'^per_pixel_\d+=.*$',t,re.M)]
  code=pf+pp
  def assigns(var):
    return [l for l in code if re.match(r'\s*'+var+r'\s*=',l) or re.search(r';\s*'+var+r'\s*=',l)]
  for var in ['rot','zoom','dx','dy','warp','wave_r','wave_g','wave_b','decay','cx','cy']:
    L=assigns(var)
    if not L: continue
    c[var+':set']+=1
    s=' '.join(L)
    raw=bool(audio_raw.search(s)); att=bool(audio_att.search(s)); tm=bool(timef.search(s))
    if raw: c[var+':raw']+=1
    if att: c[var+':att']+=1
    if raw or att: c[var+':audio']+=1
    if tm: c[var+':time']+=1
    if tm and not (raw or att): c[var+':timeonly']+=1
  allc=' '.join(code)
  if re.search(r'\bbeat\b|above\(\s*bass\s*,|bass\s*>\s*',allc): c['beatlogic']+=1
  if audio_att.search(allc): c['anyatt']+=1
  if audio_raw.search(allc): c['anyraw']+=1
  if timef.search(allc): c['anytime']+=1
  if 'shader' in t.lower() and re.search(r'^warp_1=|^comp_1=',t,re.M): c['shaders']+=1
print('presets',N)
print('decay median',st.median(decays),'p10',sorted(decays)[len(decays)//10],'p90',sorted(decays)[9*len(decays)//10])
print('share decay>=0.95: %.0f%%'%(100*sum(d>=0.95 for d in decays)/len(decays)), ' >=0.98: %.0f%%'%(100*sum(d>=0.98 for d in decays)/len(decays)))
for k in ['anyraw','anyatt','anytime','beatlogic','shaders']: print(k,'%.0f%%'%(100*c[k]/N))
for var in ['rot','zoom','dx','dy','warp','cx','cy','wave_r']:
  s=c[var+':set']
  if s: print(f"{var}: set by code in {100*s/N:.0f}% | of those: audio {100*c[var+':audio']/s:.0f}% (raw {100*c[var+':raw']/s:.0f}%, att {100*c[var+':att']/s:.0f}%), time {100*c[var+':time']/s:.0f}%, time-only {100*c[var+':timeonly']/s:.0f}%")

print()
print("With sound followed through helper variables:")
import re,sys,glob,collections
files=glob.glob(sys.argv[1]+'/**/*.milk',recursive=True); N=len(files)
AUD={'bass','mid','treb','vol','bass_att','mid_att','treb_att','vol_att'}; TIME={'time','frame','fps','progress'}
ident=re.compile(r'[A-Za-z_][A-Za-z_0-9]*')
c=collections.Counter()
def stmts(lines):
  for l in lines:
    for s in l.split(';'):
      m=re.match(r'\s*([A-Za-z_][A-Za-z_0-9]*)\s*=(?!=)(.*)',s)
      if m: yield m.group(1),m.group(2)
for f in files:
  t=open(f,encoding='latin-1').read()
  pf=[l.split('=',1)[1] for l in re.findall(r'^per_frame_\d+=.*$',t,re.M)]
  pp=[l.split('=',1)[1] for l in re.findall(r'^per_pixel_\d+=.*$',t,re.M)]
  taint={}  # var -> set of {'a','t'}
  def src(expr):
    s=set()
    for w in ident.findall(expr):
      if w in AUD: s.add('a')
      if w in TIME: s.add('t')
      s|=taint.get(w,set())
    return s
  setv=collections.defaultdict(set)
  for _ in range(2):
    for v,e in stmts(pf+pp):
      s=src(e)
      if v in ('rot','zoom','dx','dy','warp','cx','cy','sx','sy'):
        setv[v]|=s; setv[v].add('set')
      taint[v]=taint.get(v,set())|s
  for v,s in setv.items():
    c[v+':set']+=1
    if 'a' in s: c[v+':a']+=1
    if 't' in s and 'a' not in s: c[v+':tonly']+=1
    if s=={'set'}: c[v+':const']+=1
print('presets',N)
for v in ['rot','zoom','dx','dy','warp','cx','sx']:
  s=c[v+':set']
  print(f"{v}: animated in {100*s/N:.0f}% of presets; of those, any sound link {100*c[v+':a']/s:.0f}%, time/oscillator only {100*c[v+':tonly']/s:.0f}%")
