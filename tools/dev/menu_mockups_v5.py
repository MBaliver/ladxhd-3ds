#!/usr/bin/env python3
"""Beta 0.9 menus, v5 sample: parchment kit (colours, boxes and ornaments in the style of the user's
reference, drawn from scratch; no book). Reuses the v4 pixel kit (shape, text, fonts, HD assets).
usage: menu_mockups_v5.py <HD game dir> <fonts dir> <captures dir> <out dir>
"""
import os, sys, json, random
HERE = os.path.dirname(os.path.abspath(__file__))
_src = open(os.path.join(HERE, "menu_mockups_v4.py")).read()
exec(_src.split("\nSCREENS.clear()")[0])
from PIL import Image, ImageDraw
SCREENS.clear()
def top_dim(name="inv_armed", a=120):
    return darken(Image.open(f"{CAP}/{name}.png").convert("RGBA").crop((0, 0, TW, TH)), a)

# ------------------------------------------------------------------ palette
PAGE   = (238, 222, 188, 255)   # parchment
ROW    = (222, 196, 158, 255)   # recessed strip
ROW_HI = (232, 210, 174, 255)
SEL    = (248, 238, 214, 255)   # selected strip
ORN    = (206, 176, 138, 255)   # ornaments (decorative only, never text)
EDGE   = (176, 132, 100, 255)
DEEP   = (128, 84, 60, 255)
DARK    = (58, 34, 28, 255)      # outer outline, separates panels from art
TXT    = (84, 44, 32, 255)      # text 7.1:1 on ROW, 9:1 on PAGE
TXT2   = (124, 80, 56, 255)     # secondary, only on PAGE/SEL (5.2:1)
ACC = {"red": ((176, 56, 40, 255), (210, 96, 72, 255), (120, 32, 24, 255)),
       "blue": ((48, 96, 160, 255), (92, 140, 200, 255), (28, 56, 104, 255)),
       "green": ((60, 116, 44, 255), (104, 160, 76, 255), (36, 72, 28, 255)),
       "purple": ((120, 48, 136, 255), (164, 92, 180, 255), (76, 28, 88, 255))}
BG_IN = (40, 34, 32, 255)
FRAME, FRAME_HI = (184, 112, 56, 255), (220, 150, 84, 255)   # warm frame (second reference)
KNOB, KNOB_HI = (232, 176, 72, 255), (252, 222, 150, 255)
TRACK_ON, TRACK_OFF = (60, 116, 44, 255), (92, 66, 52, 255)

