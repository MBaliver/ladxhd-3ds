#!/usr/bin/env python3
"""Beta 0.9 menu redesign: mockups of EVERY menu screen, drawn with the HD's own assets.

Decisions (grill 2026-12-04): style B (dialog box) outside the game, style A (inventory stone)
inside it; the top screen shows, the bottom screen acts; fairy cursor on main menus, pulsing heart
in lists; font follows the VWF option (VWF here); top background outside the game = the HD
"Menu Border" (LADX bricks).

usage: menu_mockups_all.py <HD game dir> <fonts dir> <captures dir> <out dir>
  fonts dir: xnb_extract output (smallFont_vwf, newHeaderFont, menuBackground)
  captures dir: menu.png (host Player Select), inv.png (host in-game), cia.png (Azahar title)
"""
import json, os, sys
from PIL import Image, ImageDraw

GAME, FONTS, CAP, OUT = sys.argv[1:5]
DATA = f"{GAME}/Data"
os.makedirs(OUT, exist_ok=True)
TW, TH, BW, BH = 400, 240, 320, 240

# ------------------------------------------------------------------ assets
def atlas(png, atl):
    im = Image.open(png).convert("RGBA"); d = {}
    for line in open(atl):
        if ":" in line:
            k, v = line.strip().split(":", 1)
            x, y, w, h = map(int, v.split(",")[:4]); d[k] = im.crop((x, y, x + w, y + h))
    return d
UI = atlas(f"{DATA}/ui.png", f"{DATA}/ui.atlas")
IT = atlas(f"{DATA}/Map Objects/items.png", f"{DATA}/Map Objects/items.atlas")
OB = atlas(f"{DATA}/Map Objects/objects.png", f"{DATA}/Map Objects/objects.atlas")
INTRO = Image.open(f"{DATA}/Intro/intro.png").convert("RGBA")
LINK1 = Image.open(f"{DATA}/Map Objects/link1.png").convert("RGBA") if os.path.exists(f"{DATA}/Map Objects/link1.png") else None
def link_sprite(cloak, shield=True):
    # menu_link.ani: green/blue/red at y 1, x 3/20 (13x16 / 14x16 with shield), rows 18 px apart per cloak
    y = {"green": 1, "blue": 1, "red": 1}[cloak]
    x = {"green": (3, 20), "blue": (39, 56), "red": (75, 92)}[cloak][1 if shield else 0]
    return LINK1.crop((x, y, x + (14 if shield else 13), y + 16)) if LINK1 else Image.new("RGBA", (13, 16))
FAIRY = OB.get("fairy") or IT.get("fairy")
HEART, CLOCK, RUBY, SKULL, SHELL, SAVEI = UI["ui heart"], UI["ui clock"], UI["ui ruby"], UI["ui skull"], UI["ui shell"], UI["save_icon"]
GAMEOVER = UI["ui game over"]
BRICKS = Image.open(f"{FONTS}/menuBackground.png").convert("RGBA")
LNG = {}
for line in open(f"{DATA}/Languages/eng.lng", encoding="utf-8"):
    k, _, v = line.rstrip("\n").partition(" ")
    if k: LNG[k] = v
def L(k, fb=None): return LNG.get(k, fb if fb is not None else k).split(":")[0].strip()

