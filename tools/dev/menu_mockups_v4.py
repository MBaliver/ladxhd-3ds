#!/usr/bin/env python3
"""Beta 0.9 menus, v4: polish pass.

A small pixel-art UI kit replaces PIL's rounded shapes:
  * shape(): stepped-corner masks (r = 2..5) with a 1 px outline, a 1 px highlight row under the top
    edge and a 1 px shadow row over the bottom edge, so every panel and button reads as pixel art
  * text is centred on the glyphs' real ink box, light text gets a 1 px dark outline
  * one interactive colour everywhere: HD navy (40,64,128) buttons, white focus ring; red = destructive
  * in the game the bottom screen is the HD look: stone panels on solid ink with 4 px gutters
    (the HD inventory layout, without the Menu Border bricks); outside the game, LADX black windows with the
    serrated white border on the title's beach scene (top) and the sea (bottom)
usage: menu_mockups_v4.py <HD game dir> <fonts dir> <captures dir> <out dir>
"""
import os, sys, json, math
HERE = os.path.dirname(os.path.abspath(__file__))
_src = open(os.path.join(HERE, "menu_mockups_all.py")).read()
exec(_src.split("\nindex = []")[0])           # assets, fonts, SAVES, PAGES, DESC, L(), v2 helpers
from PIL import Image, ImageDraw

ICON = {n: Image.open(f"{FONTS}/{n}.png").convert("RGBA") for n in ("copyIcon", "gearIcon", "trashIcon")}
PAGE_ICON = {"game": ICON["gearIcon"], "redux": IT["feather"], "camera": IT["compass"], "video": IT["heartMeter"],
             "audio": IT["ocarina"], "controls": IT["pegasusBoots"]}

# ------------------------------------------------------------------ palette (tokens)
INK      = (16, 16, 32, 255)       # HD outline / dark text
WHITE    = (248, 248, 248, 255)
STONE    = (191, 191, 165, 255)    # HD inventory panel
RECESS   = (163, 163, 140, 255)    # HD recessed cell
SHADE    = (139, 139, 119, 255)
LIGHT    = (222, 222, 198, 255)
CREAM    = (230, 230, 170, 255)    # HD HUD cream: selection inside stone
NAVY     = (40, 64, 128, 255)      # HD "+" button: every interactive control
NAVY_HI  = (84, 112, 184, 255)
NAVY_LO  = (24, 36, 80, 255)
RED      = (156, 28, 40, 255)
RED_HI   = (210, 72, 80, 255)
HOLD_TRACK, HOLD_FILL = (32, 4, 10, 255), (184, 48, 60, 255)   # hold-to-erase: fill/track 3.3:1, white text 5.6:1+
GOLD     = (248, 200, 72, 255)
DIMW     = (176, 176, 192, 255)    # secondary text on black (9:1)
DIMS     = (56, 56, 48, 255)       # secondary text on stone (6.3:1)

# ------------------------------------------------------------------ pixel kit
def corner_mask(r):
    """Insets per row for a stepped quarter circle of radius r (pixel-art corner)."""
    return [r - int(round(math.sqrt(max(0, r * r - (r - k - 0.5) ** 2)))) for k in range(r)]

def shape(im, box, r, fill, outline=INK, hl=None, sh=None, ring=None):
    """Filled stepped-corner rectangle with crisp 1 px outline, highlight row, shadow row and an
    optional 2 px focus ring outside it."""
    x0, y0, x1, y1 = [int(v) for v in box]; w, h = x1 - x0 + 1, y1 - y0 + 1
    ins = corner_mask(r) if r else []
    m = Image.new("L", (w, h), 0); md = ImageDraw.Draw(m)
    for y in range(h):
        k = y if y < r else (h - 1 - y if y >= h - r else None)
        i = ins[k] if k is not None and k < len(ins) else 0
        md.line((i, y, w - 1 - i, y), fill=255)
    if ring:
        R = Image.new("L", (w + 4, h + 4), 0); R.paste(m, (2, 2))
        g = R.copy()
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1), (2, 0), (-2, 0), (0, 2), (0, -2), (1, 1), (-1, -1), (1, -1), (-1, 1)):
            g.paste(255, None, R.transform(R.size, Image.AFFINE, (1, 0, -dx, 0, 1, -dy)))
        im.paste(Image.new("RGBA", g.size, ring), (x0 - 2, y0 - 2), g)
    im.paste(Image.new("RGBA", (w, h), outline), (x0, y0), m)
    inner = m.transform(m.size, Image.AFFINE, (1, 0, 0, 0, 1, 0))
    er = Image.new("L", (w, h), 0); er.paste(m, (0, 0))
    # erode by 1 px for the fill
    e = m.copy()
    for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
        e = Image.fromarray(__import__("numpy").minimum(__import__("numpy").array(e), __import__("numpy").array(m.transform(m.size, Image.AFFINE, (1, 0, dx, 0, 1, dy)))))
    im.paste(Image.new("RGBA", (w, h), fill), (x0, y0), e)
    d = ImageDraw.Draw(im); ri = ins[1] if len(ins) > 1 else 1
    if hl: d.line((x0 + max(2, r), y0 + 1, x1 - max(2, r), y0 + 1), fill=hl)
    if sh: d.line((x0 + max(2, r), y1 - 1, x1 - max(2, r), y1 - 1), fill=sh)

