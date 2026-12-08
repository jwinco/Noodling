"""Turns renders/spin-frames/ into renders/party-puck-spin.gif."""
from pathlib import Path
from PIL import Image

here = Path(__file__).resolve().parent.parent / "renders"
frames = [Image.open(f).convert("RGB").resize((480, 360), Image.LANCZOS)
          for f in sorted((here / "spin-frames").glob("f*.png"))]
frames[0].save(here / "party-puck-spin.gif", save_all=True, append_images=frames[1:],
               duration=70, loop=0, optimize=True)
print(len(frames), "frames")
