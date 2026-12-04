#!/usr/bin/env python3
"""v9: layout A applied with the three v8 critiques and the user's three decisions (2026-12-04):
  1. while playing, a tap on an item only names it; equipping is a DRAG onto a button slot
     (paused, the buttons equip directly);
  2. the Quest page becomes JOURNEY, with a plan of its own (no TMC 2x2 + long box + SLEEP/SAVE row):
     collection columns on the left, the instrument ring around the egg on the right, one key ring
     ("chaveiro") across the bottom;
  3. no green: the primary is a darker parchment plate with a 2 px dark border, and focus is the
     feather cursor everywhere (lists) or a 2 px dark ring (cells).
Also: hand-drawn chevron (the HD font has no > arrow glyph), one sprite scale per screen, data that
matches top <-> bottom, finger-size item cells (38 px), darker sea, zoom on a button, hold-to-erase
cancels if the finger leaves the file and offers Undo, On|Off segments instead of phone toggles,
the name strip in dark parchment instead of TMC's black bar.
usage: menu_mockups_v9.py <HD game dir> <fonts dir> <captures dir> <out dir>
"""
import os, sys, json, math
HERE = os.path.dirname(os.path.abspath(__file__))
_src = open(os.path.join(HERE, "menu_mockups_v8.py")).read()
exec(_src.split("\nindex = []")[0])
from PIL import Image, ImageDraw
SCREENS.clear()
TXT2 = (108, 68, 46, 255)                        # secondary text, >= 4.5:1 on ROW
G9 = "v9 · jogo (tela de baixo)"
G9S = "v9 · Settings"
G9P = "v9 · Player Select"

STRIP_FILL = DEEP                                  # dark parchment, not TMC's black bar
PRIMARY = (206, 176, 138, 255)                     # ORN: darker parchment, no accent colour

def chevron(im, x, cy, col=TXT):
    """Hand-drawn > (3x5 per stroke, 2 px thick): the HD font has no arrow glyph."""
    d = ImageDraw.Draw(im)
    for k in range(4):
        d.rectangle((x + k, cy - 3 + k, x + k + 1, cy - 3 + k), fill=col)
        d.rectangle((x + k, cy + 3 - k, x + k + 1, cy + 3 - k), fill=col)

