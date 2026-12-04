#!/usr/bin/env python3
"""Menu redesign mockups for beta 0.9, drawn with the HD's real assets (smallFont/newHeaderFont,
ui.png sprites, the menu brick border and the bottom-screen beach backdrop of the current build).

usage: menu_mockups.py <HD game dir> <fonts dir (xnb_extract output)> <menu.png capture> <out dir>
Writes <style>_<screen>.png at 2x for styles inv / dlg / brick and screens select / name / settings.
"""
import json, os, sys
from PIL import Image, ImageDraw

GAME, FONTS, CAPTURE, OUT = sys.argv[1:5]
os.makedirs(OUT, exist_ok=True)
TW, TH, BW, BH = 400, 240, 320, 240

ui = Image.open(f"{GAME}/Data/ui.png").convert("RGBA")
def uis(name):
    for line in open(f"{GAME}/Data/ui.atlas"):
        if line.startswith(name + ":"):
            x, y, w, h = map(int, line.split(":")[1].split(",")[:4])
            return ui.crop((x, y, x + w, y + h))
    raise KeyError(name)
HEART, CLOCK, RUBY, SKULL, SHELL, KEY = (uis(n) for n in ("ui heart", "ui clock", "ui ruby", "ui skull", "ui shell", "ui key"))
SAVEI = uis("save_icon")
bricks = Image.open(f"{FONTS}/menuBackground.png").convert("RGBA")
capture = Image.open(CAPTURE).convert("RGBA")
# current bottom backdrop (the user likes it): sky/trees/sand rows above the old card, then the
# sea rows below it repeated down (the capture's card covers the middle)
_b = capture.crop((40, 240, 360, 480))
beach = Image.new("RGBA", (BW, BH))
beach.paste(_b.crop((0, 0, BW, 54)), (0, 0))
_sea = _b.crop((0, 190, BW, 240))
for _y in range(54, BH, 50): beach.paste(_sea, (0, _y))

class Font:
    def __init__(s, name):
        s.img = Image.open(f"{FONTS}/{name}.png").convert("RGBA")
        d = json.load(open(f"{FONTS}/{name}.json"))
        s.line, s.sp = d["line"], d["spacing"]
        s.g = {e["c"]: e for e in d["glyphs"]}
        s.cache = {}
    def width(s, t):
        return int(sum(sum(s.g.get(ord(ch), s.g[63])["k"]) + s.sp for ch in t))
    def draw(s, im, t, x, y, col):
        for ch in t:
            e = s.g.get(ord(ch), s.g[63])
            gx, gy, gw, gh = e["g"]; cx, cy = e["crop"][:2]
            key = (ord(ch), col)
            if key not in s.cache:
                gl = s.img.crop((gx, gy, gx + gw, gy + gh))
                tint = Image.new("RGBA", gl.size, col)
                tint.putalpha(gl.getchannel("A"))
                s.cache[key] = tint
            if gw and gh: im.alpha_composite(s.cache[key], (int(x + e["k"][0] + cx), int(y + cy)))
            x += sum(e["k"]) + s.sp
        return x
    def center(s, im, t, cx, y, col): s.draw(im, t, cx - s.width(t) / 2, y, col)

SMALL, HEAD = Font("smallFont_vwf"), Font("newHeaderFont")   # VWF: the HD "Variable Width Font" option

def tile(im, tex, box):
    x0, y0, x1, y1 = box
    for y in range(y0, y1, tex.height):
        for x in range(x0, x1, tex.width):
            im.alpha_composite(tex.crop((0, 0, min(tex.width, x1 - x), min(tex.height, y1 - y))), (x, y))

def tinted(spr, col):
    t = Image.new("RGBA", spr.size, col); t.putalpha(spr.getchannel("A")); return t

# ------------------------------------------------------------------ styles
class Style:
    """panel(box, kind) draws a panel; kind: 'frame' (window), 'row', 'sel' (selected row), 'key'."""
    def __init__(s, name, title, desc):
        s.name, s.title, s.desc = name, title, desc