rnd = random.Random(7)
def crackle(im, box, col=(0, 0, 0, 14), n=None):
    """Faint paper crackle: a few broken 1 px polylines inside box."""
    x0, y0, x1, y1 = box; ov = Image.new("RGBA", im.size); d = ImageDraw.Draw(ov)
    for _ in range(n or max(2, (x1 - x0) * (y1 - y0) // 2600)):
        x, y = rnd.randint(x0 + 6, x1 - 6), rnd.randint(y0 + 6, y1 - 6)
        for _ in range(rnd.randint(2, 4)):
            nx = min(x1 - 4, max(x0 + 4, x + rnd.randint(-8, 8))); ny = min(y1 - 4, max(y0 + 4, y + rnd.randint(-6, 6)))
            d.line((x, y, nx, ny), fill=col); x, y = nx, ny
    im.alpha_composite(ov)

def corner_dots(im, box, col=ORN, inset=4):
    d = ImageDraw.Draw(im); x0, y0, x1, y1 = box
    for cx, cy, sx, sy in ((x0 + inset, y0 + inset, 1, 1), (x1 - inset, y0 + inset, -1, 1), (x0 + inset, y1 - inset, 1, -1), (x1 - inset, y1 - inset, -1, -1)):
        d.rectangle((min(cx, cx + 2 * sx), min(cy, cy + 2 * sy), max(cx, cx + 2 * sx), max(cy, cy + 2 * sy)), fill=col)
        for k in range(5, 14, 3): d.point((cx + k * sx, cy), fill=col); d.point((cx, cy + k * sy), fill=col)

def parchment(im, box, fill=PAGE, outline=True, deco=True, frame=True, corners=True):
    """Main box: dark outline, 3 px warm frame with a lit top edge, dark inner line, then the parchment
    with crackle and corner brackets."""
    x0, y0, x1, y1 = box
    if frame:
        shape(im, box, 5, FRAME, outline=DARK, hl=FRAME_HI, sh=DEEP)
        ImageDraw.Draw(im).line((x0 + 5, y0 + 2, x1 - 5, y0 + 2), fill=FRAME_HI)
        box = (x0 + 3, y0 + 3, x1 - 3, y1 - 3); x0, y0, x1, y1 = box
        shape(im, box, 3, fill, outline=DEEP, hl=(252, 244, 222, 255), sh=EDGE)
    else:
        shape(im, box, 4, fill, outline=DARK if outline else fill, hl=(252, 244, 222, 255), sh=EDGE)
    if deco:
        crackle(im, (x0, y0, x1, y1))
        if corners: corner_dots(im, box)

def inset(im, box, fill=ROW, lit=False):
    """Recessed cell: dark top/left inner line, light bottom/right (inverse bevel)."""
    x0, y0, x1, y1 = [int(v) for v in box]
    shape(im, box, 2, SEL if lit else fill, outline=EDGE)
    d = ImageDraw.Draw(im)
    d.line((x0 + 2, y0 + 1, x1 - 2, y0 + 1), fill=EDGE if not lit else ORN); d.line((x0 + 1, y0 + 2, x0 + 1, y1 - 2), fill=EDGE if not lit else ORN)
    d.line((x0 + 2, y1 - 1, x1 - 2, y1 - 1), fill=(252, 244, 222, 255))

def folder_tabs(im, x0, x1, y, items, active, h=24):
    """Folder tabs with full-colour icons (second reference); the active one is taller and joins the panel."""
    n = len(items); w = (x1 - x0 - 2 * (n - 1)) / n
    for k, ic in enumerate(items):
        tx = int(x0 + k * (w + 2)); on = k == active; ty = y if on else y + 4
        shape(im, (tx, ty, int(tx + w), y + h + 4), 4, PAGE if on else ROW, outline=DARK, hl=(252, 244, 222, 255) if on else ROW_HI)
        if not on: ImageDraw.Draw(im).line((tx + 1, y + h + 3, int(tx + w) - 1, y + h + 3), fill=DEEP)
        icn = ic
        im.alpha_composite(icn, (int(tx + w / 2 - icn.width / 2), int(ty + (y + h - ty) / 2 + 2 - icn.height / 2)))

def knob_toggle(im, x, cy, on):
    """Dark track + gold knob; ON/OFF written next to it (not colour-only)."""
    shape(im, (x, cy - 6, x + 27, cy + 6), 5, TRACK_ON if on else TRACK_OFF, outline=DARK)
    kx = x + 14 if on else x + 1
    shape(im, (kx, cy - 6, kx + 12, cy + 6), 5, KNOB, outline=DARK, hl=KNOB_HI, sh=FRAME)
    text(im, "ON" if on else "OFF", x - 5, 0, TXT, align="r", vcenter=cy)

def strip(im, box, sel=False, notch=True):
    """List row: recessed strip with 1 px notches at mid-height on both ends (reference 'tabs')."""
    x0, y0, x1, y1 = [int(v) for v in box]
    shape(im, box, 3, SEL if sel else ROW, outline=EDGE if sel else ROW, hl=(255, 250, 236, 255) if sel else ROW_HI, sh=EDGE if not sel else None)
    if notch:
        d = ImageDraw.Draw(im); my = (y0 + y1) // 2; bg = im.getpixel((x0 - 2, my)) if x0 >= 2 else PAGE
        for x, dx in ((x0, 1), (x1, -1)): d.rectangle((min(x, x + dx), my - 2, max(x, x + dx), my + 2), fill=bg)

def diamond_px(im, cx, cy, r, col, outline=None):
    d = ImageDraw.Draw(im); pts = [(cx, cy - r), (cx + r, cy), (cx, cy + r), (cx - r, cy)]
    d.polygon(pts, fill=col, outline=outline)

def meander(im, x0, x1, y, col=ORN):
    """Greek-key band, 7 px tall, 8 px period (the reference's maze border, simplified)."""
    d = ImageDraw.Draw(im)
    for x in range(int(x0), int(x1) - 7, 8):
        d.line((x, y + 6, x, y, x + 6, y, x + 6, y + 4, x + 2, y + 4, x + 2, y + 2, x + 4, y + 2), fill=col)
        d.line((x, y + 6, x + 7, y + 6), fill=col)

def bunting(im, x0, x1, y, col=ORN):
    d = ImageDraw.Draw(im)
    for x in range(int(x0), int(x1) - 7, 9): d.polygon([(x, y), (x + 8, y), (x + 4, y + 4)], fill=col)

def banner(im, t, cx, y, font=None, col=TXT):
    """Title plate with ribbon tails: ROW plate, EDGE inner rim, notched DEEP tails on both sides."""
    font = font or HD; w = font.width(t); x0, x1 = int(cx - w / 2 - 12), int(cx + w / 2 + 11); h = 19
    d = ImageDraw.Draw(im)
    for side in (-1, 1):
        tx = x0 - 14 if side < 0 else x1 + 1
        d.polygon([(tx + (0 if side < 0 else 13), y + 4), (tx + (13 if side < 0 else 0), y + 4), (tx + (13 if side < 0 else 0), y + h), (tx + (0 if side < 0 else 13), y + h), (tx + (5 if side < 0 else 8), y + 4 + (h - 4) // 2)], fill=EDGE, outline=DARK)
    shape(im, (x0, y, x1, y + h), 2, ROW, outline=DARK, hl=ROW_HI, sh=EDGE)
    d.rectangle((x0 + 3, y + 3, x1 - 3, y + h - 3), outline=ORN)
    text(im, t, cx, 0, col, font, "c", vcenter=y + h / 2 + 0.5)

def chip(im, box, label="", acc="green", icon=None, g=None, focus=False):
    """Interactive control: accent chip, light top row, 2 px darker base (pressable), white label."""
    x0, y0, x1, y1 = [int(v) for v in box]; fill, hi, lo = ACC[acc]
    shape(im, box, 3, fill, outline=DARK, hl=hi, ring=DARK if focus else None)
    ImageDraw.Draw(im).rectangle((x0 + 2, y1 - 2, x1 - 2, y1 - 1), fill=lo)
    parts = (14 if g else 0) + (icon.width + (4 if label else 0) if icon is not None else 0) + (SM.width(label) if label else 0)
    x = (x0 + x1) / 2 - parts / 2; cy = (y0 + y1) / 2 - 1
    if g: x = glyph(im, g, int(x), int(cy))
    if icon is not None: im.alpha_composite(icon, (int(x), int(cy - icon.height / 2))); x += icon.width + 4
    if label: text(im, label, x, 0, WHITE, vcenter=cy)

# ================================================================ v5.1: critic pass (system rules)
# Rules: one action bar inside the parchment (y 206..232, Back fixed at (12,208)); primary 104x28 with (A),
# no focus ring; secondary 56x24 with its button glyph; tertiary 56x24 outline-only. One cursor rule:
# fairy left of the item on main menus, green bar inside the left of the lit row/key in lists (no heart: the user rejected it), selected row = DARK outline.
# Colour semantics: green = selection/primary/ON, red = destructive only, gold = active slot & complete,
# DEEP = counters. Everything 1x except Link's portrait (documented exception). Min 6 px to inner border.
BAR_Y = 199          # secondary/tertiary y 199..222, primary 197..224: 6 px clear of the inner border (231)
INNER_L, INNER_R = 7, BW - 8
def portrait(im, x, y, cloak="green", empty=False):
    shape(im, (x, y, x + 35, y + 35), 3, ROW, outline=EDGE, hl=ROW_HI)
    sp = link2(cloak) if not empty else tint(link2("green", False), ORN)
    im.alpha_composite(sp, (x + 18 - sp.width // 2, y + 2))

def pips(im, x, cy, n, val, r=3):
    """Slider as pips: one per 10 %, filled DEEP (a value, not a selection), empty PAGE with DEEP ring."""
    step = 2 * r + 4
    for k in range(n):
        cx = x + k * step + r; on = k < val
        ImageDraw.Draw(im).ellipse((cx - r, cy - r, cx + r, cy + r), fill=DEEP if on else PAGE, outline=DARK if on else DEEP)

def ink_text(im, t, cx, cy, col, font=None, outline=None):
    """Centre a string on (cx, cy) by its real ink box (not the advance width, which carries the
    trailing letter spacing and pushed single letters half a pixel off)."""
    font = font or SM; w = font.width(t) + 8
    tmp = Image.new("RGBA", (w + 8, 40)); text(tmp, t, 4, 0, col, font, outline=outline, vcenter=20)
    bb = tmp.getbbox()
    if not bb: return
    gl = tmp.crop(bb); im.alpha_composite(gl, (int(round(cx - gl.width / 2)), int(round(cy - gl.height / 2))))

# 11x11 button disc, drawn by hand so its left and right halves mirror exactly
_DISC = ["..xxxxxxx..", ".xxxxxxxxx.", "xxxxxxxxxxx", "xxxxxxxxxxx", "xxxxxxxxxxx", "xxxxxxxxxxx",
         "xxxxxxxxxxx", "xxxxxxxxxxx", "xxxxxxxxxxx", ".xxxxxxxxx.", "..xxxxxxx.."]
def _disc(im, x, y, fill, outline, grow=0):
    n = 11 + 2 * grow; d = ImageDraw.Draw(im)
    rows = _DISC if not grow else ["." * 3 + "x" * 7 + "." * 3, ".." + "x" * 9 + "..", "." + "x" * 11 + "."] + ["x" * 13] * 7 + ["." + "x" * 11 + ".", ".." + "x" * 9 + "..", "." * 3 + "x" * 7 + "." * 3]
    for j, row in enumerate(rows):
        for i, c in enumerate(row):
            if c != "x": continue
            edge = (i == 0 or row[i - 1] != "x" or i == len(row) - 1 or row[i + 1] != "x" or j == 0 or j == len(rows) - 1
                    or rows[j - 1][i] != "x" or rows[j + 1][i] != "x")
            d.point((x + i, y + j), fill=outline if edge else fill)
def glyph_btn(im, ch, x, cy, fill=INK, ring=None):
    if ring: _disc(im, x - 1, cy - 6, ring, ring, grow=1)
    _disc(im, x, cy - 5, fill, INK)
    ink_text(im, ch, x + 5, cy, WHITE if fill != WHITE else INK)
    return x + 14

PILL, PILL_HI = (92, 66, 52, 255), (120, 90, 72, 255)
def tertiary_w(label): return max(48, 14 + SM.width(label) + 12)
def action(im, box, label, level, acc="green", icon=None, g=None, hold=None):
    x0, y0, x1, y1 = [int(v) for v in box]
    if level == "primary":
        fill, hi, lo = ACC[acc]
        shape(im, box, 4, fill, outline=DARK, hl=hi)
        d = ImageDraw.Draw(im); d.rectangle((x0 + 2, y1 - 3, x1 - 2, y1 - 1), fill=lo); d.line((x0 + 4, y0 + 2, x1 - 4, y0 + 2), fill=hi)
        w = 14 + HD.width(label); x = (x0 + x1) / 2 - w / 2; cy = (y0 + y1) / 2 - 1
        x = glyph_btn(im, g or "A", int(x), int(cy), fill=WHITE); text(im, label, x, 0, WHITE, HD, outline=lo, vcenter=cy)
    elif level == "secondary":
        shape(im, box, 3, SEL, outline=DARK, hl=(255, 250, 236, 255))
        d = ImageDraw.Draw(im); d.rectangle((x0 + 2, y1 - 2, x1 - 2, y1 - 1), fill=EDGE)
        if hold: d.rectangle((x0 + 2, y1 - 2, x0 + 2 + int((x1 - x0 - 4) * hold), y1 - 1), fill=ACC["red"][0])
        ic = tint(icon, ACC[acc][0]) if icon is not None else None
        w = 14 + (ic.width + 3 if ic is not None else 0) + SM.width(label); x = (x0 + x1) / 2 - w / 2; cy = (y0 + y1) / 2 - 1
        x = glyph_btn(im, g, int(x), int(cy), ring=ACC["red"][0] if hold is not None else None)   # red ring = hold to confirm
        if ic is not None: im.alpha_composite(ic, (int(x), int(cy - ic.height / 2))); x += ic.width + 3
        text(im, label, x, 0, TXT, vcenter=cy)
    else:
        shape(im, box, min(6, (y1 - y0) // 2), PILL, outline=DARK, hl=PILL_HI)
        w = 14 + SM.width(label); x = (x0 + x1) / 2 - w / 2; cy = (y0 + y1) / 2
        x = glyph_btn(im, g or "B", int(x), int(cy), fill=WHITE); text(im, label, x, 0, PAGE, vcenter=cy)

def action_bar(im, back="Back", secondary=(), primary=None):
    """The one action bar: Back pill | secondaries (destructive first) | primary on the right.
    Budget: 13 + 48 + 6 + 66 + 6 + 66 + 6 + 96 + 13 = 320."""
    x = 13
    if back: w = tertiary_w(back); action(im, (x, BAR_Y, x + w - 1, BAR_Y + 23), back, "tertiary"); x += w + 6
    n = len(secondary)
    if n:
        sw = min(66, int((BW - 13 - 96 - 6 - x - 6 * (n - 1)) / n))      # shrink to fit a wider Back label
        for sec in secondary: action(im, (x, BAR_Y, x + sw - 1, BAR_Y + 23), level="secondary", **sec); x += sw + 6
    if primary: action(im, (BW - 13 - 96, BAR_Y - 2, BW - 14, BAR_Y + 25), primary, "primary")

def tag(im, t, x_right, cy, kind="count"):
    fill, col = ((232, 176, 72, 255), DARK) if kind == "done" else (DEEP, PAGE)
    w = SM.width(t) + 10; x0 = int(x_right - w)
    shape(im, (x0, cy - 6, x_right, cy + 6), 3, fill, outline=DARK)
    text(im, t, x0 + w / 2 + 0.5, 0, col, align="c", vcenter=cy)

def cells(im, x, y, inst):
    for k in range(8):
        cx = x + k * 24; got = inst[k]
        inset(im, (cx, y, cx + 19, y + 19), lit=got)
        spr = IT[f"instrument{k}"]; im.alpha_composite(spr if got else tint(spr, DEEP), (cx + 10 - spr.width // 2, y + 10 - spr.height // 2))

def save_card(im, x, y, w, s):
    portrait(im, x, y, s["cloak"])
    text(im, s["name"], x + 44, 0, TXT, vcenter=y + 6)
    hearts(im, x + 44, y + 14, min(7, s["maxh"]), min(28, s["hp"]))
    if s["maxh"] > 7: hearts(im, x + 44, y + 23, s["maxh"] - 7, max(0, s["hp"] - 28))
    for k, (ic, val) in enumerate([(CLOCK, s["time"]), (SKULL, str(s["deaths"])), (RUBY, str(s["rupees"])), (SHELL, str(s["shells"]))]):
        cx = x + w - 112 + (k % 2) * 58; cy = y + 8 + (k // 2) * 20
        im.alpha_composite(ic, (cx, cy - ic.height // 2)); text(im, val, cx + 13, 0, TXT, vcenter=cy)

def instruments_block(im, x0, x1, y, s):
    n = sum(s["inst"]); text(im, "Instruments of the Sirens", x0, 0, TXT2, vcenter=y)
    tag(im, f"{n} / 8", x1, y, "done" if n == 8 else "count")
    cells(im, x0, y + 10, s["inst"])

def pin_icon():
    im = Image.new("RGBA", (9, 12)); d = ImageDraw.Draw(im)
    d.ellipse((0, 0, 8, 8), fill=DEEP, outline=DARK); d.polygon([(2, 7), (6, 7), (4, 11)], fill=DARK); d.point((4, 4), fill=PAGE)
    return im
PIN = pin_icon()
def place_line(im, x0, x1, y, place, when):
    im.alpha_composite(PIN, (x0, y - 6)); text(im, place, x0 + 14, 0, TXT, vcenter=y)
    text(im, when, x1, 0, TXT2, align="r", vcenter=y)

def nbadge(im, n, cx, cy, on):
    diamond_px(im, cx, cy, 8, KNOB if on else ORN, outline=DARK if on else EDGE)
    ink_text(im, str(n), cx + 0.5, cy, DARK if on else TXT)

def sel_mark(im, box):
    """List/grid selection (the heart is gone): a 3 px green bar inside the left edge of the lit row/key."""
    x0, y0, x1, y1 = [int(v) for v in box]
    ImageDraw.Draw(im).rectangle((x0 + 2, y0 + 3, x0 + 4, y1 - 3), fill=ACC["green"][0])
def strip_sel(im, box, sel):
    strip(im, box, sel=False) if not sel else shape(im, box, 3, SEL, outline=DARK, hl=(255, 250, 236, 255))
def open_tab(im, x0, x1, y):
    d = ImageDraw.Draw(im); d.rectangle((x0 + 1, y, x1 - 1, y + 4), fill=PAGE)
    d.line((x0, y, x0, y + 4), fill=DARK); d.line((x1, y, x1, y + 4), fill=DARK)
    d.line((x0 - 3, y + 4, x0, y + 4), fill=DEEP); d.line((x1, y + 4, x1 + 3, y + 4), fill=DEEP)
def tabs_row(im, labels_or_icons, active, x0=22, x1=BW - 23, shoulder=True):
    n = len(labels_or_icons); w = (x1 - x0 - 2 * (n - 1)) / n
    for k, it in enumerate(labels_or_icons):
        x = int(x0 + k * (w + 2)); on = k == active; ty = 2 if on else 6
        shape(im, (x, ty, int(x + w), 32), 4, PAGE if on else ROW, outline=DARK, hl=(252, 244, 222, 255) if on else ROW_HI)
        if not on: ImageDraw.Draw(im).line((x + 1, 31, int(x + w) - 1, 31), fill=DEEP)
        if isinstance(it, str): text(im, it, x + w / 2, 0, TXT, align="c", vcenter=ty + 14)
        else: im.alpha_composite(it, (int(x + w / 2 - it.width / 2), int(ty + 14 - it.height / 2)))
    if shoulder: glyph_btn(im, "L", 6, 17, fill=WHITE); glyph_btn(im, "R", BW - 17, 17, fill=WHITE)
    return x0 + active * (w + 2), w

def top_game(name="dungeon"):
    """In-game top behind a menu: the whole frame (scene and HUD) dimmed evenly, nothing outside the panel bright."""
    return top_dim(name, a=170)

G5 = "v5.2 · telas complementares + segunda crítica"
RULES = ("Regras v5.2. Cima = informação densa e destaque visual; baixo = escolha e ação, quieto. "
         "Nada aparece nas duas telas.")

# ---------------------------------------------------------------- Player Select
@screen("select", "Player Select", "Os papéis se inverteram. Em cima fica só a informação do save focado: ficha, espada/escudo, itens-chave, instrumentos, lugar e último save. Embaixo, só a escolha: três faixas grandes (296×44) com selo, sprite 1× e nome, a fada no foco, e a barra Ⓑ Back · Ⓨ Erase (anel vermelho = segurar) · Ⓧ Copy · Ⓐ START. Nada se repete entre as telas.", G5)
def v_select():
    s = SAVES[0]
    top = scene_top(40); P = (12, 8, TW - 13, TH - 7); parchment(top, P)
    banner(top, "PLAYER SELECT", TW / 2, 16); meander(top, 40, 360, 42)
    save_card(top, 40, 56, 320, s)
    text(top, "Equipment", 40, 0, TXT2, vcenter=104)
    for k, n in enumerate(["sword2" if s["sword2"] else "sword1", "mirror shield" if s["mirror"] else "shield", "feather", "pegasusBoots", "ocarina"]):
        x = 40 + k * 24; inset(top, (x, 112, x + 19, 131), lit=True); spr = IT[n]; top.alpha_composite(spr, (x + 10 - spr.width // 2, 122 - spr.height // 2))
    instruments_block(top, 168, 360, 104, s)
    meander(top, 40, 360, 146)
    place_line(top, 40, 360, 166, "Mabe Village", "Saved 12 min ago")
    text(top, "Slot 1 of 3", 360, 0, TXT2, align="r", vcenter=186)
    bot = Image.new("RGBA", (BW, BH), BG_IN); B = (4, 4, BW - 5, BH - 5); parchment(bot, B, corners=False)
    for i, sv in enumerate(SAVES):
        y = 13 + i * 52; sel = i == 0
        strip_sel(bot, (20, y, BW - 21, y + 43), sel)
        nbadge(bot, i + 1, 40, y + 22, sel)
        sp = link_sprite(sv["cloak"]) if sv else tint(link_sprite("green", False), DEEP)
        bot.alpha_composite(sp, (58, y + 22 - sp.height // 2))
        text(bot, sv["name"] if sv else L("main_menu_new_game", "New Game"), 80, 0, TXT, HD if sv else SM, vcenter=y + 22)
        if sv: hearts(bot, BW - 30 - 7 * 9, y + 18, min(7, sv["maxh"]), min(28, sv["hp"]))
        if sel: bot.alpha_composite(FAIRY, (10, y + 22 - FAIRY.height // 2))
    action_bar(bot, "Back", [dict(label="Erase", acc="red", g="Y", icon=ICON["trashIcon"], hold=0), dict(label="Copy", acc="blue", g="X", icon=ICON["copyIcon"])], "START")
    return top, bot

# ---------------------------------------------------------------- Name entry (stress test: dense touch grid)
@screen("name", "New Game · nome (teste de estresse)", "A grade densa de toque usa o kit. Em cima, a informação: as casas do nome com o cursor, o retrato, o contador e onde o nome aparece no jogo. Embaixo só tem teclas: abas de pasta ABC/abc/ÀÉÇ/123, teclas de 30×32 px e a barra Ⓑ Cancel · Ⓨ Delete · Ⓧ Space · Ⓐ DONE.", G5)
def v_name():
    top = scene_top(40); P = (12, 8, TW - 13, TH - 7); parchment(top, P)
    banner(top, L("main_menu_new_game", "New Game").upper(), TW / 2, 16); meander(top, 40, 360, 42)
    text(top, "What is your name?", TW / 2, 0, TXT2, align="c", vcenter=58)
    name = "Link"
    for k in range(10):
        x = int(TW / 2 - 5 * 26 + k * 26)
        inset(top, (x, 68, x + 21, 93), lit=k < len(name))
        if k < len(name): ink_text(top, name[k], x + 11, 80, TXT, HD)
        if k == len(name): ImageDraw.Draw(top).rectangle((x + 4, 88, x + 17, 89), fill=ACC["green"][0])
    portrait(top, 40, 108); text(top, f"{len(name)} / 10 letters", 84, 0, TXT, vcenter=116)
    text(top, "Marin and the islanders will call you this.", 84, 0, TXT2, vcenter=132)
    meander(top, 40, 360, 154)
    text(top, "Tip: the name ZELDA plays a different song.", 40, 0, TXT2, vcenter=172)
    text(top, "Hold Ⓑ to clear", 360, 0, TXT2, align="r", vcenter=188) if False else text(top, "Hold B to clear", 360, 0, TXT2, align="r", vcenter=188)
    bot = Image.new("RGBA", (BW, BH), BG_IN)
    tx, tw = tabs_row(bot, ["ABC", "abc", "ÀÉÇ", "123"], 0, 22, BW - 23, shoulder=True)
    B = (4, 28, BW - 5, BH - 5); parchment(bot, B, corners=False); open_tab(bot, int(tx), int(tx + tw), 28)
    chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ.,-'!?&"
    cols, kw, kh, gx, gy = 9, 30, 32, 2, 4
    x0 = (BW - (cols * kw + (cols - 1) * gx)) // 2
    for i, ch in enumerate(chars[:36]):
        r, c = divmod(i, cols); x, y = x0 + c * (kw + gx), 38 + r * (kh + gy)
        sel = i == 11
        if sel: shape(bot, (x, y, x + kw - 1, y + kh - 1), 3, SEL, outline=DARK, hl=(255, 250, 236, 255))
        else:
            shape(bot, (x, y, x + kw - 1, y + kh - 1), 3, ROW, outline=EDGE, hl=ROW_HI); ImageDraw.Draw(bot).line((x + 2, y + kh - 2, x + kw - 3, y + kh - 2), fill=EDGE)
        ink_text(bot, ch, x + kw / 2, y + kh / 2 - 1, TXT, HD if ch.isalpha() else SM)
        if sel: ImageDraw.Draw(bot).rectangle((x + 4, y + kh - 5, x + kw - 5, y + kh - 4), fill=ACC["green"][0])
    action_bar(bot, "Cancel", [dict(label="Delete", g="Y"), dict(label="Space", g="X")], "DONE")
    return top, bot

# ---------------------------------------------------------------- Pause
def quit_icon(col):
    im = Image.new("RGBA", (12, 12)); d = ImageDraw.Draw(im)
    d.rectangle((0, 0, 6, 11), outline=col); d.line((4, 6, 11, 6), fill=col); d.line((9, 4, 11, 6, 9, 8), fill=col)
    return im

@screen("pause", "Pausa", "Em cima, o quadro do jogo inteiro (cena e HUD) é escurecido por igual, sem nada claro fora do painel. A ficha, os instrumentos e o lugar ficam no pergaminho. Embaixo, sobre o fundo liso, há 4 escolhas com a fada (a pausa é o menu raiz do jogo). 'Quit without Saving' é a única vermelha e pede confirmação. Ⓑ Resume é a pílula escura no canto fixo.", G5)
def v_pause():
    top = top_game(); P = (40, 30, 360, 204); parchment(top, P)
    banner(top, "LINK", TW / 2, 38); meander(top, 56, 344, 64)
    save_card(top, 56, 76, 288, SAVES[0])
    instruments_block(top, 56, 344, 126, SAVES[0])
    place_line(top, 56, 344, 180, "Tail Cave", "Saved 12 min ago")
    bot = Image.new("RGBA", (BW, BH), BG_IN); B = (4, 4, BW - 5, BH - 5); parchment(bot, B, corners=False)
    RED_T = (140, 36, 28, 255)
    opts = [(L("game_menu_settings", "Settings"), tint(ICON["gearIcon"], DEEP), TXT), ("Save & Continue", tint(SAVEI, DEEP), TXT),
            ("Save & Quit", tint(SAVEI, DEEP), TXT), ("Quit without Saving", quit_icon(RED_T), RED_T)]
    for k, (o, ic, col) in enumerate(opts):
        y = 14 + k * 44; sel = k == 0
        strip_sel(bot, (28, y, BW - 21, y + 35), sel)
        bot.alpha_composite(ic, (40, y + 18 - ic.height // 2)); text(bot, o, 62, 0, col, vcenter=y + 18)
        if sel: bot.alpha_composite(FAIRY, (12, y + 18 - FAIRY.height // 2))
    action_bar(bot, "Resume")
    return top, bot

# ---------------------------------------------------------------- Settings
SET_PAGES = ["game", "redux", "camera", "video", "audio", "controls"]
@screen("settings_audio", "Settings · Audio", "Em cima, tudo sobre a opção focada: a página, o nome, o ícone 1×, a descrição, o que está tocando, o padrão e o passo, e quando a mudança vale. Embaixo, só as abas com Ⓛ Ⓡ e as 6 linhas (sem título repetido: a aba já diz a página). Os valores se alinham à direita, e os pips em marrom são valor, não seleção. Barra: Ⓑ Cancel · Ⓐ SAVE.", G5)
def v_settings():
    pi = [p[0] for p in PAGES].index("audio"); key, hkey, rows = PAGES[pi]
    top = top_game(); P = (40, 30, 360, 204); parchment(top, P)
    k0, v0 = rows[0]
    text(top, L(hkey, key).replace(" Settings", ""), TW / 2, 0, TXT2, align="c", vcenter=42)
    banner(top, L(k0, k0), TW / 2, 50); meander(top, 56, 344, 76)
    inset(top, (56, 88, 75, 107), lit=True); ic = IT["ocarina"]; top.alpha_composite(ic, (66 - ic.width // 2, 98 - ic.height // 2))
    desc = DESC.get(k0, "Volume of the music.")
    text(top, desc, 84, 0, TXT, vcenter=94)
    text(top, "Music, fanfares and the jingles of the shop.", 84, 0, TXT2, vcenter=108)
    meander(top, 56, 344, 124)
    for k, (a, b) in enumerate([("Now playing", "Tail Cave"), ("Default", "80"), ("Step", "10 %")]):
        y = 140 + k * 16; text(top, a, 56, 0, TXT2, vcenter=y); text(top, b, 344, 0, TXT, align="r", vcenter=y)
    text(top, "Changes are heard at once; SAVE keeps them.", TW / 2, 0, TXT2, align="c", vcenter=190)
    bot = Image.new("RGBA", (BW, BH), BG_IN)
    icons = [(tint(PAGE_ICON[pk], DEEP) if pk == "game" else PAGE_ICON[pk]) for pk in SET_PAGES]
    tx, tw = tabs_row(bot, icons, pi)
    B = (4, 28, BW - 5, BH - 5); parchment(bot, B, corners=False); open_tab(bot, int(tx), int(tx + tw), 28)
    d = ImageDraw.Draw(bot); VR = 294
    for i, (k, v) in enumerate(rows[:6]):
        y = 38 + i * 26; sel = i == 0; cy = y + 12
        strip_sel(bot, (28, y, BW - 18, y + 23), sel)
        text(bot, L(k, k), 38, 0, TXT, vcenter=cy)
        if isinstance(v, bool):
            knob_toggle(bot, VR - 27, cy, v)
        elif isinstance(v, int):
            px = VR - 20 - 100; pips(bot, px, cy, 10, round(v / 10))
            text(bot, str(v), VR, 0, TXT, align="r", vcenter=cy)
            if sel:
                d.polygon([(px - 8, cy), (px - 5, cy - 3), (px - 5, cy + 3)], fill=DEEP); ex = px + 101
                d.polygon([(ex + 3, cy), (ex, cy - 3), (ex, cy + 3)], fill=DEEP)
        else:
            text(bot, str(v), VR - 8, 0, TXT, align="r", vcenter=cy)
            sx = VR - 8 - SM.width(str(v)) - 8
            d.polygon([(sx, cy), (sx + 4, cy - 4), (sx + 4, cy + 4)], fill=TXT); d.polygon([(VR - 4, cy - 4), (VR, cy), (VR - 4, cy + 4)], fill=TXT)
        if sel: sel_mark(bot, (28, y, BW - 18, y + 23))
    action_bar(bot, "Cancel", (), "SAVE")
    return top, bot


index = []
for name, title, note, group, fn in SCREENS:
    compose(*fn()).save(f"{OUT}/{name}.png"); index.append(dict(name=name, title=title, note=note, group=group))
json.dump(index, open(f"{OUT}/index.json", "w"), ensure_ascii=False, indent=1)
print("ok", len(index), "screens ->", OUT)