def ladx_window(im, box, fill=(0, 0, 0, 255)):
    """LADX file-select window: black, 2 px white border, 1 px notches every 4 px, stepped corners."""
    x0, y0, x1, y1 = [int(v) for v in box]
    shape(im, box, 3, fill, outline=WHITE)
    shape(im, (x0 + 1, y0 + 1, x1 - 1, y1 - 1), 2, fill, outline=WHITE)
    d = ImageDraw.Draw(im)
    for x in range(x0 + 6, x1 - 5, 4): d.point((x, y0), fill=fill); d.point((x, y1), fill=fill)
    for y in range(y0 + 6, y1 - 5, 4): d.point((x0, y), fill=fill); d.point((x1, y), fill=fill)

def stone(im, box, kind="panel", ring=False):
    fill = {"panel": STONE, "recess": RECESS, "sel": CREAM}[kind]
    if kind == "recess": shape(im, box, 2, fill, outline=fill, hl=None, sh=LIGHT)
    else: shape(im, box, 4 if kind == "panel" else 3, fill, hl=LIGHT if kind == "panel" else (255, 255, 230, 255), sh=SHADE, ring=INK if ring else None)

def ink_box(font, t):
    tops, bots = [], []
    for ch in t:
        e = font.g.get(ord(ch), font.g[63]); gw, gh = e["g"][2:]
        if gw and gh and ch != " ": tops.append(e["crop"][1]); bots.append(e["crop"][1] + gh)
    return (min(tops), max(bots)) if tops else (0, 8)

def text(im, t, x, y, col, font=None, align="l", outline=None, vcenter=None):
    """Draw text; vcenter=y_mid centres the INK (not the line box) on y_mid; outline = 1 px."""
    font = font or SM
    w = font.width(t)
    if align == "c": x -= w / 2
    elif align == "r": x -= w
    if vcenter is not None:
        a, b = ink_box(font, t); y = vcenter - (a + b) / 2
    x, y = int(round(x)), int(round(y))
    if outline:
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1), (1, 1), (-1, 1), (1, -1), (-1, -1)): font.draw(im, t, x + dx, y + dy, outline)
    font.draw(im, t, x, y, col)
    return x + w

def glyph(im, ch, x, cy, on_dark=True):
    """Button glyph (A)(B)(X)(Y) as a 11 px pixel circle."""
    shape(im, (x, cy - 5, x + 10, cy + 5), 4, WHITE if on_dark else INK, outline=INK if on_dark else INK)
    text(im, ch, x + 5.5, 0, INK if on_dark else WHITE, align="c", vcenter=cy)
    return x + 14