class Inv(Style):
    # the in-game inventory: stone panels, black outline, dark text, cream selection
    PANEL, INNER, SHADE, LINE, TEXT, CREAM = (191, 191, 165, 255), (163, 163, 140, 255), (139, 139, 119, 255), (0, 0, 0, 255), (40, 40, 40, 255), (230, 230, 170, 255)
    bg_top = "dark"
    def panel(s, d, box, kind):
        x0, y0, x1, y1 = box
        fill = {"frame": s.PANEL, "row": s.INNER, "sel": s.CREAM, "key": s.INNER, "keysel": s.CREAM, "btn": s.INNER}[kind]
        d.rounded_rectangle(box, 3 if kind == "frame" else 2, fill=fill, outline=s.LINE)
        if kind in ("row", "key", "btn"):
            d.line((x0 + 2, y1 - 1, x1 - 2, y1 - 1), fill=s.SHADE)
        if kind in ("sel", "keysel"):
            d.rounded_rectangle((x0 + 1, y0 + 1, x1 - 1, y1 - 1), 2, outline=(184, 184, 101, 255))
    text = TEXT; text_dim = (90, 90, 80, 255); head = TEXT; head_bg = CREAM; accent = (206, 0, 41, 255)

class Dlg(Style):
    # the game's dialog box: black, white rounded border, white text, arrow cursor
    PANEL, LINE, TEXT = (0, 0, 0, 235), (248, 248, 248, 255), (248, 248, 248, 255)
    bg_top = "dark"
    def panel(s, d, box, kind):
        x0, y0, x1, y1 = box
        if kind == "frame":
            d.rounded_rectangle(box, 5, fill=s.PANEL, outline=s.LINE, width=2)
        elif kind in ("sel", "keysel"):
            d.rounded_rectangle(box, 3, fill=(40, 40, 64, 255), outline=s.LINE)
        else:
            d.rounded_rectangle(box, 3, fill=(16, 16, 24, 255), outline=(120, 120, 140, 255))
    text = TEXT; text_dim = (160, 160, 170, 255); head = TEXT; head_bg = None; accent = (248, 200, 72, 255)

class Brick(Style):
    # LADX file select: brick border + cream HUD panels (the top HUD's colours)
    CREAM, LINE, TEXT, ROW = (230, 230, 170, 255), (0, 0, 0, 255), (40, 24, 16, 255), (248, 248, 216, 255)
    bg_top = "bricks"
    def panel(s, d, box, kind):
        x0, y0, x1, y1 = box
        if kind == "frame":
            d.rounded_rectangle(box, 4, fill=s.CREAM, outline=s.LINE, width=2)
        elif kind in ("sel", "keysel"):
            d.rounded_rectangle(box, 2, fill=(248, 200, 120, 255), outline=(96, 32, 16, 255), width=2)
        else:
            d.rounded_rectangle(box, 2, fill=s.ROW, outline=(150, 120, 80, 255))
    text = TEXT; text_dim = (120, 96, 72, 255); head = (248, 248, 248, 255); head_bg = (96, 32, 16, 255); accent = (206, 0, 41, 255)

STYLES = [Inv("inv", "A · Inventory panels", ""), Dlg("dlg", "B · Dialog box", ""), Brick("brick", "C · Bricks + cream", "")]

def cursor(im, st, x, y):
    """HD-style cursor: a heart for the stone/brick styles, a white arrow for the dialog style."""
    if isinstance(st, Dlg):
        d = ImageDraw.Draw(im); d.polygon([(x, y), (x + 5, y + 4), (x, y + 8)], fill=(248, 248, 248, 255))
    else:
        im.alpha_composite(HEART, (x, y))

