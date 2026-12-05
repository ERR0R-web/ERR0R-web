from pathlib import Path
from artlib import Atlas, Layer


root = Path(__file__).resolve().parents[1]
a = Atlas([("BLACK", "#000000")])
plate = Layer(114, 118)
plate.ell(6, 80, 107, 111, "#24324d")
plate.poly([(8,92),(47,75),(105,84),(104,96),(66,110),(16,103)],"#557086")
plate.line([(15,91),(63,100),(102,87)],"#84a3ad",3)
for j, (cx, colors) in enumerate([(31,("#d88476","#ffb98e")),
                                 (74,("#78b5ae","#b8e4bd"))]):
    body, sheen = colors
    plate.rrect(cx-6, 23+j*7, cx+6, 93+j*3, 5, "#a3bbc3")
    for pos in range(3):
        y = 41+pos*17+j*4
        plate.ell(cx-18,y+4,cx+18,y+21,"#33455e")
        plate.ell(cx-18,y,cx+18,y+16,body)
        plate.ell(cx-13,y+1,cx+13,y+10,sheen)
        plate.ell(cx-5,y+2,cx+5,y+9,"#557086")
    plate.line([(cx-4,25+j*7),(cx+5,25+j*7)],"#dce7dc",2)
for x,y,c in ((9,31,"#f1bc8a"),(93,39,"#8acfc3"),(103,59,"#f1bc8a")):
    plate.line([(x-4,y),(x+4,y)],c,1)
    plate.line([(x,y-4),(x,y+4)],c,1)
a.add("DECK", plate.sprite(light=False))
a.write(root, "build/shots/contact_sheet.png")

# The home-screen icon (assets/icon.png) is not drawn here since 1.0.1: it is the cartridge icon from
# brand/tools/gen_game_icons.py (website/prototype/project/icons/atelierspirale.png), copied to assets/icon.png.
