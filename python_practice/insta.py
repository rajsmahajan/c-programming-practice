# birth_flower.py
from particle_assemble import render

DATE    = "November 5"
FLOWER  = "Aster"
MEANING = "Wisdom & Merit"

render("Aster.jpg", "Aster_anim.mp4",
       mode="grow", rough=0.7, thresh=10)
print(f"{DATE}- Happy Birthday!")
print(f"Birth flower: {FLOWER} ({MEANING})")