menu_cap = Image.open(f"{CAP}/menu.png").convert("RGBA")
inv_cap = Image.open(f"{CAP}/inv.png").convert("RGBA")
_b = menu_cap.crop((40, 240, 360, 480))
BEACH = Image.new("RGBA", (BW, BH)); BEACH.paste(_b.crop((0, 0, BW, 54)), (0, 0))
for _y in range(54, BH, 50): BEACH.paste(_b.crop((0, 190, BW, 240)), (0, _y))
GAME_TOP = inv_cap.crop((0, 0, TW, TH))
# in-game bottom backdrop: the navy behind the inventory tabs, with a faint 2 px check
BOT_IN = Image.new("RGBA", (BW, BH), (26, 36, 70, 255))
_d = ImageDraw.Draw(BOT_IN)
for _y in range(0, BH, 4):
    for _x in range((_y // 4) % 2 * 4, BW, 8): _d.rectangle((_x, _y, _x + 1, _y + 1), fill=(34, 46, 86, 255))

class Font:
    def __init__(s, name):
        s.img = Image.open(f"{FONTS}/{name}.png").convert("RGBA")
        d = json.load(open(f"{FONTS}/{name}.json")); s.sp = d["spacing"]; s.g = {e["c"]: e for e in d["glyphs"]}; s.c = {}
    def width(s, t): return int(sum(sum(s.g.get(ord(ch), s.g[63])["k"]) + s.sp for ch in t))
    def draw(s, im, t, x, y, col):
        for ch in t:
            e = s.g.get(ord(ch), s.g[63]); gx, gy, gw, gh = e["g"]; cx, cy = e["crop"][:2]
            if gw and gh:
                key = (ord(ch), col)
                if key not in s.c:
                    gl = s.img.crop((gx, gy, gx + gw, gy + gh)); t2 = Image.new("RGBA", gl.size, col); t2.putalpha(gl.getchannel("A")); s.c[key] = t2
                im.alpha_composite(s.c[key], (int(x + e["k"][0] + cx), int(y + cy)))
            x += sum(e["k"]) + s.sp
        return x
    def center(s, im, t, cx, y, col): s.draw(im, t, cx - s.width(t) / 2, y, col)
    def right(s, im, t, rx, y, col): s.draw(im, t, rx - s.width(t), y, col)
SM, HD = Font("smallFont_vwf"), Font("newHeaderFont")

def tint(spr, col): t = Image.new("RGBA", spr.size, col); t.putalpha(spr.getchannel("A")); return t
def big(spr, k=2): return spr.resize((spr.width * k, spr.height * k), Image.NEAREST)
def tile(im, tex, box):
    x0, y0, x1, y1 = box
    for y in range(y0, y1, tex.height):
        for x in range(x0, x1, tex.width):
            im.alpha_composite(tex.crop((0, 0, min(tex.width, x1 - x), min(tex.height, y1 - y))), (x, y))

# ------------------------------------------------------------------ the two styles
def serrated(d, box, fill, edge=(248, 248, 248, 255)):
    """LADX file-select frame: black window, white 2 px border with a 1 px notch every 4 px."""
    x0, y0, x1, y1 = box
    d.rectangle(box, fill=fill)
    d.rectangle((x0, y0, x1, y1), outline=edge, width=2)
    for x in range(x0 + 3, x1 - 2, 4): d.point((x, y0), fill=fill); d.point((x, y1), fill=fill)
    for y in range(y0 + 3, y1 - 2, 4): d.point((x0, y), fill=fill); d.point((x1, y), fill=fill)
    for cx, cy in ((x0, y0), (x1, y0), (x0, y1), (x1, y1)): d.point((cx, cy), fill=(0, 0, 0, 0))
class B:   # dialog box, outside the game (LADX file-select frame)
    TEXT, DIM, ACC = (248, 248, 248, 255), (170, 170, 185, 255), (248, 200, 72, 255)
    def panel(d, box, kind="row", pressed=False):
        if kind == "frame": serrated(d, box, (0, 0, 0, 255))
        elif kind == "sel":
            d.rounded_rectangle(box, 4, fill=(52, 60, 112, 255), outline=(248, 248, 248, 255), width=2)
        elif kind == "danger": d.rounded_rectangle(box, 4, fill=(88, 16, 24, 255), outline=(248, 120, 120, 255), width=1)
        else: d.rounded_rectangle(box, 4, fill=(14, 14, 22, 255), outline=(120, 120, 140, 255))
        x0, y0, x1, y1 = box
        if kind in ("row", "sel", "danger"):   # bevel: light top edge, dark bottom edge
            d.line((x0 + 4, y0 + 1, x1 - 4, y0 + 1), fill=(255, 255, 255, 50) if kind == "row" else (255, 255, 255, 90))
class A:   # inventory stone, inside the game
    TEXT, DIM, ACC = (40, 40, 40, 255), (56, 56, 48, 255), (206, 0, 41, 255)
    def panel(d, box, kind="row", pressed=False):
        x0, y0, x1, y1 = box
        fill = {"frame": (191, 191, 165, 255), "row": (163, 163, 140, 255), "sel": (230, 230, 170, 255), "danger": (220, 160, 150, 255)}[kind]
        d.rounded_rectangle(box, 3 if kind == "frame" else 2, fill=fill, outline=(0, 0, 0, 255))
        d.line((x0 + 3, y0 + 1, x1 - 3, y0 + 1), fill=(236, 236, 214, 255) if kind != "sel" else (255, 255, 230, 255))   # light top bevel
        d.line((x0 + 3, y1 - 1, x1 - 3, y1 - 1), fill=(120, 120, 100, 255))                                        # shadow bottom bevel
        if kind == "sel": d.rounded_rectangle((x0 - 1, y0 - 1, x1 + 1, y1 + 1), 3, outline=(40, 40, 40, 255), width=2)  # focus: thick dark ring

def header(im, st, t, cx, y):
    d = ImageDraw.Draw(im); w = HD.width(t)
    if st is A: d.rounded_rectangle((cx - w / 2 - 8, y - 2, cx + w / 2 + 8, y + 17), 3, fill=(230, 230, 170, 255), outline=(0, 0, 0, 255))
    else: serrated(d, (int(cx - w / 2 - 10), y - 4, int(cx + w / 2 + 10), y + 19), (0, 0, 0, 255))
    HD.center(im, t, cx, y, st.TEXT if st is A else (248, 248, 248, 255))
def fairy(im, x, y): im.alpha_composite(FAIRY, (x, y))
def heart_cursor(im, x, y): im.alpha_composite(HEART, (x, y)); im.alpha_composite(tint(HEART, (255, 255, 255, 70)), (x, y - 1))
EMPTY_HEART = Image.new("RGBA", HEART.size)
_a = HEART.getchannel("A"); _ed = ImageDraw.Draw(EMPTY_HEART)
for _y in range(HEART.height):
    for _x in range(HEART.width):
        if _a.getpixel((_x, _y)):
            edge = any(not (0 <= _x + dx < HEART.width and 0 <= _y + dy < HEART.height) or not _a.getpixel((_x + dx, _y + dy)) for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)))
            _ed.point((_x, _y), fill=(232, 232, 232, 255) if edge else (60, 40, 48, 255))