def header(im, st, t, cx, y):
    d = ImageDraw.Draw(im)
    w = HEAD.width(t)
    if st.head_bg:
        d.rounded_rectangle((cx - w / 2 - 8, y - 2, cx + w / 2 + 8, y + 17), 3, fill=st.head_bg, outline=(0, 0, 0, 255))
    HEAD.center(im, t, cx, y, st.head)

def top_bg(st):
    im = Image.new("RGBA", (TW, TH), (0, 0, 0, 255))
    if st.bg_top == "bricks":
        tile(im, bricks, (0, 0, TW, TH))
        ImageDraw.Draw(im).rectangle((16, 12, TW - 17, TH - 13), fill=(0, 0, 0, 255))
    else:
        tile(im, bricks, (0, 0, TW, TH))
        ImageDraw.Draw(im).rectangle((20, 0, TW - 21, TH), fill=(0, 0, 0, 255))
    return im

def hearts(im, x, y, n, full):
    for i in range(n):
        im.alpha_composite(HEART if i < full else tinted(HEART, (90, 60, 60, 255)), (x + i * 8, y))

SLOTS = [("Link", 6, 4, "03:41", 2, 151, 7, 3), None, None]

# ------------------------------------------------------------------ screens
def player_select(st):
    top = top_bg(st); d = ImageDraw.Draw(top)
    header(top, st, "PLAYER SELECT", TW / 2, 10)
    for i in range(3):
        y = 40 + i * 50
        box = (60, y, TW - 60, y + 42)
        st.panel(d, box, "sel" if i == 0 else "row")
        s = SLOTS[i]
        SMALL.draw(top, str(i + 1), 72, y + 15, st.text_dim)
        if s:
            name, maxh, h, t, *_ = s
            SMALL.draw(top, name, 88, y + 8, st.text)
            hearts(top, 88, y + 24, maxh, h)
            top.alpha_composite(CLOCK, (TW - 120, y + 9)); SMALL.draw(top, t, TW - 110, y + 6, st.text)
            top.alpha_composite(SAVEI, (TW - 82, y + 20))
        else:
            SMALL.draw(top, "New Game", 88, y + 15, st.text_dim)
        if i == 0: cursor(top, st, 46, y + 17)
    SMALL.center(top, "A  Start      B  Back      Y  Copy      X  Erase", TW / 2, TH - 22, (200, 200, 200, 255) if st.bg_top != "bricks" else (248, 248, 248, 255))

    bot = beach.copy(); d = ImageDraw.Draw(bot)
    st.panel(d, (10, 8, BW - 10, 186), "frame")
    name, maxh, h, t, deaths, rupees, shells, inst = SLOTS[0]
    header(bot, st, "Link", BW / 2, 14)
    hearts(bot, BW // 2 - maxh * 4, 38, maxh, h)
    rows = [(CLOCK, "Play time", t), (SKULL, "Deaths", str(deaths)), (RUBY, "Rupees", str(rupees)), (SHELL, "Secret Seashells", str(shells))]
    for i, (ic, label, val) in enumerate(rows):
        y = 54 + i * 18
        bot.alpha_composite(ic, (26, y + 3))
        SMALL.draw(bot, label, 42, y, st.text)
        SMALL.draw(bot, val, BW - 26 - SMALL.width(val), y, st.text)
    SMALL.draw(bot, "Instruments", 26, 130, st.text)
    for i in range(8):
        x = 26 + i * 34; y = 146
        d.ellipse((x, y, x + 24, y + 24), fill=st.accent if i < inst else None, outline=st.text_dim, width=1)
    # touch buttons
    for i, (label, kind) in enumerate([("Start", "sel"), ("Copy", "btn"), ("Erase", "btn")]):
        x = 10 + i * 102
        st.panel(d, (x, 196, x + 96, 230), kind)
        SMALL.center(bot, label, x + 48, 207, st.text)
    return top, bot

def name_entry(st):
    top = top_bg(st); d = ImageDraw.Draw(top)
    header(top, st, "NEW GAME", TW / 2, 10)
    st.panel(d, (90, 60, TW - 90, 120), "frame")
    SMALL.center(top, "Enter your name", TW / 2, 68, st.text_dim)
    name = "MARIN"
    w = HEAD.width(name)
    HEAD.draw(top, name, TW / 2 - w / 2, 88, st.text)
    if True:
        d.rectangle((TW / 2 + w / 2 + 2, 104, TW / 2 + w / 2 + 9, 105), fill=st.text)
    SMALL.center(top, "Touch the keyboard below", TW / 2, 150, (200, 200, 200, 255))
    SMALL.center(top, "A  Type    B  Delete    START  OK", TW / 2, TH - 22, (200, 200, 200, 255))

    bot = beach.copy(); d = ImageDraw.Draw(bot)
    st.panel(d, (4, 6, BW - 4, BH - 6), "frame")
    rows = ["QWERTYUIOP", "ASDFGHJKL", "ZXCVBNM"]
    kw, kh = 28, 30
    for r, keys in enumerate(rows):
        x0 = (BW - len(keys) * (kw + 2)) // 2
        for i, ch in enumerate(keys):
            x, y = x0 + i * (kw + 2), 16 + r * (kh + 4)
            sel = (r, i) == (0, 2)
            st.panel(d, (x, y, x + kw, y + kh), "keysel" if sel else "key")
            SMALL.center(bot, ch, x + kw / 2, y + 9, st.text)
    # bottom row: shift, numbers, space, delete, ok
    y = 16 + 3 * (kh + 4)
    for label, x, w, kind in [("Shift", 12, 52, "key"), ("123", 68, 40, "key"), ("Space", 112, 96, "key"), ("Del", 212, 44, "key"), ("OK", 260, 48, "sel")]:
        st.panel(d, (x, y, x + w, y + kh), kind)
        SMALL.center(bot, label, x + w / 2, y + 9, st.text)
    SMALL.center(bot, "5 / 10 letters", BW / 2, y + kh + 10, st.text_dim)
    return top, bot

def settings(st):
    top = top_bg(st); d = ImageDraw.Draw(top)
    bot = beach.copy(); d = ImageDraw.Draw(bot)
    st.panel(d, (4, 4, BW - 4, BH - 4), "frame")
    header(bot, st, "VIDEO", BW / 2, 10)
    rows = [("Camera", "< Modern >"), ("Zoom", "< 2x >"), ("Heart Size", "< 2x >"), ("Text Size", "< 1x >"), ("HUD Background", "On"), ("Modern Rupees", "Off")]
    for i, (k, v) in enumerate(rows):
        y = 36 + i * 26
        st.panel(d, (12, y, BW - 12, y + 22), "sel" if i == 1 else "row")
        SMALL.draw(bot, k, 24, y + 5, st.text)
        SMALL.draw(bot, v, BW - 24 - SMALL.width(v), y + 5, st.text)
        if i == 1: cursor(bot, st, 4 + 2, y + 7)
    for i, label in enumerate(["< Audio", "Back", "Game >"]):
        x = 12 + i * 100
        st.panel(d, (x, BH - 36, x + 96, BH - 12), "btn")
        SMALL.center(bot, label, x + 48, BH - 30, st.text)
    # top: the game keeps running behind (dimmed) -- represented by the capture's top half
    top = capture.crop((0, 0, TW, TH)).copy()
    ImageDraw.Draw(top).rectangle((0, 0, TW, TH), fill=(0, 0, 0, 120))
    return top, bot

def compose(top, bot):
    im = Image.new("RGBA", (TW, TH + BH), (0, 0, 0, 255))
    im.alpha_composite(top, (0, 0)); im.alpha_composite(bot, ((TW - BW) // 2, TH))
    return im.resize((TW * 2, (TH + BH) * 2), Image.NEAREST)

for st in STYLES:
    for scr, fn in (("select", player_select), ("name", name_entry), ("settings", settings)):
        compose(*fn(st)).save(f"{OUT}/{st.name}_{scr}.png")
print("ok", OUT)