def button(im, box, label="", kind="navy", icon=None, g=None, focus=False, pill=True):
    """The one interactive control. kind: navy | red | ghost (on black)."""
    x0, y0, x1, y1 = [int(v) for v in box]; h = y1 - y0
    r = min(h // 2, 6) if pill else 3
    fill, hi, lo = {"navy": (NAVY, NAVY_HI, NAVY_LO), "red": (RED, RED_HI, (96, 16, 24, 255)), "ghost": ((20, 20, 32, 255), (60, 60, 80, 255), (0, 0, 0, 255))}[kind]
    shape(im, box, r, fill, outline=INK, hl=hi, sh=lo, ring=WHITE if focus else None)
    parts = (14 if g else 0) + (icon.width + (4 if label else 0) if icon is not None else 0) + (SM.width(label) if label else 0)
    x = (x0 + x1) / 2 - parts / 2; cy = (y0 + y1) / 2
    if g: x = glyph(im, g, int(x), int(cy))
    if icon is not None: im.alpha_composite(icon, (int(x), int(cy - icon.height / 2))); x += icon.width + 4
    if label: text(im, label, x, 0, WHITE, vcenter=cy)

def plate(im, t, cx, y, style="ladx"):
    """Title plate on a window border. ladx = black + serrated white; stone = cream."""
    w = HD.width(t); box = (int(cx - w / 2 - 12), y, int(cx + w / 2 + 11), y + 21)
    if style == "ladx": ladx_window(im, box); text(im, t, cx, 0, WHITE, HD, "c", vcenter=y + 11)
    else: shape(im, box, 3, CREAM, hl=(255, 255, 230, 255), sh=SHADE); text(im, t, cx, 0, INK, HD, "c", vcenter=y + 11)

def diamond(im, n, cx, cy, on):
    d = ImageDraw.Draw(im)
    pts = [(cx, cy - 8), (cx + 8, cy), (cx, cy + 8), (cx - 8, cy)]
    d.polygon(pts, fill=RED if on else (36, 36, 52, 255), outline=WHITE)
    text(im, str(n), cx + 0.5, 0, WHITE, align="c", vcenter=cy)

def dotted(im, x0, x1, y, col=(96, 96, 120, 255)):
    d = ImageDraw.Draw(im)
    for x in range(int(x0), int(x1), 4): d.rectangle((x, y, x + 1, y), fill=col)

# backgrounds (no Menu Border bricks): outside = the title's beach scene, inside = solid ink gutters
SCENE = Image.open(f"{CAP}/cia.png").convert("RGBA").crop((350, 224, 750, 464))
def scene_top(dim=70): return darken(SCENE.copy(), dim)
GUTTER = (12, 12, 24, 255)

def outlined_heart_row(im, x, y, maxh, hp):
    hearts(im, x, y, maxh, hp)

def bottom_bar(im, buttons, back="Back", dark=True):
    """Bottom action row shared by every touch screen: (B) Back on the left, actions to the right."""
    y0, y1 = BH - 30, BH - 5
    x = 5
    if back: button(im, (x, y0, x + 70, y1), back, "ghost" if dark else "navy", g="B"); x += 76
    n = len(buttons); w = (BW - 5 - x - 6 * (n - 1)) / max(1, n)
    for i, b in enumerate(buttons):
        bx = x + i * (w + 6); button(im, (bx, y0, bx + w, y1), **b)

def link2(cloak="green", shield=True): return big(link_sprite(cloak, shield))

SCREENS.clear()

# ============================================================== outside the game
G_OUT = "Fora do jogo · LADX (janela preta, borda serrilhada)"

@screen("title", "Title", "Logo só em cima. Embaixo, sobre a cena viva, PRESS START na fonte de título do HD com contorno e sombra, como o prompt atual. Abaixo dele, 'or touch the screen' e a versão no canto, sem caixas.", G_OUT)
def v_title():
    top, _ = s_title()
    bot = BEACH.copy()
    t = "PRESS START"
    text(bot, t, BW / 2 + 1, 0, (16, 24, 72, 255), HD, "c", vcenter=171)          # drop shadow
    text(bot, t, BW / 2, 0, WHITE, HD, "c", outline=(16, 24, 72, 255), vcenter=170)
    text(bot, "or touch the screen", BW / 2, 0, WHITE, align="c", outline=(16, 24, 72, 255), vcenter=192)
    text(bot, "beta 0.9", BW - 6, 0, (230, 230, 240, 255), align="r", outline=(16, 24, 72, 255), vcenter=BH - 9)
    return top, bot

def select_top(title, sel, mode=None, src=None):
    top = scene_top()
    ladx_window(top, (14, 20, TW - 15, TH - 9)); plate(top, title, TW / 2, 9)
    for i, s in enumerate(SAVES):
        y = 34 + i * 50
        if i == sel: shape(top, (30, y, TW - 25, y + 44), 3, (44, 56, 112, 255), outline=WHITE, hl=(80, 96, 160, 255))
        elif i: dotted(top, 32, TW - 32, y - 3)
        diamond(top, i + 1, 46, y + 22, i == sel)
        if s:
            shape(top, (56, y + 5, 89, y + 39), 3, (24, 24, 40, 255), outline=(24, 24, 40, 255))
            top.alpha_composite(link2(s["cloak"]), (59, y + 6))
            text(top, s["name"], 98, 0, WHITE, vcenter=y + 11)
            hearts(top, 98, y + 21, min(7, s["maxh"]), min(28, s["hp"]))
            if s["maxh"] > 7: hearts(top, 98, y + 30, s["maxh"] - 7, max(0, s["hp"] - 28))
            if mode is None:
                # sprites have black outlines: they sit on cream chips, never straight on the black window
                shape(top, (214, y + 4, 249, y + 21), 2, CREAM, outline=INK, hl=(255, 255, 230, 255))
                top.alpha_composite(IT["sword2" if s["sword2"] else "sword1"], (219, y + 5))
                top.alpha_composite(IT["mirror shield" if s["mirror"] else "shield"], (232, y + 7))
                n = sum(s["inst"]); shape(top, (255, y + 4, 304, y + 21), 2, CREAM, outline=INK, hl=(255, 255, 230, 255))
                top.alpha_composite(IT["instrument0"], (259, y + 5)); text(top, f"{n}/8", 296, 0, INK, align="r", vcenter=y + 13)
                top.alpha_composite(CLOCK, (214, y + 27)); text(top, s["time"], 225, 0, WHITE, vcenter=y + 31)
                top.alpha_composite(SKULL, (276, y + 27)); text(top, str(s["deaths"]), 290, 0, GOLD if s["deaths"] == 0 else WHITE, vcenter=y + 31)
            else:
                text(top, s["time"], TW - 36, 0, WHITE, align="r", vcenter=y + 22)
        else:
            shape(top, (56, y + 5, 89, y + 39), 3, (24, 24, 40, 255), outline=(24, 24, 40, 255))
            top.alpha_composite(tint(link2("green", False), (64, 64, 88, 255)), (60, y + 6))
            text(top, L("main_menu_new_game", "New Game") if mode is None else "Empty", 98, 0, DIMW, vcenter=y + 22)
        if src == i:
            shape(top, (TW - 120, y + 14, TW - 76, y + 30), 3, GOLD, outline=INK); text(top, "FROM", TW - 98, 0, INK, align="c", vcenter=y + 22)
        if i == sel: top.alpha_composite(FAIRY, (18, y + 16))
    dotted(top, 32, TW - 32, 189)
    return top

@screen("select", "Player Select", "Janela única do LADX com a placa na borda e linhas pontilhadas. Cada linha tem o selo (ALBW), o retrato do Link na cor da túnica e os corações. Espada/escudo e instrumentos (n/8) ficam em fichas creme, porque sprites com contorno preto somem no preto. Tempo e mortes ficam em colunas fixas. O fundo é a cena da praia do título, sem tijolos. Embaixo: a ficha numa janela do LADX e a barra de ações (Ⓑ Back · Ⓐ Start · Copy · Erase).", G_OUT)
def v_select():
    top = select_top("PLAYER SELECT", 0)
    text(top, "COPY", TW / 2 - 60, 0, WHITE, align="c", vcenter=203); text(top, "ERASE", TW / 2 + 60, 0, WHITE, align="c", vcenter=203)
    bot = BEACH.copy(); s = SAVES[0]
    ladx_window(bot, (5, 12, BW - 6, 198)); plate(bot, s["name"].upper(), BW / 2, 2)
    shape(bot, (16, 34, 55, 77), 3, (24, 24, 40, 255), outline=(24, 24, 40, 255)); bot.alpha_composite(link2(s["cloak"]), (22, 40))
    hearts(bot, 64, 38, s["maxh"], s["hp"]); text(bot, f"{s['hp'] / 4:g} of {s['maxh']} hearts", 64, 0, DIMW, vcenter=56)
    for k, spr in enumerate([IT["sword1"], IT["shield"]]):
        x = 64 + k * 22; shape(bot, (x, 64, x + 18, 82), 2, (24, 24, 40, 255), outline=(24, 24, 40, 255)); bot.alpha_composite(spr, (x + 9 - spr.width // 2, 73 - spr.height // 2))
    for k, (ic, val) in enumerate([(CLOCK, s["time"]), (SKULL, str(s["deaths"])), (RUBY, str(s["rupees"])), (SHELL, str(s["shells"]))]):
        x = 168 + (k % 2) * 70; y = 42 + (k // 2) * 22
        bot.alpha_composite(ic, (x, y - ic.height // 2)); text(bot, val, x + 12, 0, WHITE, vcenter=y)
    dotted(bot, 14, BW - 14, 92)
    text(bot, "Instruments of the Sirens", 16, 0, DIMW, vcenter=103); text(bot, f"{sum(s['inst'])} / 8", BW - 16, 0, WHITE, align="r", vcenter=103)
    for k in range(8):
        x = 16 + k * 37; got = s["inst"][k]
        shape(bot, (x, 114, x + 33, 147), 3, CREAM if got else (24, 24, 40, 255), outline=WHITE if got else (96, 96, 120, 255), hl=(255, 255, 230, 255) if got else None)
        spr = big(IT[f"instrument{k}"]); bot.alpha_composite(spr if got else tint(spr, (110, 110, 130, 255)), (x + 1, 115))
    dotted(bot, 14, BW - 14, 158)
    bot.alpha_composite(UI["ui letter"], (16, 172 - 3)); text(bot, "Mabe Village", 26, 0, WHITE, vcenter=172)
    text(bot, "Last save 03:41", BW - 16, 0, DIMW, align="r", vcenter=172)
    bottom_bar(bot, [dict(label="Start", g="A", focus=True), dict(icon=ICON["copyIcon"], label="Copy"), dict(icon=ICON["trashIcon"], label="Erase", kind="red")])
    return top, bot

def name_screen(page):
    top = scene_top(); ladx_window(top, (14, 20, TW - 15, TH - 9)); plate(top, L("main_menu_new_game", "New Game").upper(), TW / 2, 9)
    text(top, "What is your name?", TW / 2, 0, DIMW, align="c", vcenter=44)
    name = "João" if page == "acc" else "Link"
    for k in range(10):
        x = int(TW / 2 - 5 * 24 + k * 24)
        if k < len(name): text(top, name[k], x + 11, 0, WHITE, HD, "c", vcenter=70)
        ImageDraw.Draw(top).rectangle((x + 3, 84, x + 19, 85), fill=WHITE if k == len(name) else (96, 96, 120, 255))
    shape(top, (TW // 2 - 18, 100, TW // 2 + 17, 139), 3, (24, 24, 40, 255), outline=(24, 24, 40, 255)); top.alpha_composite(link2(), (TW // 2 - 14, 104))
    text(top, f"{len(name)} / 10", TW / 2, 0, DIMW, align="c", vcenter=152)
    dotted(top, 32, TW - 32, 189)
    x = TW / 2 - 110
    for g, lab in (("A", "Type"), ("B", "Delete"), ("+", "START  Done")):
        if g != "+": x = glyph(top, g, int(x), 203)
        x = text(top, lab, x, 0, WHITE, vcenter=203) + 18
    bot = BEACH.copy(); ladx_window(bot, (5, 5, BW - 6, BH - 37))
    for k, (lab, key) in enumerate([("ABC", "up"), ("abc", "low"), ("ÀÉÇ", "acc"), ("123", "num")]):
        x = 13 + k * 75; button(bot, (x, 12, x + 69, 31), lab, "navy" if key == page else "ghost", focus=key == page)
    chars = {"up": "ABCDEFGHIJKLMNOPQRSTUVWXYZ.,-'!?&", "acc": "ÁÀÂÃÄÉÈÊËÍÌÎÏÓÒÔÕÖÚÙÛÜÇÑáàâãéêíóôõúç"}[page]
    cols, kw, kh, gx, gy = 9, 30, 32, 3, 3
    x0 = (BW - (cols * kw + (cols - 1) * gx)) // 2
    for i, ch in enumerate(chars[:36]):
        r, c = divmod(i, cols); x, y = x0 + c * (kw + gx), 38 + r * (kh + gy)
        sel = (page == "up" and i == 11) or (page == "acc" and i == 3)
        shape(bot, (x, y, x + kw - 1, y + kh - 1), 3, NAVY if sel else (20, 20, 32, 255), outline=INK, hl=NAVY_HI if sel else (52, 52, 72, 255), sh=NAVY_LO if sel else (0, 0, 0, 255), ring=WHITE if sel else None)
        text(bot, ch, x + kw / 2, 0, WHITE, align="c", vcenter=y + kh / 2)
        if sel: heart_cursor(bot, x + kw - 9, y + 2)
    bottom_bar(bot, [dict(label="Space", kind="ghost"), dict(label="Delete", kind="ghost"), dict(label="Done", focus=True)], back="Cancel")
    return top, bot

@screen("name", "New Game · nome", "Tela de nome do LA com uma casa sublinhada por letra e a atual em branco. A grade ABC fica numa janela do LADX, com teclas de 30×32 px, abas em cápsula e o coração no foco do d-pad. A barra de baixo é a mesma de todas as telas.", G_OUT)
def v_name(): return name_screen("up")
@screen("name_acc", "New Game · acentos", "Página de acentos latinos.", G_OUT)
def v_name_acc(): return name_screen("acc")

@screen("copy", "Copy", "A origem ganha a etiqueta FROM e a fada escolhe o destino. Embaixo, as duas fichas lado a lado com a seta, e Ⓐ Copy em foco.", G_OUT)
def v_copy():
    top = select_top("COPY", 2, mode="copy", src=0)
    text(top, "Choose where to copy Link's adventure", TW / 2, 0, WHITE, align="c", vcenter=203)
    bot = BEACH.copy(); ladx_window(bot, (5, 12, BW - 6, 198)); plate(bot, "COPY?", BW / 2, 2)
    for k, (s, n) in enumerate([(SAVES[0], 1), (None, 3)]):
        x = 20 + k * 162; shape(bot, (x, 40, x + 117, 160), 3, (24, 24, 40, 255), outline=(96, 96, 120, 255))
        diamond(bot, n, x + 58, 56, k == 1)
        if s: bot.alpha_composite(link2(s["cloak"]), (x + 44, 76)); text(bot, s["name"], x + 58, 0, WHITE, align="c", vcenter=120); hearts(bot, x + 30, 134, 7, 22)
        else: text(bot, "Empty", x + 58, 0, DIMW, align="c", vcenter=100)
    ImageDraw.Draw(bot).polygon([(150, 92), (168, 100), (150, 108)], fill=GOLD, outline=INK)
    text(bot, "Slot 3 is empty: nothing will be lost.", BW / 2, 0, DIMW, align="c", vcenter=180)
    bottom_bar(bot, [dict(label="Copy", g="A", focus=True)])
    return top, bot

@screen("erase", "Erase", "A linha selecionada recebe a ficha embaixo. 'Hold to erase' é uma cápsula vermelha que enche da esquerda para a direita em 1 s (ou segurando Ⓐ); soltar cancela.", G_OUT)
def v_erase():
    top = select_top("ERASE", 0, mode="erase")
    text(top, "This cannot be undone", TW / 2, 0, (255, 160, 160, 255), align="c", vcenter=203)
    bot = BEACH.copy(); ladx_window(bot, (5, 12, BW - 6, 150)); plate(bot, "ERASE?", BW / 2, 2)
    shape(bot, (BW // 2 - 18, 30, BW // 2 + 17, 69), 3, (24, 24, 40, 255), outline=(24, 24, 40, 255)); bot.alpha_composite(link2(), (BW // 2 - 14, 34))
    text(bot, "Link", BW / 2, 0, WHITE, align="c", vcenter=82); hearts(bot, BW // 2 - 28, 92, 7, 22)
    text(bot, "03:41 played  -  3 / 8 instruments  -  151 rupees", BW / 2, 0, DIMW, align="c", vcenter=122)
    box = (24, 160, BW - 25, 190); shape(bot, box, 6, HOLD_TRACK, outline=WHITE)
    fx = 25 + int((box[2] - 25) * 0.55); shape(bot, (25, 161, fx, 189), 6, HOLD_FILL, outline=HOLD_FILL)
    ImageDraw.Draw(bot).line((fx, 163, fx, 187), fill=WHITE)            # leading edge: progress is not colour-only
    x = BW / 2 - (SM.width("Hold to erase") + 14) / 2; x = glyph(bot, "A", int(x), 175); text(bot, "Hold to erase", x, 0, WHITE, outline=(96, 16, 24, 255), vcenter=175)
    bottom_bar(bot, [], back="Cancel")
    return top, bot

# ============================================================== in the game
G_IN = "Dentro do jogo · pedra do HD (painéis sobre fundo escuro liso)"
def bot_in():
    """In-game bottom screen base: solid ink; panels leave 4 px gutters (the HD inventory layout)."""
    return Image.new("RGBA", (BW, BH), GUTTER)

_BRICK_COLS = {c[:3] for _, c in BRICKS.getcolors(1 << 16)} | {(0, 0, 0)}
def from_capture(name):
    """HD bottom screen with the Menu Border bricks (seen in the gutters) flooded to GUTTER."""
    im = Image.open(f"{CAP}/{name}.png").convert("RGBA").crop((40, 240, 360, 480)); px = im.load()
    seen, st = set(), [(x, y) for x in range(BW) for y in (0, BH - 1)] + [(x, y) for y in range(BH) for x in (0, BW - 1)]
    while st:
        x, y = st.pop()
        if (x, y) in seen or not (0 <= x < BW and 0 <= y < BH) or px[x, y][:3] not in _BRICK_COLS: continue
        seen.add((x, y)); px[x, y] = GUTTER; st += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    return im

def chrome_ingame(bot, place, tip=None, dungeon=False):
    """Re-chrome the HD inventory capture with the kit: gear, zoom, tip and the place plate."""
    # gear: navy button (was a lone dark square)
    shape(bot, (1, 2, 31, 28), 4, NAVY, outline=INK, hl=NAVY_HI, sh=NAVY_LO)
    g = ICON["gearIcon"]; bot.alpha_composite(tint(g, WHITE), (16 - g.width // 2, 15 - g.height // 2))
    # zoom buttons: same navy, same size, same glyph weight
    for k, lab in enumerate(("-", "+")):
        x = 266 + k * 24; button(bot, (x, 172, x + 20, 192), lab, pill=False)
    # info panel: plate with the place name, tip as a navy pill
    shape(bot, (153, 199, 319, 239), 4, STONE, hl=LIGHT, sh=SHADE)
    if tip: button(bot, (178, 202, 296, 216), tip, pill=True)
    text(bot, place, 236, 0, INK, align="c", vcenter=228 if tip else 219)
    return bot

@screen("game_inv", "Jogo · inventário (tela de baixo)", "A tela de baixo do jogo continua sendo o inventário do HD (Nintendo ABXY, itens, chaves, mapa). Polimento: a engrenagem, o zoom e a dica viram botões navy do kit, com o mesmo tamanho e o mesmo contorno. O painel do lugar ganha a pedra com bisel, e os vãos entre painéis ficam escuros e lisos, sem os tijolos do Menu Border.", G_IN)
def v_game_inv():
    top = Image.open(f"{CAP}/inv_armed.png").convert("RGBA").crop((0, 0, TW, TH))
    bot = chrome_ingame(from_capture("inv_armed"), "Marin and Tarin's House", tip="Now tap a button")
    return top, bot

@screen("game_map", "Jogo · mapa", "Mesmo layout com o mapa da ilha. O zoom usa os botões navy iguais e o nome do lugar fica centralizado no painel.", G_IN)
def v_game_map():
    top = Image.open(f"{CAP}/map.png").convert("RGBA").crop((0, 0, TW, TH))
    return top, chrome_ingame(from_capture("map"), "Marin and Tarin's House")

@screen("game_dungeon", "Jogo · mapa da dungeon", "Na dungeon, o botão 'Island' vira uma cápsula navy do kit. Nome e andar ficam no painel de pedra.", G_IN)
def v_game_dungeon():
    top = Image.open(f"{CAP}/dungeon.png").convert("RGBA").crop((0, 0, TW, TH))
    bot = chrome_ingame(from_capture("dungeon"), "Tail Cave  -  Level 1")
    button(bot, (158, 38, 202, 54), "Island", pill=True)
    return top, bot

def choice_panel(bot, title, items, y0=34, h=34, gap=8, card=None):
    """In-game bottom chooser: one stone panel with a plate; items = (label, kind, icon); fairy on focus."""
    shape(bot, (4, 14, BW - 5, BH - 5), 4, STONE, hl=LIGHT, sh=SHADE); plate(bot, title, BW / 2, 4, "stone")
    y = y0
    if card: y = card(bot, y) + gap
    for k, (lab, kind, ic) in enumerate(items):
        button(bot, (34, y, BW - 35, y + h), lab, kind, icon=ic, focus=k == 0, pill=False)
        if k == 0: bot.alpha_composite(FAIRY, (16, int(y + h / 2 - FAIRY.height / 2)))
        y += h + gap
    return bot

def top_dim(name="inv_armed", a=120):
    return darken(Image.open(f"{CAP}/{name}.png").convert("RGBA").crop((0, 0, TW, TH)), a)

@screen("pause", "Pausa", "Cima mostra, baixo age. Em cima, a pedra com a placa PAUSED traz a ficha do save, os 8 instrumentos, o lugar e o último save. Embaixo, o painel de pedra traz as 4 ações como botões do kit (Quit em vermelho), com a fada no foco. Sem abas falsas: o inventário e o mapa voltam ao retomar. Sem abas falsas: o inventário e o mapa voltam ao retomar.", G_IN)
def v_pause():
    top = top_dim(); shape(top, (36, 44, TW - 37, 206), 4, STONE, hl=LIGHT, sh=SHADE); plate(top, "PAUSED", TW / 2, 33, "stone")
    def card(bot, y):
        shape(bot, (14, y, BW - 15, y + 44), 3, RECESS, outline=RECESS, sh=LIGHT)
        shape(bot, (20, y + 5, 53, y + 39), 3, STONE, outline=SHADE); bot.alpha_composite(link2(), (23, y + 6))
        text(bot, "Link", 62, 0, INK, vcenter=y + 11); hearts(bot, 62, y + 19, 7, 22)
        bot.alpha_composite(CLOCK, (62, y + 32)); text(bot, "03:41", 73, 0, INK, vcenter=y + 35)
        bot.alpha_composite(IT["instrument0"], (BW - 62, y + 6)); text(bot, "3 / 8", BW - 22, 0, INK, align="r", vcenter=y + 14)
        bot.alpha_composite(RUBY, (BW - 60, y + 30)); text(bot, "151", BW - 22, 0, INK, align="r", vcenter=y + 35)
        return y + 44
    tmp = Image.new("RGBA", (BW, 48)); card(tmp, 0); top.alpha_composite(tmp, ((TW - BW) // 2, 64))
    text(top, "Instruments of the Sirens", 56, 0, DIMS, vcenter=126)
    for k in range(8):
        x = 56 + k * 37; got = k < 3
        shape(top, (x, 134, x + 33, 167), 3, CREAM if got else RECESS, outline=INK if got else SHADE, hl=(255, 255, 230, 255) if got else None)
        spr = big(IT[f"instrument{k}"]); top.alpha_composite(spr if got else tint(spr, (72, 72, 64, 255)), (x + 1, 135))
    top.alpha_composite(UI["ui letter"], (56, 186 - 3)); text(top, "Mabe Village", 66, 0, INK, vcenter=186)
    text(top, "Last save 03:41", TW - 56, 0, DIMS, align="r", vcenter=186)
    bot = choice_panel(bot_in(), "PAUSED", [("Return to Game", "navy", None), (L("game_menu_settings", "Settings"), "navy", tint(ICON["gearIcon"], WHITE)),
                                            ("Save & Continue", "navy", tint(SAVEI, WHITE)), ("Quit to Menu", "red", None)], y0=38, h=38, gap=10)
    return top, bot

def settings_v4(pi):
    key, hkey, rows = PAGES[pi]
    top = top_dim(); shape(top, (30, 146, TW - 31, 228), 4, STONE, hl=LIGHT, sh=SHADE)
    k0 = rows[0][0]
    shape(top, (40, 156, 75, 191), 3, RECESS, outline=RECESS); top.alpha_composite(big(PAGE_ICON[key]), (58 - PAGE_ICON[key].width, 174 - PAGE_ICON[key].height))
    text(top, L(k0, k0), 86, 0, INK, HD, vcenter=166)
    words, lines, cur = DESC.get(k0, "What this option does, in one line (EN + PT-BR).").split(), [], ""
    for w_ in words:
        t_ = (cur + " " + w_).strip()
        if SM.width(t_) > TW - 31 - 86 - 10: lines.append(cur); cur = w_
        else: cur = t_
    lines.append(cur)
    for n_, ln in enumerate(lines[:2]): text(top, ln, 86, 0, INK, vcenter=186 + n_ * 12)
    text(top, "Live preview behind this box", 86, 0, DIMS, vcenter=216)
    bot = bot_in(); shape(bot, (4, 4, BW - 5, BH - 37), 4, STONE, hl=LIGHT, sh=SHADE)
    title = L(hkey, key).replace(" Settings", "").upper(); plate(bot, title, BW / 2, 8, "stone")
    d = ImageDraw.Draw(bot)
    for side, x in ((-1, 26), (1, BW - 27)):   # TMC arrows on the plate's sides, with their shoulder button
        button(bot, (x - 13, 9, x + 13, 29), "L" if side < 0 else "R", pill=False)
    for k, (pk, _, _) in enumerate(PAGES):
        x = int(BW / 2 - len(PAGES) * 16 + k * 32); on = k == pi
        shape(bot, (x, 36, x + 27, 60), 3, CREAM if on else RECESS, outline=INK if on else SHADE, hl=(255, 255, 230, 255) if on else None, ring=INK if on else None)
        ic = PAGE_ICON[pk]; bot.alpha_composite(ic, (x + 14 - ic.width // 2, 48 - ic.height // 2))
    for i, (k, v) in enumerate(rows[:5]):
        y = 68 + i * 27; sel = i == 0
        shape(bot, (12, y, BW - 13, y + 24), 3, CREAM if sel else RECESS, outline=INK if sel else RECESS, hl=(255, 255, 230, 255) if sel else None, sh=SHADE if not sel else None, ring=INK if sel else None)
        text(bot, L(k, k), 30 if sel else 22, 0, INK, vcenter=y + 12)
        if isinstance(v, bool):
            x = BW - 50; shape(bot, (x, y + 6, x + 27, y + 18), 5, (24, 84, 32, 255) if v else (72, 72, 64, 255), outline=INK)
            kx = x + 16 if v else x + 2; shape(bot, (kx, y + 8, kx + 9, y + 16), 3, (248, 248, 232, 255), outline=(248, 248, 232, 255))
            text(bot, "ON" if v else "OFF", x - 5, 0, INK, align="r", vcenter=y + 12)
        elif isinstance(v, int):
            shape(bot, (BW - 124, y + 9, BW - 22, y + 15), 2, (236, 236, 214, 255), outline=INK)
            shape(bot, (BW - 124, y + 9, BW - 124 + int(102 * v / 100), y + 15), 2, (206, 0, 41, 255), outline=INK)
            text(bot, str(v), BW - 130, 0, INK, align="r", vcenter=y + 12)
        else:
            text(bot, f"{v}", BW - 34, 0, INK, align="r", vcenter=y + 12)
            for sx, dirn in ((BW - 34 - SM.width(str(v)) - 10, -1), (BW - 26, 1)):
                d.polygon([(sx + 3 * dirn, y + 12), (sx - 2 * dirn, y + 8), (sx - 2 * dirn, y + 16)], fill=INK)
        if sel: heart_cursor(bot, 16, y + 8)
    if len(rows) > 5: text(bot, f"{len(rows) - 5} more below", BW / 2, 0, DIMS, align="c", vcenter=BH - 44)
    bottom_bar(bot, [dict(label="Save & Continue")], dark=False)
    return top, bot

for _i, (_k, _h, _r) in enumerate(PAGES):
    screen(f"settings_{_k}", f"Settings · {L(_h, _k)}",
           ("Placa da página com os botões L / R nas laterais (TMC), uma aba de ícone por página com o anel de foco, e linhas de 24 px. O valor vem com setas desenhadas e o toggle tem ON/OFF. Em cima ficam o ícone, o nome e a descrição. A barra de baixo é a padrão (Ⓑ Back + ação)." if _i == 0 else "Mesma estrutura, outro ícone e outra placa."), G_IN)(lambda _i=_i: settings_v4(_i))

@screen("quit", "Quit to Menu", "Pedra com a placa QUIT? e o ícone de save. Embaixo, o mesmo painel de pedra das outras escolhas: três botões do kit, e a destrutiva fica em vermelho e diz o que faz.", G_IN)
def v_quit():
    top = top_dim(); shape(top, (80, 76, TW - 81, 176), 4, STONE, hl=LIGHT, sh=SHADE); plate(top, "QUIT?", TW / 2, 65, "stone")
    text(top, "Progress since your last save will be lost.", TW / 2, 0, INK, align="c", vcenter=106); top.alpha_composite(big(SAVEI), (TW // 2 - 14, 124))
    bot = choice_panel(bot_in(), "QUIT?", [("Save & Quit", "navy", tint(SAVEI, WHITE)), ("Quit without saving", "red", None), ("Cancel", "navy", None)], y0=44, h=40, gap=14)
    return top, bot

@screen("gameover", "Game Over", "O logo GAME OVER do HD sozinho sobre o jogo escurecido. Embaixo, um painel de pedra com a placa CONTINUE? e três botões do kit, com a fada no foco.", G_IN)
def v_gameover():
    top = top_dim(a=200); go = big(GAMEOVER, 3); top.alpha_composite(go, (TW // 2 - go.width // 2, 66))
    bot = choice_panel(bot_in(), "CONTINUE?", [(L("gameover_continue", "Continue"), "navy", None), ("Save & Quit", "navy", tint(SAVEI, WHITE)), (L("gameover_quit", "Quit"), "navy", None)], y0=44, h=40, gap=14)
    return top, bot

index = []
for name, title, note, group, fn in SCREENS:
    compose(*fn()).save(f"{OUT}/{name}.png"); index.append(dict(name=name, title=title, note=note, group=group))
json.dump(index, open(f"{OUT}/index.json", "w"), ensure_ascii=False, indent=1)
print("ok", len(index), "screens ->", OUT)