def hearts(im, x, y, maxh, hp):
    """Full / partial / empty differ by SHAPE, not only colour (empty = outline, partial = filled share)."""
    for i in range(maxh):
        q = max(0, min(4, hp - i * 4)); px = x + i * 8
        im.alpha_composite(EMPTY_HEART, (px, y))
        if q: im.alpha_composite(HEART.crop((0, 0, max(1, round(HEART.width * q / 4)), HEART.height)), (px, y))
def button(im, st, box, label, kind="row", icon=None):
    d = ImageDraw.Draw(im); st.panel(d, box, kind)
    x0, y0, x1, y1 = box; cy = (y0 + y1) // 2 - 6
    if icon is not None:
        w = SM.width(label) + icon.width + 4; x = (x0 + x1) / 2 - w / 2
        im.alpha_composite(icon, (int(x), (y0 + y1) // 2 - icon.height // 2)); SM.draw(im, label, x + icon.width + 4, cy, st.TEXT)
    else: SM.center(im, label, (x0 + x1) / 2, cy, st.TEXT)
def hint(im, t, y=None, col=(230, 230, 230, 255), pill=True):
    y = y if y is not None else im.height - 14; w = SM.width(t)
    if pill:
        ov = Image.new("RGBA", im.size); ImageDraw.Draw(ov).rounded_rectangle((im.width / 2 - w / 2 - 6, y - 1, im.width / 2 + w / 2 + 6, y + 12), 5, fill=(0, 0, 0, 200)); im.alpha_composite(ov)
    SM.center(im, t, im.width / 2, y, col)

def top_outside():
    im = Image.new("RGBA", (TW, TH), (0, 0, 0, 255)); tile(im, BRICKS, (0, 0, TW, TH))
    ImageDraw.Draw(im).rectangle((16, 12, TW - 17, TH - 13), fill=(0, 0, 0, 255)); return im
def darken(im, a):
    im.alpha_composite(Image.new("RGBA", im.size, (0, 0, 0, a))); return im
def top_ingame(dim=110): return darken(GAME_TOP.copy(), dim)

SAVES = [dict(name="Link", maxh=7, hp=22, time="03:41", deaths=2, rupees=151, shells=7, inst=[1, 1, 1, 0, 0, 0, 0, 0], cloak="green", sword2=False, mirror=False),
         dict(name="Marin", maxh=14, hp=56, time="21:08", deaths=0, rupees=842, shells=26, inst=[1] * 8, cloak="red", sword2=True, mirror=True), None]

def slot_list(top, st, sel, mark=None, fy=34):
    d = ImageDraw.Draw(top)
    for i, s in enumerate(SAVES):
        y = fy + i * 52; box = (64, y, TW - 64, y + 44)
        st.panel(d, box, "sel" if i == sel else "row")
        d.ellipse((70, y + 13, 84, y + 27), fill=(0, 0, 0, 255), outline=(248, 248, 248, 255) if i == sel else (170, 170, 185, 255), width=1)
        SM.center(top, str(i + 1), 77, y + 14, st.TEXT)
        if s:
            top.alpha_composite(link_sprite(s["cloak"], True), (88, y + 14))
            SM.draw(top, s["name"], 110, y + 8, st.TEXT)
            hearts(top, 110, y + 26, min(s["maxh"], 14), s["hp"])
            top.alpha_composite(CLOCK, (TW - 128, y + 10)); SM.draw(top, s["time"], TW - 118, y + 7, st.TEXT)
            top.alpha_composite(SKULL, (TW - 128, y + 25)); SM.draw(top, str(s["deaths"]), TW - 114, y + 24, B.ACC if s["deaths"] == 0 else st.TEXT)
        else:
            top.alpha_composite(tint(link_sprite("green", False), (90, 90, 110, 255)), (88, y + 14))
            SM.draw(top, L("main_menu_new_game", "New Game"), 110, y + 16, st.DIM)
        if mark == i:
            d.rounded_rectangle((TW - 64 - 66, y - 6, TW - 64 - 4, y + 6), 3, fill=(248, 200, 72, 255), outline=(0, 0, 0, 255))
            SM.center(top, "Copy from", TW - 64 - 35, y - 6, (0, 0, 0, 255))
        if i == sel: fairy(top, 46, y + 14 + (i % 2))

# ------------------------------------------------------------------ screens
SCREENS = []
def screen(name, title, note, group):
    def deco(fn): SCREENS.append((name, title, note, group, fn)); return fn
    return deco

@screen("title", "Title", "Logo só em cima (uma vez). Embaixo: a cena viva, um 'Touch to start' discreto e a versão.", "Fora do jogo · estilo B")
def s_title():
    top = Image.open(f"{CAP}/cia.png").convert("RGBA").crop((350, 224, 750, 464))
    text = INTRO.crop((128, 1, 254, 57)); rows = [y for y in range(text.height) if any(text.getpixel((x, y))[3] for x in range(text.width))]
    split = next(y for a, y in zip(rows, rows[1:]) if y - a > 3)
    tl = text.crop((0, rows[0], 126, split)); tl = tl.crop(tl.getbbox()); bl = text.crop((0, split, 126, rows[-1] + 1)); bl = bl.crop(bl.getbbox())
    z = INTRO.crop((1, 1, 127, 57)); x0 = TW // 2 - 63 - 18; y = 16
    top.alpha_composite(tl, (x0 + 63 - tl.width // 2, y)); y += tl.height + 2
    top.alpha_composite(z, (x0, y)); y += z.height + 2
    top.alpha_composite(bl, (x0 + 63 - bl.width // 2, y)); top.alpha_composite(INTRO.crop((682, 282, 726, 320)), (x0 + 130, y - 30))
    bot = BEACH.copy()
    hint(bot, "Touch to start", 196, (248, 248, 248, 255)); hint(bot, "beta 0.9", BH - 15)
    return top, bot

@screen("select", "Player Select", "Cima: os slots com o Link de cada save (cor da túnica), tempo e mortes (0 mortes em dourado, como no HD). Fada = cursor. Embaixo: ficha completa do slot + Start/Copy/Erase.", "Fora do jogo · estilo B")
def s_select():
    top = top_outside(); header(top, B, L("main_menu_header", "Player Select").upper(), TW / 2, 10)
    slot_list(top, B, 0); hint(top, "A Start   Y Copy   X Erase   B Back", TH - 26)
    bot = BEACH.copy(); d = ImageDraw.Draw(bot); B.panel(d, (8, 6, BW - 8, 190), "frame")
    s = SAVES[0]
    bot.alpha_composite(big(link_sprite(s["cloak"])), (22, 14)); HD.draw(bot, s["name"], 56, 14, B.TEXT)
    hearts(bot, 56, 36, s["maxh"], s["hp"])
    # equipment column
    for i, spr in enumerate([IT["sword2" if s["sword2"] else "sword1"], IT["mirror shield" if s["mirror"] else "shield"]]):
        bot.alpha_composite(spr, (BW - 50 + i * 14, 18))
    rows = [(CLOCK, L("main_menu_playtime", "Play Time"), s["time"]), (SKULL, "Deaths", str(s["deaths"])), (RUBY, "Rupees", str(s["rupees"])), (SHELL, "Secret Seashells", str(s["shells"]))]
    for i, (ic, k, v) in enumerate(rows):
        x = 20 + (i % 2) * 146; y = 56 + (i // 2) * 18
        bot.alpha_composite(ic, (x, y + 3)); SM.draw(bot, k, x + 12, y, B.DIM); SM.right(bot, v, x + 136, y, B.TEXT)
    SM.draw(bot, "Instruments of the Sirens", 20, 98, B.DIM)
    for i in range(8):
        x = 22 + i * 36; y = 114
        got = s["inst"][i]
        d.rounded_rectangle((x - 2, y - 2, x + 30, y + 30), 4, fill=(230, 230, 170, 255) if got else (30, 30, 42, 255), outline=(248, 248, 248, 255) if got else (120, 120, 140, 255))
        spr = big(IT[f"instrument{i}"])
        bot.alpha_composite(spr if got else tint(spr, (120, 120, 140, 255)), (x, y))
    SM.center(bot, f"{sum(s['inst'])} / 8", BW / 2, 152, B.TEXT)
    for i, (lab, kind) in enumerate([("Start", "sel"), ("Copy", "row"), ("Erase", "danger")]):
        x = 8 + i * 104; button(bot, B, (x, 198, x + 96, 232), lab, kind)
    return top, bot

def kb_screen(page):
    top = top_outside(); d = ImageDraw.Draw(top); header(top, B, L("main_menu_new_game", "New Game").upper(), TW / 2, 10)
    B.panel(d, (96, 56, TW - 96, 124), "frame"); SM.center(top, "Your name", TW / 2, 64, B.DIM)
    name = "João" if page == "acc" else "Link"; w = HD.width(name); HD.draw(top, name, TW / 2 - w / 2, 84, B.TEXT)
    d.rectangle((TW / 2 + w / 2 + 3, 101, TW / 2 + w / 2 + 10, 102), fill=(248, 248, 248, 255))
    top.alpha_composite(big(link_sprite("green")), (TW // 2 - 14, 142))
    hint(top, "A Type   B Delete   START Done", TH - 26)
    bot = BEACH.copy(); d = ImageDraw.Draw(bot); B.panel(d, (4, 4, BW - 4, BH - 4), "frame")
    tabs = [("ABC", "up"), ("abc", "low"), ("ÀÉÇ", "acc"), ("123", "num")]
    for i, (lab, key) in enumerate(tabs):
        x = 10 + i * 56; button(bot, B, (x, 10, x + 52, 34), lab, "sel" if key == page else "row")
    chars = {"up": "ABCDEFGHIJKLMNOPQRSTUVWXYZ", "low": "abcdefghijklmnopqrstuvwxyz", "acc": "ÁÀÂÃÄÉÈÊËÍÌÎÏÓÒÔÕÖÚÙÛÜÇÑáàâãäéêíóôõúüçñ", "num": "0123456789.,-'!?&+()"}[page]
    cols, kw, kh = 9, 30, 26
    for i, ch in enumerate(chars[:36]):
        r, c = divmod(i, cols); x, y = 14 + c * (kw + 3), 42 + r * (kh + 3)
        sel = (page == "up" and i == 11) or (page == "acc" and i == 3)
        B.panel(d, (x, y, x + kw, y + kh), "sel" if sel else "row"); SM.center(bot, ch, x + kw / 2, y + 7, B.TEXT)
        if sel: heart_cursor(bot, x + kw - 8, y + 2)
    y = 42 + 4 * (kh + 3) + 2
    for lab, x, w, kind in [("Space", 14, 110, "row"), ("Delete", 128, 84, "row"), ("Done", 216, 90, "sel")]:
        button(bot, B, (x, y, x + w, y + 28), lab, kind)
    return top, bot

@screen("name", "New Game · nome (ABC)", "Grade ABC como o file select do LADX, por toque ou d-pad (coração = foco do d-pad). Abas: maiúsculas, minúsculas, acentos e números.", "Fora do jogo · estilo B")
def s_name(): return kb_screen("up")
@screen("name_acc", "New Game · acentos", "Página de acentos latinos (a smallFont do HD já tem os glifos).", "Fora do jogo · estilo B")
def s_name_acc(): return kb_screen("acc")

@screen("copy", "Copy", "Origem marcada em cima ('Copy from'), fada no destino; embaixo confirma com as duas fichas lado a lado.", "Fora do jogo · estilo B")
def s_copy():
    top = top_outside(); header(top, B, "COPY", TW / 2, 10); slot_list(top, B, 2, mark=0); hint(top, "Choose the slot to copy to", TH - 26)
    bot = BEACH.copy(); d = ImageDraw.Draw(bot); B.panel(d, (8, 20, BW - 8, 170), "frame")
    SM.center(bot, "Copy this adventure to slot 3?", BW / 2, 32, B.TEXT)
    for i, (s, lab) in enumerate([(SAVES[0], "Slot 1"), (None, "Slot 3")]):
        x = 26 + i * 150; B.panel(d, (x, 54, x + 118, 140), "row")
        SM.center(bot, lab, x + 59, 58, B.DIM)
        if s:
            bot.alpha_composite(big(link_sprite(s["cloak"])), (x + 45, 76)); SM.center(bot, s["name"], x + 59, 112, B.TEXT); hearts(bot, x + 59 - 28, 126, 7, 22)
        else: SM.center(bot, "empty", x + 59, 96, B.DIM)
    SM.center(bot, ">>", BW / 2, 92, B.ACC)
    button(bot, B, (8, 186, 156, 226), "Copy", "sel"); button(bot, B, (164, 186, BW - 8, 226), "Cancel", "row")
    return top, bot

@screen("erase", "Erase", "Apagar exige SEGURAR o botão 1 s (a barra enche); soltar cancela. Evita apagar sem querer pelo toque.", "Fora do jogo · estilo B")
def s_erase():
    top = top_outside(); header(top, B, "ERASE", TW / 2, 10); slot_list(top, B, 0); hint(top, "This cannot be undone", TH - 26, (248, 140, 140, 255))
    bot = BEACH.copy(); d = ImageDraw.Draw(bot); B.panel(d, (8, 20, BW - 8, 150), "frame")
    bot.alpha_composite(big(link_sprite("green")), (BW // 2 - 14, 34)); SM.center(bot, "Erase Link's adventure?", BW / 2, 72, B.TEXT)
    SM.center(bot, "03:41 played · 3 instruments", BW / 2, 88, B.DIM)
    box = (24, 108, BW - 24, 134); B.panel(d, box, "danger"); d.rounded_rectangle((25, 109, 25 + int((box[2] - 25) * 0.6), 133), 3, fill=(200, 40, 56, 255))
    SM.center(bot, "Hold to erase", BW / 2, 113, B.TEXT)
    button(bot, B, (8, 186, BW - 8, 226), "Cancel", "sel")
    return top, bot

@screen("pause", "Pausa", "Cima: painel de pedra sobre o jogo escurecido, fada no cursor. Embaixo: os mesmos 4 botões grandes para toque + ficha rápida.", "Dentro do jogo · estilo A")
def s_pause():
    top = top_ingame(); d = ImageDraw.Draw(top); A.panel(d, (120, 34, TW - 120, 206), "frame"); header(top, A, "PAUSE", TW / 2, 40)
    opts = [L("game_menu_back_to_game", "Return to Game"), L("game_menu_settings", "Settings"), L("game_menu_save_continue", "Save & Continue"), L("game_menu_quit_to_menu", "Quit to Menu")]
    for i, o in enumerate(opts):
        y = 70 + i * 32; A.panel(d, (134, y, TW - 134, y + 26), "sel" if i == 0 else "row"); SM.center(top, o, TW / 2, y + 7, A.TEXT)
    fairy(top, 116, 76)
    bot = BOT_IN.copy(); d = ImageDraw.Draw(bot); A.panel(d, (6, 6, BW - 6, 58), "frame")
    bot.alpha_composite(link_sprite("green"), (16, 22)); SM.draw(bot, "Link", 36, 14, A.TEXT); hearts(bot, 36, 32, 7, 22)
    bot.alpha_composite(CLOCK, (180, 16)); SM.draw(bot, "03:41", 192, 13, A.TEXT)
    for i in range(8): bot.alpha_composite(IT[f"instrument{i}"] if i < 3 else tint(IT[f"instrument{i}"], (120, 120, 104, 255)), (180 + (i % 4) * 32, 30 + 0) if False else (150 + i * 20, 34))
    for i, o in enumerate(opts):
        r, c = divmod(i, 2); x, y = 6 + c * 156, 66 + r * 84
        button(bot, A, (x, y, x + 152, y + 78), o, "sel" if i == 0 else "row")
    return top, bot

DESC = {
 "settings_game_language": "Language of the menus and dialog. Applied at once.",
 "settings_game_menubricks": "Border drawn around the menus outside the game.",
 "settings_game_classicsword": "Use the Game Boy sword swing instead of the HD one.",
 "settings_game_autosave": "Save automatically when you enter a new area.",
 "settings_game_hide_achievement": "Hide the achievement popup on the top screen.",
 "settings_redux_dungeonteleport": "Fast travel between visited dungeons from the map or Manbo's song.",
 "settings_redux_vwfont": "Narrower letters that fit more text in each line.",
 "settings_camera_cameratype": "Classic: one room at a time. Modern: the camera follows Link.",
 "settings_video_game_scale": "How close the camera is. ZL / ZR change it while you play.",
 "settings_audio_music_volume": "Volume of the music.",
 "settings_controls_swapbuttons": "Swap the A and B buttons in the menus.",
}
PAGES = [
 ("game", "settings_game_header", [("settings_game_language", "English"), ("settings_game_menubricks", "LADX"), ("settings_game_classicsword", False), ("settings_game_autosave", True), ("settings_game_hide_achievement", False)]),
 ("redux", "settings_redux_header", [("settings_redux_dungeonteleport", "Map + Manbo"), ("settings_redux_vwfont", True), ("settings_redux_nohelptext", False), ("settings_redux_dialogskip", True), ("settings_redux_uncensor", False), ("settings_redux_unmissables", True)]),
 ("camera", "settings_camera_header", [("settings_camera_cameratype", "Modern"), ("settings_camera_fogdiscovery", True), ("settings_camera_smoothcamera", True), ("settings_camera_cameralock", False), ("settings_camera_persistentitems", False)]),
 ("video", "settings_video_header", [("settings_video_game_scale", "2x"), ("Heart Size", "2x"), ("Text Size", "1x"), ("HUD Background", True), ("Modern Rupees", True), ("settings_video_pixelsnap", True)]),
 ("audio", "settings_audio_header", [("settings_audio_music_volume", 70), ("settings_audio_effect_volume", 80), ("settings_audio_classic_music", False), ("settings_audio_heartbeep", True), ("settings_audio_mute_powerups", False), ("settings_audio_mute_achievement", False)]),
 ("controls", "settings_controls_header", [("settings_controls_swapbuttons", False), ("settings_controls_classicmove", False), ("settings_controls_digitalanalog", True)]),
]
def toggle(d, x, y, on, im=None):
    """Track + knob + ON/OFF word: state never depends on colour alone."""
    d.rounded_rectangle((x, y, x + 26, y + 12), 6, fill=(24, 84, 32, 255) if on else (72, 72, 64, 255), outline=(0, 0, 0, 255))
    kx = x + 15 if on else x + 2; d.rounded_rectangle((kx, y + 2, kx + 9, y + 10), 4, fill=(248, 248, 232, 255))
    if im is not None: SM.right(im, "ON" if on else "OFF", x - 4, y - 1, (40, 40, 40, 255))

def settings_page(pi):
    key, hkey, rows = PAGES[pi]
    top = top_ingame(); d = ImageDraw.Draw(top)
    k0 = rows[0][0]; A.panel(d, (40, 150, TW - 40, 222), "frame")
    HD.draw(top, L(k0, k0), 54, 158, A.TEXT); SM.draw(top, DESC.get(k0, "What this option does, in one line (EN + PT-BR)."), 54, 182, A.TEXT)
    SM.draw(top, "Live preview behind this box", 54, 200, A.DIM)
    bot = BOT_IN.copy(); d = ImageDraw.Draw(bot); A.panel(d, (4, 4, BW - 4, BH - 4), "frame")
    header(bot, A, L(hkey, key).upper(), BW / 2, 10)
    for i in range(len(PAGES)):
        x = BW / 2 - len(PAGES) * 5 + i * 10; d.rectangle((x, 30, x + 5, 33), fill=(40, 40, 40, 255) if i == pi else (139, 139, 119, 255))
    for i, (k, v) in enumerate(rows):
        y = 38 + i * 27; A.panel(d, (12, y, BW - 12, y + 25), "sel" if i == 0 else "row")
        SM.draw(bot, L(k, k), 24, y + 5, A.TEXT)
        if isinstance(v, bool): toggle(d, BW - 48, y + 6, v, bot)
        elif isinstance(v, int):
            d.rounded_rectangle((BW - 120, y + 8, BW - 24, y + 13), 2, fill=(236, 236, 214, 255), outline=(0, 0, 0, 255))
            d.rounded_rectangle((BW - 120, y + 8, BW - 120 + int(96 * v / 100), y + 13), 2, fill=(206, 0, 41, 255))
            SM.right(bot, str(v), BW - 128, y + 5, A.TEXT)
        else:
            SM.right(bot, f"< {v} >", BW - 22, y + 5, A.TEXT)
        if i == 0: heart_cursor(bot, 6, y + 7)
    for i, lab in enumerate(["< " + L(PAGES[pi - 1][1], "").split()[0] if pi else "", "Back", (L(PAGES[pi + 1][1], "").split()[0] + " >") if pi + 1 < len(PAGES) else ""]):
        if lab: x = 12 + i * 100; button(bot, A, (x, BH - 36, x + 96, BH - 8), lab, "row")
    return top, bot
for _i, (_k, _h, _r) in enumerate(PAGES):
    screen(f"settings_{_k}", f"Settings · {L(_h, _k)}", "Lista embaixo (toque/d-pad, coração no foco). Cima: jogo escurecido + nome e descrição da opção focada; zoom/HUD/rúpias mostram o efeito ao vivo atrás." if _i == 0 else "Mesma estrutura; pontos = páginas, ‹ › trocam de página (L/R também).", "Dentro do jogo · estilo A")(lambda _i=_i: settings_page(_i))

@screen("quit", "Quit to Menu", "Confirmação: cima explica, embaixo três escolhas grandes.", "Dentro do jogo · estilo A")
def s_quit():
    top = top_ingame(); d = ImageDraw.Draw(top); A.panel(d, (90, 70, TW - 90, 160), "frame")
    HD.center(top, L("game_menu_quit_to_menu", "Quit to Menu") + "?", TW / 2, 84, A.TEXT); SM.center(top, "Progress since your last save will be lost.", TW / 2, 112, A.TEXT)
    top.alpha_composite(SAVEI, (TW // 2 - 7, 132))
    bot = BOT_IN.copy()
    for i, (lab, kind) in enumerate([("Save & Quit", "sel"), ("Quit without saving", "danger"), ("Cancel", "row")]):
        button(bot, A, (16, 24 + i * 66, BW - 16, 80 + i * 66), lab, kind)
    return top, bot

@screen("gameover", "Game Over", "Arte GAME OVER do HD grande em cima; Continue / Save & Quit / Quit embaixo, fada no cursor.", "Dentro do jogo · estilo A")
def s_gameover():
    top = top_ingame(200); go = big(GAMEOVER, 3); top.alpha_composite(go, (TW // 2 - go.width // 2, 70))
    bot = darken(BOT_IN.copy(), 90)
    for i, (lab, kind) in enumerate([(L("gameover_continue", "Continue"), "sel"), ("Save & Quit", "row"), (L("gameover_quit", "Quit"), "row")]):
        button(bot, A, (40, 30 + i * 62, BW - 40, 80 + i * 62), lab, kind)
    fairy(bot, 22, 48)
    return top, bot

def compose(top, bot, k=2):
    im = Image.new("RGBA", (TW, TH + BH), (0, 0, 0, 255)); im.alpha_composite(top, (0, 0)); im.alpha_composite(bot, ((TW - BW) // 2, TH))
    return im.resize((TW * k, (TH + BH) * k), Image.NEAREST)

index = []
for name, title, note, group, fn in SCREENS:
    compose(*fn()).save(f"{OUT}/{name}.png"); index.append(dict(name=name, title=title, note=note, group=group))
json.dump(index, open(f"{OUT}/index.json", "w"), ensure_ascii=False, indent=1)
print("ok", len(index), "screens ->", OUT)