def feather(im, box):
    """The one focus cursor: the feather, inside the left end of the focused row."""
    x0, y0, x1, y1 = [int(v) for v in box]
    im.alpha_composite(FAIRY, (x0 + 4, (y0 + y1) // 2 - FAIRY.height // 2))
sel_mark = feather

def focus_cell(im, x, y, size=32):
    d = ImageDraw.Draw(im); d.rectangle((x - 2, y - 2, x + size + 1, y + size + 1), outline=DARK); d.rectangle((x - 1, y - 1, x + size, y + size), outline=DARK)

def disc_cell(im, cx, cy, spr, got, focus=False, r=14):
    d = ImageDraw.Draw(im)
    if focus:
        d.ellipse((cx - r - 3, cy - r - 3, cx + r + 2, cy + r + 2), fill=DARK)
        d.ellipse((cx - r, cy - r, cx + r - 1, cy + r - 1), fill=SEL)
    else:
        d.ellipse((cx - r - 1, cy - r - 1, cx + r, cy + r), fill=EDGE if got else ORN)
        d.ellipse((cx - r, cy - r, cx + r - 1, cy + r - 1), fill=ROW)
        d.arc((cx - r, cy - r, cx + r - 1, cy + r - 1), 200, 340, fill=DEEP)
    _paste_c(im, spr if got else silhouette(spr), (cx - r, cy - r, cx + r - 1, cy + r - 1))

def draw_strip(bot):
    shape(bot, STRIP, 3, STRIP_FILL, outline=DARK, hl=EDGE)

def strip_mid(bot, g):
    if isinstance(g, str): g = group([("t", g, PAGE)])
    put(bot, g, STRIP)

def page_buttons(bot, left, right, hint_l=None, hint_r=None):
    for side, it, hint in ((0, left, hint_l), (1, right, hint_r)):
        if not it: continue
        box = PAGEBTN[side]; x0, y0, x1, y1 = box
        shape(bot, box, 4, ROW, outline=DARK, hl=ROW_HI); ImageDraw.Draw(bot).rectangle((x0 + 2, y1 - 3, x1 - 2, y1 - 1), fill=BTN_LIP)
        ic, name = it; parts = ([("icon", ic)] if ic is not None else []) + [("t", name, TXT)]
        inner = (x0 + 12, y0, x1 - 2, y1) if side == 0 else (x0 + 2, y0, x1 - 12, y1)
        put(bot, group(parts, 4), (inner[0], y0 + 2, inner[2], y1 - 15))            # same name line on both buttons
        if hint:
            hg = group([("g", hint, INK, WHITE)]) if len(hint) == 1 else group([("t", hint, DEEP)])
            put(bot, hg, (inner[0], y1 - 17, inner[2], y1 - 5))
        d = ImageDraw.Draw(bot); ay = (y0 + y1) // 2 - 1
        for k in range(5):
            if side == 0: d.line((x0 + 7 + k, ay - k, x0 + 7 + k, ay + k), fill=TXT)
            else: d.line((x1 - 7 - k, ay - k, x1 - 7 - k, ay + k), fill=TXT)
        touch(box, f"page {name}")

def mid_button(bot, lab, g="START"):
    x0, y0, x1, y1 = STRIP
    shape(bot, (x0 - 1, y0 - 1, x1 + 1, y1 + 1), 5, EDGE, outline=EDGE)
    shape(bot, STRIP, 4, PRIMARY, outline=DARK, hl=(222, 196, 158, 255))
    d = ImageDraw.Draw(bot); d.rectangle((x0 + 1, y0 + 1, x1 - 1, y1 - 1), outline=DARK)        # 2 px border = primary
    d.rectangle((x0 + 3, y1 - 4, x1 - 3, y1 - 2), fill=DEEP)
    put(bot, group([("g", g, INK, WHITE), ("t", lab, TXT, HD)], 5), (x0, y0, x1, y1 - 3)); touch(STRIP, f"mid {lab}")

def segmented(bot, box, opts, on, sel=False):
    x0, y0, x1, y1 = box; n = len(opts); w = (x1 - x0 + 1) // n
    inset(bot, box)
    for k, o in enumerate(opts):
        sx0 = x0 + k * w; sx1 = x1 if k == n - 1 else sx0 + w - 1
        if k == on:
            shape(bot, (sx0 + 1, y0 + 1, sx1 - 1, y1 - 1), 2, (252, 246, 230, 255), outline=DARK)
            ImageDraw.Draw(bot).rectangle((sx0 + 2, y0 + 2, sx1 - 2, y1 - 2), outline=DARK)
        elif k: ImageDraw.Draw(bot).line((sx0, y0 + 4, sx0, y1 - 4), fill=EDGE)
        put(bot, group([("t", o, TXT if k == on else TXT2)]), (sx0, y0, sx1, y1))
        touch((sx0, y0 - 4, sx1, y1 + 4), f"seg {o}")

PAGES_TMC = [("Items", "sword1"), ("Journey", "instrument0"), ("Map", "dmap")]
def tmc_frame(bot, page, select_hint=True):
    parchment(bot, FR, corners=True)
    t = PAGES_TMC[page][0].upper(); w = HD.width(t) + 30
    shape(bot, (4, 3, 4 + w, 25), 3, ROW, outline=DARK, hl=ROW_HI)
    bot.alpha_composite(IT[PAGES_TMC[page][1]], (9, 6)); text(bot, t, 25, 0, TXT, HD, vcenter=14)
    l, r = PAGES_TMC[(page - 1) % 3], PAGES_TMC[(page + 1) % 3]
    page_buttons(bot, (IT[l[1]], l[0]), (IT[r[1]], r[0]), None, "SELECT" if select_hint else None)
    draw_strip(bot)

# ================================================================ JOURNEY (was Quest)
def tall_cell(bot, box, spr, val, got=True):
    inset(bot, box); x0, y0, x1, y1 = box
    _paste_c(bot, spr if got else silhouette(spr), (x0, y0, x1, y1 - 14))
    label(bot, val, (x0 + x1) // 2, y1 - 9, TXT, align="c"); touch(box, "cell")

def journey_bottom(paused=True, focus=0):
    s = SAVES[0]; bot = Image.new("RGBA", (BW, BH), BG_IN); tmc_frame(bot, 1)
    # left: what you collect, as columns (heart pieces + shells stacked, leaves column, songs column)
    tall_cell(bot, (16, 32, 71, 89), IT["heartMeter"], "2/4")
    tall_cell(bot, (16, 94, 71, 151), IT["shell"], "7")
    inset(bot, (76, 32, 109, 151))                                                  # golden leaves: 5 marks
    for k in range(5):
        spr = IT["goldLeaf"]; got = k < 3; _paste_c(bot, spr if got else silhouette(spr), (76, 34 + k * 21, 109, 53 + k * 21))
    touch((76, 32, 109, 151), "golden leaves")
    inset(bot, (114, 32, 155, 151))                                                 # songs: who taught you
    for k, (n, got) in enumerate([("ocarina1", True), ("ocarina2", False), ("ocarina3", False)]):
        _paste_c(bot, IT[n] if got else silhouette(IT[n]), (114, 34 + k * 39, 155, 70 + k * 39))
    touch((114, 32, 155, 151), "songs")
    # right: the instruments around the egg
    cx, cy, R = 236, 92, 44
    ImageDraw.Draw(bot).ellipse((cx - R - 17, cy - R - 17, cx + R + 16, cy + R + 16), fill=ROW, outline=ORN)
    egg(bot, cx, cy)
    for k in range(8):
        a = -math.pi / 2 + k * math.pi / 4; x, y = round(cx + R * math.cos(a)), round(cy + R * math.sin(a))
        disc_cell(bot, x, y, IT[f"instrument{k}"], s["inst"][k], focus=(k == focus and paused))
        touch((x - 16, y - 16, x + 15, y + 15), f"instrument {k}")
    # bottom: one key ring across the width: dungeon keys | key items
    inset(bot, (16, 157, 153, 188))
    for k, (n, _, got) in enumerate(KEYS):
        x = 20 + k * 26; _paste_c(bot, IT[n] if got else silhouette(IT[n]), (x, 159, x + 23, 186))
    touch((16, 157, 153, 188), "dungeon keys")
    for k, (n, got) in enumerate([("potion", True), ("trade3", True), ("flippers", False)]):
        x = 160 + k * 49; box = (x, 157, x + 44, 188); inset(bot, box)
        _paste_c(bot, IT[n] if got else silhouette(IT[n]), box); touch(box, n)
    strip_mid(bot, group([("g", "START", PAGE, INK), ("t", "Resume", PAGE)], 4) if paused else "Mabe Village")
    if paused: touch(STRIP, "strip: resume")
    return bot

def journey_top():
    s = SAVES[0]; top = top_dim("inv_armed", a=170); parchment(top, (12, 8, TW - 13, TH - 7))
    banner(top, "JOURNEY", TW / 2, 14); meander(top, 28, 372, 40)
    label(top, "Instruments of the Sirens", 28, 55, TXT2); label(top, "3 of 8", 200, 55, TXT, align="r")
    for k in range(8):
        y = 72 + k * 17; got = s["inst"][k]; spr = IT[f"instrument{k}"]
        if k == 0: shape(top, (25, y - 8, 202, y + 8), 2, SEL, outline=DARK)
        top.alpha_composite(spr if got else silhouette(spr), (30, y - spr.height // 2))
        label(top, INSTR[k] if got else "? ? ?", 52, y, TXT if got else TXT2); label(top, f"Lv {k + 1}", 198, y, TXT2, align="r")
    x0, x1 = 218, 372
    label(top, "Dungeon Keys", x0, 55, TXT2); label(top, "2 of 5", x1, 55, TXT, align="r")
    label(top, "Tail Key, Slime Key", x0, 70, TXT)
    label(top, "Key Items", x0, 90, TXT2); label(top, "Medicine", x0, 105, TXT); label(top, "Trade: Bananas", x0, 119, TXT)
    label(top, "Collection", x0, 139, TXT2)
    for k, (a, b) in enumerate([("Heart Pieces", "2 of 4"), ("Secret Shells", "7 (next: 10)"), ("Golden Leaves", "3 of 5"), ("Songs", "1 of 3")]):
        y = 154 + k * 15; label(top, a, x0, y, TXT); label(top, b, x1, y, TXT2, align="r")
    meander(top, 28, 372, 208); label(top, "Full Moon Cello, from Tail Cave, Level 1.", TW // 2, 220, TXT, align="c")
    return top

@screen("journey", "Journey · pausa", "A antiga Quest, com nome e planta próprios. À esquerda, o que se coleciona, em colunas: pedaços de coração e conchas empilhados, a coluna das 5 folhas e a coluna das canções (o rosto de quem ensinou: Marin, Manbo, Mamu). À direita, os 8 instrumentos em volta do ovo. Embaixo, um chaveiro na largura toda: as 5 chaves de dungeon e os itens-chave (remédio, item de troca, nadadeiras). Uma escala só (1×). Os dados batem com a ficha de cima. Foco = anel escuro de 2 px, sem verde.", G9)
def v_journey(): return journey_top(), journey_bottom()

# ================================================================ Items: finger-size cells, drag to equip
SLOT9 = {"L": (12, 34), "R": (62, 34), "X": (37, 72), "Y": (12, 110), "A": (62, 110), "B": (37, 148)}
GRID9 = lambda i: (104 + (i % 5) * 41, 36 + (i // 5) * 50)

def items_bottom(paused=False, drag=None):
    bot = Image.new("RGBA", (BW, BH), BG_IN); tmc_frame(bot, 0)
    for g, (x, y) in SLOT9.items():
        n = EQUIP[g]; item_cell(bot, x, y, n, COUNT.get(n), LEVEL.get(n), size=36, badge=g); touch((x, y, x + 35, y + 35), f"slot {g}")
    for i, n in enumerate(INV):
        x, y = GRID9(i)
        if drag and n == drag[0]: inset(bot, (x, y, x + 37, y + 37)); bot.alpha_composite(tint(IT[n], ORN), (x + 19 - IT[n].width // 2, y + 19 - IT[n].height // 2)); touch((x, y, x + 37, y + 37), f"item {n}"); continue
        item_cell(bot, x, y, n, COUNT.get(n), LEVEL.get(n), size=38, focus=(i == 0 and not drag)); touch((x, y, x + 37, y + 37), f"item {n}")
    if drag:
        n, g = drag; sx, sy = SLOT9[g]; d = ImageDraw.Draw(bot)
        for k in range(3): d.rectangle((sx - 3 + k, sy - 3 + k, sx + 38 - k, sy + 38 - k), outline=DARK if k != 1 else PAGE)
        ghost = big(IT[n]); gx, gy = sx + 18 - ghost.width // 2, sy + 18 - 22 - ghost.height
        sh = tint(ghost, DEEP); bot.alpha_composite(sh, (gx + 1, gy + 1)); bot.alpha_composite(ghost, (gx, gy))
        strip_mid(bot, group([("t", "Drop on", PAGE), ("g", g, PAGE, INK), ("t", ": swaps Bow", PAGE)], 3))
    elif paused: strip_mid(bot, group([("g", "START", PAGE, INK), ("t", "Resume", PAGE)], 4)); touch(STRIP, "strip: resume")
    else: strip_mid(bot, "Hookshot")
    return bot

@screen("items_play", "Items · jogando (toque só mostra)", "Com o jogo correndo, um toque num item só foca e põe o nome na faixa: um esbarrão nunca troca o equipamento. Casas maiores, do tamanho do dedo: grade 5×3 de 38 px e o losango dos 6 botões com 36 px, à esquerda. Saiu a linha de consumíveis, que repetia as contagens das casas L, R e Y.", G9)
def v_items_play(): return Image.open(f"{CAP}/inv_armed.png").convert("RGBA").crop((0, 0, TW, TH)), items_bottom()

@screen("items_drag", "Items · arrastando para equipar", "Equipar durante o jogo é arrastar: o item vira um fantasma sob o dedo (em 2×, com sombra), a casa vazia fica marcada, e a casa de destino ganha um anel duplo. Soltar fora de uma casa cancela. A faixa diz o que acontece ao soltar.", G9)
def v_items_drag(): return Image.open(f"{CAP}/inv_armed.png").convert("RGBA").crop((0, 0, TW, TH)), items_bottom(drag=("hookshot", "Y"))

@screen("items_paused", "Items · pausa (D-pad e botões)", "Pela pausa → Items: o D-pad anda pela grade e passa para o losango pela esquerda. Apertar X Y A B L R equipa o item focado direto, porque o jogo está parado. Em cima, a ficha do item. Só START retoma (ou tocar a faixa): o Ⓑ aqui equipa na casa B. O SELECT continua trocando de página.", G9)
def v_items_paused():
    top = top_dim("inv_armed", a=150); P = (40, 30, 360, 216); parchment(top, P)
    banner(top, "HOOKSHOT", TW / 2, 38); meander(top, 56, 344, 64)
    inset(top, (56, 76, 87, 107)); _paste_c(top, IT["hookshot"], (56, 76, 87, 107))
    label(top, "Fires a chain that pulls you to what it hits", 98, 84, TXT)
    label(top, "and grabs items that are out of reach.", 98, 98, TXT)
    meander(top, 56, 344, 120)
    for k, (a, b) in enumerate([("Found in", "Catfish's Maw, Level 5"), ("Now on", "no button")]):
        y = 136 + k * 16; label(top, a, 56, y, TXT2); label(top, b, 344, y, TXT, align="r")
    put_at(top, group([("t", "Press", TXT2)] + [("g", g, INK, WHITE) for g in "XYABLR"] + [("t", "to equip it.", TXT2)], 3), TW // 2, 196, "c")
    return top, items_bottom(paused=True)

# ================================================================ Map: darker sea, zoom on a button
SEA_D = (36, 52, 104, 255)
@screen("map_island", "Map · ilha", "O mar ficou escuro, para não brigar com o jogo em cima. A lupa no canto da janela (Ⓨ com o jogo pausado, ou toque duplo no lugar) aproxima; tocar no Link recentraliza. Um toque marca a região e põe o nome na faixa; depois de 3 s a faixa volta ao lugar atual.", G9)
def v_map_island():
    top = Image.open(f"{CAP}/map.png").convert("RGBA").crop((0, 0, TW, TH))
    bot = Image.new("RGBA", (BW, BH), BG_IN); tmc_frame(bot, 2)
    W2 = (14, 32, 305, 187); shape(bot, W2, 2, SEA_D, outline=DARK)
    d = ImageDraw.Draw(bot)
    for y in range(W2[1] + 3, W2[3] - 1, 4):
        for x in range(W2[0] + 3 + (y // 4 % 2) * 2, W2[2] - 1, 4): d.point((x, y), fill=(255, 255, 255, 28))
    isl = island_img(); ix, iy = W2[0] + 1 + (W2[2] - W2[0] - 1 - isl.width) // 2 - 12, W2[1] + 1 + (W2[3] - W2[1] - 1 - isl.height) // 2
    d.rectangle((ix - 2, iy - 2, ix + isl.width + 1, iy + isl.height + 1), outline=DARK)
    bot.alpha_composite(isl, (ix, iy)); c, r = LINK_CELL
    ring(bot, (ix + c * 10, iy + r * 9, ix + c * 10 + 9, iy + r * 9 + 8))
    touch((ix, iy, ix + isl.width - 1, iy + isl.height - 1), "map")
    zb = (W2[2] - 37, W2[3] - 37, W2[2] - 4, W2[3] - 4)                              # zoom plate, 34x34
    shape(bot, zb, 3, ROW, outline=DARK, hl=ROW_HI); dz = ImageDraw.Draw(bot)
    cx, cy = zb[0] + 15, zb[1] + 14
    dz.ellipse((cx - 7, cy - 7, cx + 6, cy + 6), outline=TXT, width=2); dz.line((cx + 5, cy + 5, cx + 10, cy + 10), fill=TXT, width=3)
    dz.rectangle((cx - 3, cy - 1, cx + 2, cy), fill=TXT); dz.rectangle((cx - 1, cy - 3, cx, cy + 2), fill=TXT)
    btn_glyph(bot, "Y", zb[2] - 12, zb[3] - 12); touch(zb, "zoom")
    strip_mid(bot, "Mabe Village")
    return top, bot

@screen("map_dungeon", "Map · dungeon", "Andares de 34 px com 2 px entre eles; o Link e a caveira do chefe ganharam recuo dentro da coluna. Embaixo, os itens da dungeon: tocar no mapa (o único que é botão) abre a ilha, e de lá a página volta para a dungeon. Exemplo com 3 andares (Eagle's Tower).", G9)
def v_map_dungeon():
    top = Image.open(f"{CAP}/dungeon.png").convert("RGBA").crop((0, 0, TW, TH))
    bot = Image.new("RGBA", (BW, BH), BG_IN); tmc_frame(bot, 2)
    inset(bot, (14, 32, 101, 150))
    for k, f in enumerate(["3F", "2F", "1F"]):
        y = 38 + k * 36; on = f == "1F"
        shape(bot, (38, y, 79, y + 33), 2, SEL if on else ROW, outline=DARK if on else EDGE)
        text(bot, f, 59, 0, TXT if on else TXT2, HD, align="c", vcenter=y + 17); touch((38, y, 79, y + 33), f"floor {f}")
        if on: pt = link_sprite("green"); bot.alpha_composite(pt, (20, y + 17 - pt.height // 2))
    bot.alpha_composite(BOSS, (84, 38 + 17 - BOSS.height // 2))
    box = (14, 155, 49, 188); shape(bot, box, 3, ROW, outline=DARK, hl=ROW_HI); _paste_c(bot, IT["dmap"], box); touch(box, "map -> island")
    for k, (n, got) in enumerate([("compass", True), ("stonebeak", False)]):
        x = 54 + k * 24; _paste_c(bot, IT[n] if got else silhouette(IT[n]), (x, 155, x + 21, 188))
    NAVY = (40, 48, 80, 255); shape(bot, (106, 32, 305, 188), 2, NAVY, outline=DARK)
    cols = [c for c, r in DUNGEON]; rows_ = [r for c, r in DUNGEON]
    gw, gh = (max(cols) - min(cols) + 1) * 16, (max(rows_) - min(rows_) + 1) * 16
    ox = 106 + (200 - gw) // 2 - min(cols) * 16; oy = 34 + (154 - gh) // 2 - min(rows_) * 16
    for (c, r), kind in DUNGEON.items():
        x, y = ox + c * 16, oy + r * 16; visited = "v" in kind
        shape(bot, (x, y, x + 13, y + 13), 2, (176, 184, 216, 255) if visited else (88, 96, 140, 255), outline=(24, 28, 52, 255))
        if "c" in kind: _paste_c(bot, CHEST if not visited else tint(CHEST, (120, 128, 168, 255)), (x, y, x + 13, y + 13))
        if kind == "b": _paste_c(bot, BOSS, (x, y, x + 13, y + 13))
    lx, ly = ox + 3 * 16, oy + 5 * 16; ring(bot, (lx - 1, ly - 1, lx + 14, ly + 14))
    bot.alpha_composite(IT["smallkey"], (276, 38)); label(bot, "x2", 298, 44, PAGE, align="r")
    strip_mid(bot, "Eagle's Tower, Level 7")
    return top, bot

# ================================================================ Settings
def set_row(bot, i, name, kind, val=None, sel=False, indent=0, disabled=False, warn=False):
    y = ROWS_Y0 + i * (ROW_H + ROW_GAP); box = (14 + indent, y, LIST_R, y + ROW_H - 1); cy = y + 15
    if disabled: shape(bot, box, 3, ROW, outline=EDGE); touch(box, name + " (why?)")
    else: strip_sel(bot, box, sel); touch(box, name)
    if sel: feather(bot, box)
    if indent:
        d = ImageDraw.Draw(bot); d.line((14 + indent // 2, y - ROW_GAP, 14 + indent // 2, cy), fill=EDGE); d.line((14 + indent // 2, cy, 14 + indent - 2, cy), fill=EDGE)
    label(bot, name, 30 + indent, cy, EDGE if disabled else TXT)
    VR = LIST_R - 8
    if kind == "toggle": segmented(bot, (VR - 96, y + 4, VR, y + ROW_H - 5), ["Off", "On"], 1 if val else 0, sel)
    elif kind == "seg": segmented(bot, (VR - 170, y + 4, VR, y + ROW_H - 5), val[0], val[1], sel)
    elif kind == "sub": label(bot, val or "", VR - 10, cy, TXT2, align="r"); chevron(bot, VR - 4, cy)
    elif kind == "text": label(bot, val, VR, cy, EDGE if disabled else TXT, align="r")

CHEST_ICON = CHEST
def set_icon(pk, col):
    return CHEST_ICON if pk == "cheats" else page_icon(pk, col)

def settings_bottom(pk, rows, first=0, total=None, sub=None, back=None, mid="Done", mid_g="START"):
    bot = Image.new("RGBA", (BW, BH), BG_IN); parchment(bot, FR, corners=True)
    i = [p for p, _ in SET7].index(pk)
    plate(bot, set_icon(pk, TXT), SET7[i][1].upper(), f"> {sub}" if sub else None)
    if sub:                                                     # the font has no >: draw it over the plate's '>'
        pass
    for k, r in enumerate(rows): set_row(bot, k, *r)
    total = total or len(rows)
    if total > len(rows): scrollbar(bot, 292, ROWS_Y0, 172, first, len(rows), total); touch((282, ROWS_Y0, 313, 172), "scrollbar (drag)", (292, ROWS_Y0, 297, 172))
    if back: page_buttons(bot, back, None, "B")
    else:
        pl, pr = SET7[(i - 1) % 7], SET7[(i + 1) % 7]
        page_buttons(bot, (set_icon(pl[0], DEEP), pl[1]), (set_icon(pr[0], DEEP), pr[1]), "L", "R")
    mid_button(bot, mid, mid_g)
    return bot

def plate(bot, icon, t, sub=None):
    """Page plate; a sub like '> Customize' gets a hand-drawn chevron instead of the missing glyph."""
    subt = sub[2:] if sub and sub.startswith("> ") else sub
    w = HD.width(t) + 30 + ((SM.width(subt) + 16) if subt else 0)
    shape(bot, (4, 3, 4 + w, 25), 3, ROW, outline=DARK, hl=ROW_HI)
    bot.alpha_composite(icon, (9, 14 - icon.height // 2)); text(bot, t, 25, 0, TXT, HD, vcenter=14)
    if subt:
        x = 25 + HD.width(t) + 5
        if sub.startswith("> "): chevron(bot, x, 14, TXT2); x += 8
        label(bot, subt, x, 15, TXT2)

def set_top(title, icon, lines, extra=None, warn=None, base="dungeon"):
    top = top_dim(base, a=150); P = (40, 44, 360, 232); parchment(top, P)
    banner(top, title, TW / 2, 52); meander(top, 56, 344, 78)
    inset(top, (56, 88, 75, 107), lit=True); _paste_c(top, icon, (56, 88, 75, 107))
    for k, (t, c) in enumerate(lines): label(top, t, 84, 94 + k * 14, c)
    y = 94 + len(lines) * 14 + 6
    if warn:
        shape(top, (56, y, 344, y + 21), 3, (236, 200, 184, 255), outline=ACC["red"][0]); label(top, warn, TW // 2, y + 10, ACC["red"][2], align="c"); y += 28
    meander(top, 56, 344, y); y += 14
    for k, (a, b) in enumerate(extra or []):
        label(top, a, 56, y + k * 15, TXT2); label(top, b, 344, y + k * 15, TXT, align="r")
    return top

@screen("set_cheats", "Settings › Cheats", "Os interruptores de celular saíram: cada linha tem o mesmo seletor Off | On da Camera, com metades de 48 px. O foco é a pena, dentro da ponta esquerda da linha (o cursor único do jogo). DONE é o primário: pergaminho mais escuro e borda de 2 px, sem verde. O ícone da página virou um baú.", G9S)
def v_set_cheats():
    top = set_top("HAVE ALL ITEMS", IT["sword2"],
                  [("Every equippable item, at its highest tier.", TXT), ("Turning it off gives back only what you found.", TXT2)],
                  [("Sword, Shield, Bracelet", "L-1 to L-2"), ("Bombs, Powder, Arrows", "30, 20, 30"), ("Cheats on in this file", "1 (Infinite Rupees)")],
                  warn="Cheats mark this save with a CHEATS seal.")
    rows = [(n, "toggle", v, n == "Have All Items") for n, v in CHEATS[4:]]
    return top, settings_bottom("cheats", rows, first=4, total=8)

@screen("set_cheats_confirm", "Cheats › ligar Have All Items", "Toque simples (é reversível). Ⓐ Turn on no meio; à esquerda, Ⓑ Leave off. START também deixa desligado, para quem aperta START por hábito ao sair do Settings. A frase que só dizia 'a lista está em cima' saiu.", G9S)
def v_set_cheats_confirm():
    top = top_dim("dungeon", a=150); P = (40, 44, 360, 232); parchment(top, P)
    banner(top, "HAVE ALL ITEMS", TW / 2, 52); meander(top, 56, 344, 78)
    label(top, "These go into your bag now:", 56, 92, TXT2)
    for k, n in enumerate(["sword2", "mirror shield", "stonelifter", "hookshot", "magicRod", "pegasusBoots", "ocarina", "feather", "shovel", "boomerang", "bow", "bomb", "powder"]):
        x = 56 + k * 22; inset(top, (x, 100, x + 19, 119)); _paste_c(top, IT[n], (x, 100, x + 19, 119))
    for k, (a, b) in enumerate([("Sword, Shield, Bracelet", "L-1 to L-2"), ("Bombs, Powder, Arrows", "30, 20, 30"), ("Your button slots", "kept")]):
        y = 134 + k * 14; label(top, a, 56, y, TXT2); label(top, b, 344, y, TXT, align="r")
    meander(top, 56, 344, 180)
    label(top, "Turn it off later and you get back only", TW // 2, 196, TXT, align="c")
    label(top, "the items you found yourself.", TW // 2, 210, TXT, align="c")
    bot = Image.new("RGBA", (BW, BH), BG_IN); parchment(bot, FR, corners=True)
    plate(bot, set_icon("cheats", TXT), "CHEATS", "> Have All Items")
    label(bot, "Turn it on?", BW // 2, 104, TXT, HD, "c")
    page_buttons(bot, (None, "Leave off"), None, "B")
    mid_button(bot, "Turn on", "A")
    return top, bot

@screen("set_camera", "Settings › Camera", "A seta da subpágina agora é desenhada à mão (antes caía num coração). A ficha de cima ficou baixa (2 linhas), para o jogo aparecer quase todo. A linha desligada diz por quê ('Classic only') e, tocada, explica em cima.", G9S)
def v_set_camera():
    top = Image.open(f"{CAP}/dungeon.png").convert("RGBA").crop((0, 0, TW, TH))
    parchment(top, (20, 192, TW - 21, 232))
    label(top, "Type: Custom Camera. Each kind of place picks Modern or Classic.", 34, 205, TXT)
    label(top, "This room is a dungeon: Classic (the screen moves room by room).", 34, 219, TXT2)
    rows = [("Type", "seg", (["Modern", "Classic", "Custom"], 2), True), ("Customize Camera", "sub", "8 areas", False, 16),
            ("Map Discovery Fog", "toggle", True, False), ("Classic Border", "text", "Classic only", False, 0, True)]
    return top, settings_bottom("camera", rows, first=0, total=14)

@screen("set_camera_custom", "Camera › Customize", "Subpágina: Ⓑ Camera volta (a dica Ⓑ está no botão), L/R não fazem nada aqui, para ninguém sair da subpágina sem querer. O segmento escolhido tem borda dupla escura e continua visível na linha focada.", G9S)
def v_set_camera_custom():
    top = set_top("DUNGEONS", IT["dkey1"],
                  [("Modern: the camera follows Link smoothly.", TXT2), ("Classic: the screen moves room by room, like the GB.", TXT)],
                  [("Now", "Classic"), ("Default", "Modern"), ("Areas on Classic", "4 of 8")])
    rows = [(n, "seg", (["Modern", "Classic"], v), n == "Dungeons") for n, v in AREAS[1:5]]
    return top, settings_bottom("camera", rows, first=1, total=8, sub="Customize", back=(set_icon("camera", DEEP), "Camera"))

# ================================================================ Player Select (footer B)
def select_top(mode=None, s=None):
    s = s or SAVES[0]; top = card_top()
    red = ACC["red"][0]
    if mode == "erased":
        banner(top, "FILE 1", TW / 2, 16); meander(top, 40, 360, 42)
        portrait(top, 40, 60, empty=True)
        label(top, "This file is empty now.", 84, 68, TXT)
        label(top, "Undo brings Link's file back while you stay", 84, 86, TXT2)
        label(top, "on this screen. Leaving makes it final.", 84, 100, TXT2)
        return top
    banner(top, s["name"].upper(), TW / 2, 16); meander(top, 40, 360, 42)
    save_card(top, 40, 56, 320, s); gear_line(top, 40, 104, s)
    instruments_block(top, 168, 360, 104, s); meander(top, 40, 360, 146)
    place_line(top, 40, 360, 166, "Mabe Village", "Saved 12 min ago")
    if mode == "erase":
        d = ImageDraw.Draw(top)
        for k in range(2): d.rectangle((14 + k, 10 + k, TW - 15 - k, TH - 9 - k), outline=red)
        label(top, "Keep holding to erase this file.", TW // 2, 196, (140, 36, 28, 255), align="c")
        put_at(top, group([("t", "Or hold", TXT2), ("g", "A", INK, WHITE), ("t", "for 1 second. Let go to stop.", TXT2)], 3), TW // 2, 214, "c")
    return top

def select_bottom(mode=None, hold=None, erased=False):
    bot = Image.new("RGBA", (BW, BH), BG_IN); parchment(bot, (4, 4, BW - 5, BH - 5), corners=False)
    saves = [None, SAVES[1], None] if erased else SAVES
    red = ACC["red"][0]
    for i, sv in enumerate(saves):
        y = 12 + i * 50; sel = i == 0; box = (32, y, COL_R, y + 43)
        off = mode == "erase" and sv is None
        if off: shape(bot, box, 3, ROW, outline=EDGE)
        else: strip_sel(bot, box, sel)
        if mode == "erase" and sv:
            if sel and hold is not None:
                fx = box[0] + 1 + int((box[2] - box[0] - 2) * hold)
                face = Image.new("RGBA", bot.size); shape(face, box, 3, (236, 170, 156, 255), outline=red)
                bot.alpha_composite(face.crop((0, 0, fx + 1, bot.height)), (0, 0))
                ImageDraw.Draw(bot).line((fx + 1, box[1] + 2, fx + 1, box[3] - 2), fill=red)
            ImageDraw.Draw(bot).rectangle((box[0] + 2, box[1] + 2, box[2] - 2, box[3] - 2), outline=red)
        if not off: touch(box, f"slot{i + 1}")
        nbadge(bot, i + 1, 52, y + 22, sel and not off)
        sp = link_sprite(sv["cloak"]) if sv else tint(link_sprite("green", False), ORN if off else DEEP)
        bot.alpha_composite(sp, (70, y + 22 - sp.height // 2))
        if sv: label(bot, sv["name"], 92, y + 22, TXT, HD)
        else: label(bot, ("Empty" if mode else L("main_menu_new_game", "New Game")), 92, y + 22, TXT2 if not off else EDGE)
        if sel: bot.alpha_composite(tint(FAIRY, red) if mode == "erase" else FAIRY, (14, y + 22 - FAIRY.height // 2))
    if mode == "erase":
        label(bot, "Hold a file to erase it.", BW // 2, 174, TXT, align="c")
        action(bot, (COL_L, 198, COL_L + 79, 229), "Done", "secondary", acc=None, g="B")
    elif erased:                                     # Copy/Erase stay; the notice takes the hint's place
        for k, (lab, g, acc) in enumerate([("Copy", "X", "blue"), ("Erase", "Y", "red")]):
            x = 72 + k * 92; action(bot, (x, 162, x + 83, 193), lab, "secondary", acc=acc, g=g)
        action(bot, (COL_L, 198, COL_L + 79, 229), "Title", "secondary", acc=None, g="B")
        shape(bot, (102, 198, COL_R, 229), 3, (244, 230, 206, 255), outline=EDGE)
        label(bot, "File 1 erased.", 110, 214, TXT)
        action(bot, (COL_R - 78, 198, COL_R, 229), "Undo", "secondary", acc=None, g="L")
    else:
        for k, (lab, g, acc) in enumerate([("Copy", "X", "blue"), ("Erase", "Y", "red")]):
            x = 72 + k * 92; action(bot, (x, 162, x + 83, 193), lab, "secondary", acc=acc, g=g)
        action(bot, (COL_L, 198, COL_L + 79, 229), "Title", "secondary", acc=None, g="B")
        put_at(bot, group([("g", "A", INK, WHITE), ("t", "or tap a file", TXT2)], 3), COL_R, 214, "r")
    return bot

@screen("select", "Player Select", "Rodapé B. A instrução fica só embaixo ('Ⓐ or tap a file'), com a paridade de botão; em cima, a ficha sem aviso repetido. As faixas e a fada ganharam 4 px de margem. Ⓑ Title virou placa de pergaminho como Copy e Erase.", G9P)
def v_select(): return select_top(), select_bottom()

@screen("select_erase", "Player Select · segurando para apagar", "Uma linha só embaixo ('Hold a file to erase it.'); a alternativa por botão (segurar Ⓐ) foi para a ficha de cima. A ficha não muda de layout: ganha moldura vermelha dupla e o aviso em vermelho. O número '1 s' saiu, a barra já mostra o progresso. Se o dedo sair da faixa, cancela.", G9P)
def v_select_erase(): return select_top("erase"), select_bottom("erase", 0.6)

@screen("select_erased", "Player Select · depois de apagar (Undo)", "Depois de apagar, o modo Erase sai sozinho (nada de apagar um atrás do outro). Copy e Erase continuam. Um aviso 'File 1 erased.' com Undo (toque ou Ⓛ, porque Ⓧ e Ⓨ já são Copy e Erase) fica ao lado do Title. O arquivo só é apagado de verdade ao sair da tela, começar um jogo ou tocar no slot vazio. Em cima, a ficha explica isso.", G9P)
def v_select_erased(): return select_top("erased"), select_bottom(erased=True)

index = []
for name, title, note, group_, fn in SCREENS:
    TOUCH.clear(); im = compose(*fn())
    im.save(f"{OUT}/{name}.png")
    small, gap, pair = audit()
    index.append(dict(name=name, title=title, note=note, group=group_, touch_boxes=len(TOUCH), under_32=small, min_drawn_gap=gap, gap_pair=pair))
    print(f"{name:18s} touch {len(TOUCH):2d}  under {T}: {small or 'none'}  min gap {gap} {pair or ''}")
json.dump(index, open(f"{OUT}/index.json", "w"), ensure_ascii=False, indent=1)
print("ok", len(index), "screens ->", OUT)
