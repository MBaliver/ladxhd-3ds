#!/usr/bin/env python3
"""Beta 0.9 menus, v7: one round that applies the three v6 critiques (art, UX, originality) and the
user's notes (L/R are mappable; a place to see the key items).

Principles kept from the NFSU2 port (ideas, never its layout): a 32 px touch floor checked by an
audit, complementary screens, one skeleton, templates, button parity, direct taps, the map on the
bottom screen. Forms come from Zelda instead: the LADX "more text" arrow, the HD game's framed map
with − + side by side and the place name in its own box, Minish Cap's Quest Status tab.

Kit changes:
  * every label, glyph and group is centred on its real ink, with one rounding rule (the spare
    pixel goes right / down); labels sit on the font's cap line, so punctuation keeps its baseline
  * one meaning per colour: SEL = focus only; PILL = Ⓑ only; counters are ink; secondaries are
    raised ROW chips; disabled is flat with an EDGE outline
  * START / SELECT get their own seal glyph
  * the audit records drawn and touch boxes and the smallest drawn gap between neighbours
usage: menu_mockups_v7.py <HD game dir> <fonts dir> <captures dir> <out dir>
"""
import os, sys, json, math
HERE = os.path.dirname(os.path.abspath(__file__))
_src = open(os.path.join(HERE, "menu_mockups_v6.py")).read()
exec(_src.split("\nindex = []")[0])
from PIL import Image, ImageDraw
SCREENS.clear()

# ================================================================ audit
TOUCH = []          # (label, touch box, drawn box, group)
def touch(box, label, drawn=None, group=None):
    TOUCH.append((label, tuple(int(v) for v in box), tuple(int(v) for v in (drawn or box)), group))

def audit():
    small = [f"{l} {b[2]-b[0]+1}x{b[3]-b[1]+1}" for l, b, _, _ in TOUCH if min(b[2] - b[0] + 1, b[3] - b[1] + 1) < T]
    gap, pair = None, None
    for i in range(len(TOUCH)):
        for j in range(i + 1, len(TOUCH)):
            a, b = TOUCH[i][2], TOUCH[j][2]
            if TOUCH[i][3] and TOUCH[i][3] == TOUCH[j][3] and TOUCH[i][3].startswith("zone"): continue
            if a[0] <= b[2] and b[0] <= a[2] and a[1] <= b[3] and b[1] <= a[3]: continue   # nested zone (drag over a row)
            dx = max(0, b[0] - a[2] - 1, a[0] - b[2] - 1); dy = max(0, b[1] - a[3] - 1, a[1] - b[3] - 1)
            g = max(dx, dy)
            if gap is None or g < gap: gap, pair = g, (TOUCH[i][0], TOUCH[j][0])
    return small, gap, pair

# ================================================================ ink-true text and groups
GC = 30                                     # centre row of the group canvas
_CAP = {}
def cap_box(font):
    if font not in _CAP: _CAP[font] = ink_box(font, "H")
    return _CAP[font]

def _label(tmp, t, x, col, font, outline=None):
    a, b = cap_box(font); top = GC - (b - a - 1) // 2          # cap line centred, spare row below
    return text(tmp, t, x, top - a, col, font, outline=outline)

def _letter(ch, col, font=None):
    font = font or SM; tmp = Image.new("RGBA", (font.width(ch) + 12, 44)); text(tmp, ch, 6, 6, col, font)
    bb = tmp.getbbox(); return tmp.crop(bb)

def _paste_c(im, gl, box):
    x0, y0, x1, y1 = [int(v) for v in box]
    im.alpha_composite(gl, (x0 + (x1 - x0 + 1 - gl.width) // 2, y0 + (y1 - y0 + 1 - gl.height) // 2))

def disc(im, ch, x, y, fill=INK, col=WHITE, ring=None):
    """11x11 button disc at (x, y) with its letter centred on the letter's ink."""
    if ring: _disc(im, x - 1, y - 1, ring, ring, grow=1)
    _disc(im, x, y, fill, INK); _paste_c(im, _letter(ch, col), (x, y, x + 10, y + 10))
    return x + 11

def seal(im, word, x, y, fill=INK, col=WHITE):
    """START / SELECT: an 11 px tall seal with the word inside (the system buttons have no disc)."""
    gl = _letter(word, col); w = gl.width + 6
    shape(im, (x, y, x + w - 1, y + 10), 2, fill, outline=INK)
    _paste_c(im, gl, (x, y, x + w - 1, y + 10)); return x + w

def btn_glyph(im, g, x, y, fill=INK, col=WHITE, ring=None):
    return seal(im, g, x, y, fill, col) if len(g) > 1 else disc(im, g, x, y, fill, col, ring)

def tri_down(im, x, y, col):
    d = ImageDraw.Draw(im)
    for k, w in enumerate((7, 5, 3, 1)): d.line((x + k, y + k, x + k + w - 1, y + k), fill=col)
    return x + 7

def group(parts, gap=4):
    """Lay parts out on a canvas whose row GC is the optical centre, then crop to the ink."""
    tmp = Image.new("RGBA", (480, 2 * GC + 1)); x = 2
    for p in parts:
        k = p[0]
        if k == "g": x = btn_glyph(tmp, p[1], x, GC - 5, *p[2:])
        elif k == "icon": ic = p[1]; tmp.alpha_composite(ic, (x, GC - (ic.height - 1) // 2)); x += ic.width
        elif k == "t": x = _label(tmp, p[1], x, p[2], p[3] if len(p) > 3 else SM, p[4] if len(p) > 4 else None)
        elif k == "tri": x = tri_down(tmp, x, GC - 1, p[1])
        elif k == "arr":                                  # → drawn by hand (the font has none)
            dd = ImageDraw.Draw(tmp); dd.line((x, GC, x + 6, GC), fill=p[1]); dd.line((x + 4, GC - 2, x + 4, GC + 2), fill=p[1]); dd.line((x + 5, GC - 1, x + 5, GC + 1), fill=p[1]); x += 7
        elif k == "lr":                                   # ◀ ▶
            dd = ImageDraw.Draw(tmp); dd.polygon([(x, GC), (x + 3, GC - 3), (x + 3, GC + 3)], fill=p[1]); dd.polygon([(x + 10, GC), (x + 7, GC - 3), (x + 7, GC + 3)], fill=p[1]); x += 11
        elif k == "sp": x += p[1] - gap
        x += gap
    bb = tmp.getbbox(); return tmp.crop((bb[0], 0, bb[2], tmp.height)) if bb else tmp.crop((0, 0, 1, 1))

def put(im, g, box, align="c"):
    x0, y0, x1, y1 = [int(v) for v in box]; cy = y0 + (y1 - y0) // 2
    x = x0 + (x1 - x0 + 1 - g.width) // 2 if align == "c" else (x0 if align == "l" else x1 - g.width + 1)
    im.alpha_composite(g, (x, cy - GC)); return x, x + g.width - 1

def put_at(im, g, x, cy, align="l"):
    x = int(x) - (g.width if align == "r" else (g.width - 1) // 2 if align == "c" else 0)
    im.alpha_composite(g, (x, int(cy) - GC)); return x

def ink_text(im, t, cx, cy, col, font=None, outline=None):
    put_at(im, group([("t", t, col, font or SM, outline)]), math.floor(cx), math.floor(cy), "c")

def glyph_btn(im, ch, x, cy, fill=INK, ring=None):      # kit compatibility (tabs_row shoulders)
    return btn_glyph(im, ch, x, int(cy) - 5, fill, WHITE if fill != WHITE else INK, ring) + 3

def label(im, t, x, cy, col=TXT, font=None, align="l"):
    return put_at(im, group([("t", t, col, font or SM)]), x, cy, align)

# ================================================================ controls: one look per level
BTN_LIP = EDGE
def action(im, box, lab, level, acc="green", icon=None, g=None, hold=None, disabled=False):
    x0, y0, x1, y1 = [int(v) for v in box]
    touch(box, f"{level}:{lab}")
    if level == "primary":
        fill, hi, lo = ACC[acc]
        if hold is not None:                         # 1 s hold: the face fills from the left
            shape(im, box, 4, lo, outline=DARK)
            fx = x0 + 1 + int((x1 - x0 - 2) * hold)
            face = Image.new("RGBA", im.size); shape(face, box, 4, fill, outline=DARK, hl=hi)
            im.alpha_composite(face.crop((0, 0, fx + 1, im.height)), (0, 0))
            ImageDraw.Draw(im).line((fx + 1, y0 + 2, fx + 1, y1 - 3), fill=hi)
        else:
            shape(im, box, 4, fill, outline=DARK, hl=hi)
            d = ImageDraw.Draw(im); d.rectangle((x0 + 2, y1 - 3, x1 - 2, y1 - 1), fill=lo); d.line((x0 + 4, y0 + 2, x1 - 4, y0 + 2), fill=hi)
        put(im, group([("g", g or "A", WHITE, INK), ("t", lab, WHITE, HD, lo)]), (x0, y0, x1, y1 - 2))
    elif level == "secondary":
        if disabled:
            shape(im, box, 3, ROW, outline=EDGE)
            parts = ([("g", g, ORN, ROW)] if g else []) + ([("icon", tint(icon, ORN))] if icon is not None else []) + [("t", lab, TXT2)]
            put(im, group(parts, 3), box); return
        shape(im, box, 3, ROW, outline=DARK, hl=ROW_HI)
        ImageDraw.Draw(im).rectangle((x0 + 2, y1 - 2, x1 - 2, y1 - 1), fill=BTN_LIP)
        parts = ([("g", g, INK, WHITE, ACC["red"][0] if acc == "red" and hold is not None else None)] if g else [])
        if icon is not None: parts.append(("icon", tint(icon, ACC[acc][0]) if acc else icon))
        parts.append(("t", lab, TXT))
        put(im, group(parts, 3), (x0, y0, x1, y1 - 2))
    else:                                            # tertiary: Ⓑ plate, flat (no light rim)
        shape(im, box, 3, PILL, outline=DARK)
        ImageDraw.Draw(im).rectangle((x0 + 2, y1 - 2, x1 - 2, y1 - 1), fill=DARK)
        put(im, group([("g", g or "B", WHITE, INK), ("t", lab, PAGE)], 4), (x0, y0, x1, y1 - 2))

COL_L, COL_R = 16, 303                               # one content column on every bottom screen
def bar_w(lab, g="B"): return max(56, 12 + (11 if len(g) == 1 else SM.width(g) + 6) + 4 + SM.width(lab) + 12)
def action_bar(im, back="Back", secondary=(), primary=None, primary_acc="green", primary_g="A", back_g="B", hold=None):
    x = COL_L
    if back: w = bar_w(back, back_g); action(im, (x, BAR_Y, x + w - 1, BAR_Y + BAR_H - 1), back, "tertiary", g=back_g); x += w + 6
    n = len(secondary)
    if n:
        sw = min(76, int((COL_R - 99 - 6 - x - 6 * (n - 1)) / n))
        for sec in secondary: action(im, (x, BAR_Y, x + sw - 1, BAR_Y + BAR_H - 1), level="secondary", **sec); x += sw + 6
    if primary:
        pw = max(100, group([("g", primary_g, WHITE, INK), ("t", primary, WHITE, HD, INK)]).width + 20)   # a START seal needs room
        action(im, (COL_R - pw + 1, BAR_Y - 1, COL_R, BAR_Y + BAR_H), primary, "primary", acc=primary_acc, g=primary_g, hold=hold)

def cue(im, t, cx, cy, col=TXT2):
    """LADX's 'more' arrow: a sentence in ink with a blinking ▼ after it (no container)."""
    put_at(im, group([("t", t, col), ("tri", DEEP)] if t else [("tri", DEEP)], 4), cx, cy, "c")

def tag(im, t, x_right, cy, kind="count"):
    """Counters are ink (DEEP), not chips; only 'complete' gets the gold seal."""
    if kind == "done":
        g = group([("t", t, DARK)]); w = g.width + 10; x0 = int(x_right - w)
        shape(im, (x0, cy - 7, x_right, cy + 7), 3, KNOB, outline=DARK); put(im, g, (x0, cy - 7, x_right, cy + 7))
    else: put_at(im, group([("t", t, DEEP)]), x_right, cy, "r")

def tabs_row(im, items, active, x0=22, x1=BW - 23, shoulder=True):
    """Folder tabs on whole pixels with a 3 px gap; registers each tab (touch runs to the screen edge)."""
    n = len(items); w = (x1 - x0 + 1 - 3 * (n - 1)) // n; d = ImageDraw.Draw(im)
    for k, it in enumerate(items):
        x = x0 + k * (w + 3); on = k == active; ty = 2 if on else 6
        shape(im, (x, ty, x + w - 1, 32), 4, PAGE if on else ROW, outline=DARK, hl=(252, 244, 222, 255) if on else ROW_HI)
        if not on: d.line((x + 1, 31, x + w - 2, 31), fill=DEEP)
        _paste_c(im, it, (x, ty, x + w - 1, 31))
        touch((x, 0, x + w - 1, 32), f"tab {k + 1}", (x, ty, x + w - 1, 32))
    if shoulder: disc(im, "L", 6, 12); disc(im, "R", BW - 17, 12)
    return x0 + active * (w + 3), w - 1

def info_box(im, box): shape(im, box, 3, PAGE, outline=EDGE)
def focus_cell(im, x, y, size=32):
    d = ImageDraw.Draw(im); d.rectangle((x - 1, y - 1, x + size, y + size), outline=DARK)
    d.rectangle((x + 5, y + size - 4, x + size - 6, y + size - 3), fill=ACC["green"][0])

# ================================================================ pictograms (settings tabs), 12 px
def picto(rows, col):
    im = Image.new("RGBA", (len(rows[0]), len(rows))); d = ImageDraw.Draw(im)
    for y, r in enumerate(rows):
        for x, c in enumerate(r):
            if c == "x": d.point((x, y), fill=col)
    return im
P_CAM = ["............", "...xxxx.....", "xxxxxxxxxxxx", "x..........x", "x...xxxx...x", "x..x....x..x",
         "x..x....x..x", "x..x....x..x", "x...xxxx...x", "x..........x", "xxxxxxxxxxxx", "............"]
P_TV = ["xxxxxxxxxxxx", "x..........x", "x.xx.......x", "x.x........x", "x..........x", "x..........x",
        "x..........x", "xxxxxxxxxxxx", ".....xx.....", ".....xx.....", "...xxxxxx...", "............"]
P_SPK = ["............", ".....x......", "....xx...x..", "...x.x....x.", "xxx..x..x..x", "x....x...x.x",
         "x....x...x.x", "xxx..x..x..x", "...x.x....x.", "....xx...x..", ".....x......", "............"]
P_PAD = ["....xxxx....", "....x..x....", "....x..x....", "....x..x....", "xxxxx..xxxxx", "x..........x",
         "x..........x", "xxxxx..xxxxx", "....x..x....", "....x..x....", "....x..x....", "....xxxx...."]
def page_icon(pk, col):
    return {"game": tint(ICON["gearIcon"], col), "redux": tint(IT["feather"], col), "camera": picto(P_CAM, col),
            "video": picto(P_TV, col), "audio": picto(P_SPK, col), "controls": picto(P_PAD, col)}[pk]

# ================================================================ small art for the maps
def pix(rows, pal):
    im = Image.new("RGBA", (len(rows[0]), len(rows))); d = ImageDraw.Draw(im)
    for y, r in enumerate(rows):
        for x, c in enumerate(r):
            if c in pal: d.point((x, y), fill=pal[c])
    return im
CHEST = pix([".DDDDDDDD.", "DGGGGGGGGD", "DBBBBBBBBD", "DDDDLLDDDD", "DGGGLLGGGD", "DBBBBBBBBD", "DBBBBBBBBD", "DDDDDDDDDD"],
            {"D": DARK, "G": KNOB, "B": FRAME, "L": PAGE})
BOSS = pix(["..WWWWWW..", ".WWWWWWWW.", "WWDDWWDDWW", "WWDDWWDDWW", "WWWWDDWWWW", ".WWWWWWWW.", "..WDWDWD..", "..WWWWWW.."],
           {"W": WHITE, "D": DARK})
ARROW_UP = pix(["...x...", "..xxx..", ".xxxxx.", "xxxxxxx", "..xxx..", "..xxx.."], {"x": PAGE})

# ================================================================ cards (top screen)
def save_card(im, x, y, w, s):
    """Portrait, hearts (two rows of 7 for 14) and the four counters. The name is the banner's job."""
    portrait(im, x, y, s["cloak"])
    hearts(im, x + 44, y + 6, min(7, s["maxh"]), min(28, s["hp"]))
    if s["maxh"] > 7: hearts(im, x + 44, y + 16, s["maxh"] - 7, max(0, s["hp"] - 28))
    for k, (ic, val) in enumerate([(CLOCK, s["time"]), (SKULL, str(s["deaths"])), (RUBY, str(s["rupees"])), (SHELL, str(s["shells"]))]):
        cx = x + w - 112 + (k % 2) * 58; cy = y + 8 + (k // 2) * 20
        im.alpha_composite(ic, (cx, cy - ic.height // 2)); label(im, val, cx + 13, cy)

def card_top(dim=40, box=(12, 8, TW - 13, TH - 7), base=None):
    top = base if base is not None else scene_top(dim); parchment(top, box); return top

def gear_line(im, x, y, s):
    label(im, "Equipment", x, y, TXT2)
    for k, n in enumerate(["sword2" if s["sword2"] else "sword1", "mirror" if s["mirror"] else "shield", "stonelifter", "pegasusBoots", "flippers"]):
        cx = x + k * 24; inset(im, (cx, y + 8, cx + 19, y + 27)); _paste_c(im, IT[n], (cx, y + 8, cx + 19, y + 27))

G7 = "v7 · menus"
GH7 = "v7 · tela de baixo durante o jogo (HUD)"
GS7 = "v7 · estados que faltavam"

# ================================================================ slot picker template
def select_screen(mode=None, focus=0):
    s = SAVES[focus] if SAVES[focus] else None
    top = card_top()
    if mode == "copy" and s is None:
        banner(top, "FILE 3", TW / 2, 16); meander(top, 40, 360, 42)
        portrait(top, 40, 60, empty=True)
        label(top, "This file is empty.", 84, 68, TXT)
        label(top, "Link's file will be copied here: 03:41 played,", 84, 86, TXT2)
        label(top, "3 of 8 instruments, 151 rupees.", 84, 100, TXT2)
        meander(top, 40, 360, 124)
        label(top, "The copy is a new file. The original stays in File 1.", TW // 2, 146, TXT2, align="c")
        cue(top, "Copy to which file?", TW // 2, 214)
    else:
        banner(top, s["name"].upper(), TW / 2, 16); meander(top, 40, 360, 42)
        save_card(top, 40, 56, 320, s)
        gear_line(top, 40, 104, s)
        instruments_block(top, 168, 360, 104, s)
        meander(top, 40, 360, 146)
        place_line(top, 40, 360, 166, "Mabe Village", "Saved 12 min ago")
        cue(top, {"erase": "Erase which file?", None: "Choose a file"}[mode], TW // 2, 214,
            (140, 36, 28, 255) if mode == "erase" else TXT2)
    bot = Image.new("RGBA", (BW, BH), BG_IN); parchment(bot, (4, 4, BW - 5, BH - 5), corners=False)
    for i, sv in enumerate(SAVES):
        y = 13 + i * 56; sel = i == focus; box = (28, y, COL_R, y + 47)
        off = mode == "erase" and sv is None
        if off: shape(bot, box, 3, ROW, outline=EDGE)
        else: strip_sel(bot, box, sel)
        if mode == "erase" and sv: ImageDraw.Draw(bot).rectangle((box[0] + 2, box[1] + 2, box[2] - 2, box[3] - 2), outline=ACC["red"][0])
        if not off: touch(box, f"slot{i + 1}")
        nbadge(bot, i + 1, 48, y + 24, sel and not off)
        sp = link_sprite(sv["cloak"]) if sv else tint(link_sprite("green", False), ORN if off else DEEP)
        bot.alpha_composite(sp, (66, y + 24 - sp.height // 2))
        if sv: label(bot, sv["name"], 88, y + 24, TXT, HD)
        else: label(bot, L("main_menu_new_game", "New Game") if not mode else "Empty", 88, y + 24, TXT2 if not off else EDGE)
        if mode == "copy" and i == 0:
            g = group([("t", "FROM", DARK)]); w = g.width + 10
            shape(bot, (COL_R - 12 - w, y + 17, COL_R - 12, y + 31), 3, KNOB, outline=DARK); put(bot, g, (COL_R - 12 - w, y + 17, COL_R - 12, y + 31))
        if sel: bot.alpha_composite(FAIRY, (12, y + 24 - FAIRY.height // 2))
    if mode: action_bar(bot, "Cancel")
    else: action_bar(bot, "Back", [dict(lab="Erase", acc="red", g="Y"), dict(lab="Copy", acc="blue", g="X")], "START")
    return top, bot

@screen("select", "Player Select · seletor de slot", "Em cima, a ficha do save focado: o nome vira o título, sem repetir nada de baixo, e o aviso é a seta ▼ do LADX no fim da frase, sem caixa. Embaixo, as faixas só com selo, sprite e nome (os corações ficam em cima). Barra: Ⓑ Back · Ⓨ Erase · Ⓧ Copy · Ⓐ START. Tocar uma faixa abre o save; Ⓨ e Ⓧ mudam o modo (próximas telas).", G7)
def v_select(): return select_screen()

@screen("select_erase", "Player Select · modo Erase", "Ⓨ Erase não apaga nada: muda o modo. As faixas com save ganham um filete vermelho, o slot vazio fica desligado e o aviso de cima diz 'Erase which file?'. Agora tocar uma faixa (ou Ⓐ no foco) abre o diálogo de confirmação. Ⓑ Cancel volta ao modo normal.", G7)
def v_select_erase(): return select_screen("erase", 0)

@screen("select_copy", "Player Select · modo Copy (destino)", "Ⓧ Copy pega o save focado como origem (selo FROM) e pede o destino. Com o foco num slot vazio, a tela de cima explica o que vai acontecer. Num slot com save, ela mostraria em vermelho qual arquivo será substituído.", G7)
def v_select_copy(): return select_screen("copy", 2)

# ================================================================ dialog template
@screen("erase", "Erase · diálogo", "Em cima, tudo o que será perdido, com a frase vermelha e a seta ▼. Embaixo, só a pergunta e a regra de segurar. O progresso enche a face inteira do botão (aqui em 60 %), visível mesmo com o polegar em cima. O fim toca um som e vibra.", G7)
def v_erase():
    s = SAVES[0]; top = card_top(70)
    banner(top, "LINK", TW / 2, 16); meander(top, 40, 360, 42)
    save_card(top, 40, 56, 320, s)
    instruments_block(top, 40, 360, 106, s)
    place_line(top, 40, 360, 150, "Mabe Village", "Saved 12 min ago")
    cue(top, "This file and its progress will be gone for good.", TW // 2, 184, (140, 36, 28, 255))
    bot = Image.new("RGBA", (BW, BH), BG_IN); parchment(bot, (4, 4, BW - 5, BH - 5), corners=False)
    label(bot, "Erase this file?", BW // 2, 72, TXT, HD, "c")
    put_at(bot, group([("t", "Hold", TXT2), ("g", "A", INK, WHITE), ("t", "or the red button for 1 second.", TXT2)], 3), BW // 2, 100, "c")
    label(bot, "Let go to cancel.", BW // 2, 116, TXT2, align="c")
    action_bar(bot, "Cancel", (), "HOLD", primary_acc="red", hold=0.6)
    return top, bot

# ================================================================ grid template: name entry
@screen("name", "New Game · grade", "Teclas desenhadas com 29×31 e 3 px de vão, com áreas de toque de 32×34 coladas umas nas outras: o teclado volta a ler como teclado e o piso continua. A pontuação usa a fonte das letras, na linha de base. Os botões seguem o teclado do sistema: Ⓐ digita, Ⓑ apaga (segurar limpa; com o nome vazio, sai), Ⓧ espaço, START termina. Em cima, uma prévia do nome numa fala do jogo.", G7)
def v_name():
    top = card_top()
    banner(top, L("main_menu_new_game", "New Game").upper(), TW / 2, 16); meander(top, 40, 360, 42)
    label(top, "What is your name?", TW // 2, 58, TXT2, align="c")
    name = "Link"
    for k in range(10):
        x = int(TW / 2 - 5 * 26 + k * 26); inset(top, (x, 68, x + 21, 93), lit=k < len(name))
        if k < len(name): ink_text(top, name[k], x + 11, 80, TXT, HD)
        if k == len(name): ImageDraw.Draw(top).rectangle((x + 4, 88, x + 17, 89), fill=ACC["green"][0])
    portrait(top, 40, 106)
    label(top, f"{len(name)} of 10 letters", 84, 114, TXT)
    put_at(top, group([("g", "B", INK, WHITE), ("t", "deletes a letter, hold it to clear.", TXT2)], 3), 84, 132)
    meander(top, 40, 360, 154)
    shape(top, (52, 170, 347, 211), 3, BG_IN, outline=DARK)              # the game's own dialog box
    x = label(top, "Marin:  You're awake, ", 62, 182, PAGE)
    x = put_at(top, group([("t", name.upper(), KNOB)]), x + SM.width("Marin:  You're awake, ") + 1, 182)
    label(top, "Tarin found you on the beach.", 62, 198, PAGE)
    tri_down(top, 334, 202, PAGE)
    bot = Image.new("RGBA", (BW, BH), BG_IN)
    tl = [group([("t", t, TXT)]) for t in ("ABC", "abc", "àéç", "123")]
    tx, tw = tabs_row(bot, [g.crop(g.getbbox()) for g in tl], 0, 22, BW - 23, shoulder=True)
    parchment(bot, (4, 28, BW - 5, BH - 5), corners=False); open_tab(bot, int(tx), int(tx + tw), 28)
    chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ.,-'!?&"
    for i, ch in enumerate(chars):
        r, c = divmod(i, 9); tx0, ty0 = COL_L + c * 32, 38 + r * 34
        x, y, kw, kh = tx0 + 1, ty0 + 1, 29, 31; sel = i == 11
        if sel: shape(bot, (x, y, x + kw - 1, y + kh - 1), 3, SEL, outline=DARK, hl=(255, 250, 236, 255))
        else:
            shape(bot, (x, y, x + kw - 1, y + kh - 1), 3, ROW, outline=DARK, hl=ROW_HI)
            ImageDraw.Draw(bot).line((x + 2, y + kh - 2, x + kw - 3, y + kh - 2), fill=EDGE)
        put(bot, group([("t", ch, TXT, HD)]), (x, y, x + kw - 1, y + kh - 3))
        if sel: ImageDraw.Draw(bot).rectangle((x + 5, y + kh - 5, x + kw - 6, y + kh - 4), fill=ACC["green"][0])
        touch((tx0, ty0, tx0 + 31, ty0 + 33), "key", (x, y, x + kw - 1, y + kh - 1), group="zone:keys")
    action_bar(bot, "Delete", [dict(lab="Space", g="X", acc=None)], "DONE", primary_g="START")
    return top, bot

# ================================================================ list template: pause
@screen("pause", "Pausa · lista (raiz)", "Sem a palavra PAUSED: a ficha com o nome no título já diz que o jogo parou, e a seta ▼ pisca na base dela. O jogo fica escurecido a 60 % e continua legível. Embaixo entra 'Inventory', que abre o HUD navegável pelo D-pad (o caminho só por botões). O foco começa nele. Ⓑ ou START retomam.", G7)
def v_pause():
    top = top_dim("dungeon", a=150); P = (40, 40, 360, 228); parchment(top, P)
    banner(top, "LINK", TW / 2, 48); meander(top, 56, 344, 74)
    save_card(top, 56, 86, 288, SAVES[0])
    instruments_block(top, 56, 344, 134, SAVES[0])
    place_line(top, 56, 344, 186, "Tail Cave", "Saved 12 min ago")
    cue(top, "", TW // 2, 211)
    bot = Image.new("RGBA", (BW, BH), BG_IN); parchment(bot, (4, 4, BW - 5, BH - 5), corners=False)
    RED_T = (140, 36, 28, 255)
    opts = [("Inventory", tint(IT["shield"], DEEP), TXT), (L("game_menu_settings", "Settings"), tint(ICON["gearIcon"], DEEP), TXT),
            ("Save & Continue", tint(SAVEI, DEEP), TXT), ("Save & Quit", tint(SAVEI, DEEP), TXT), ("Quit without Saving", quit_icon(RED_T), RED_T)]
    for k, (o, ic, col) in enumerate(opts):
        y = 10 + k * 36; sel = k == 0; box = (28, y, COL_R, y + 31)
        strip_sel(bot, box, sel); touch(box, o)
        _paste_c(bot, ic, (36, y, 55, y + 31)); label(bot, o, 62, y + 15, col)
        if sel: bot.alpha_composite(FAIRY, (12, y + 15 - FAIRY.height // 2))
    action_bar(bot, "Resume")
    return top, bot

# ================================================================ list template: settings
SET_PAGES = ["game", "redux", "camera", "video", "audio", "controls"]
@screen("settings_audio", "Settings · lista", "Abas com pictogramas de 12 px desenhados à mão (engrenagem, pena, câmera, monitor, alto-falante, D-pad). O nome da página fica em cima ('page 5 of 6'). Linhas de 32 px em 16..269 e a barra de rolagem numa zona de arrasto de 32 px. No slider, a faixa dos pips é uma zona de arrasto da altura da linha. Ⓐ e ◀▶ mudam a linha focada, e START salva: o Ⓐ não tem dois papéis.", G7)
def v_settings():
    pi = SET_PAGES.index("audio"); key, hkey, rows = PAGES[[p[0] for p in PAGES].index("audio")]
    top = top_dim("dungeon", a=150); P = (40, 30, 360, 216); parchment(top, P)
    k0, v0 = rows[0]
    put_at(top, group([("icon", page_icon("audio", TXT2)), ("t", "Audio  ·  page 5 of 6", TXT2)], 5), TW // 2, 44, "c")
    banner(top, L(k0, k0), TW / 2, 52); meander(top, 56, 344, 78)
    inset(top, (56, 90, 75, 109), lit=True); _paste_c(top, IT["ocarina"], (56, 90, 75, 109))
    label(top, DESC.get(k0, "Volume of the music."), 84, 96, TXT)
    label(top, "Music, fanfares and the jingles of the shop.", 84, 110, TXT2)
    meander(top, 56, 344, 126)
    for k, (a, b) in enumerate([("Now playing", "Tail Cave"), ("Default", "80"), ("Step", "10 %")]):
        y = 142 + k * 16; label(top, a, 56, y, TXT2); label(top, b, 344, y, TXT, align="r")
    put_at(top, group([("g", "A", INK, WHITE), ("t", "or", TXT2), ("lr", DEEP), ("t", "change it.", TXT2), ("sp", 6),
                       ("g", "START", INK, WHITE), ("t", "saves.", TXT2)], 3), TW // 2, 200, "c")
    bot = Image.new("RGBA", (BW, BH), BG_IN)
    icons = [page_icon(pk, TXT if k == pi else DEEP) for k, pk in enumerate(SET_PAGES)]
    tx, tw = tabs_row(bot, icons, pi)
    parchment(bot, (4, 28, BW - 5, BH - 5), corners=False); open_tab(bot, int(tx), int(tx + tw), 28)
    d = ImageDraw.Draw(bot); VR = 261; RR = 269
    for i, (k, v) in enumerate(rows[:4]):
        y = 38 + i * 37; sel = i == 0; cy = y + 15; box = (COL_L, y, RR, y + 31)
        strip_sel(bot, box, sel); touch(box, L(k, k))
        if sel: sel_mark(bot, box)
        label(bot, L(k, k), 26, cy, TXT)
        if isinstance(v, bool): knob_toggle(bot, VR - 27, cy, v)
        elif isinstance(v, int):
            px = VR - 20 - 100; pips(bot, px, cy, 10, round(v / 10)); label(bot, str(v), VR, cy, TXT, align="r")
            touch((px - 8, y, VR, y + 31), "slider (drag)", group="zone:slider")
            if sel:
                d.polygon([(px - 8, cy), (px - 5, cy - 3), (px - 5, cy + 3)], fill=DEEP); ex = px + 101
                d.polygon([(ex + 3, cy), (ex, cy - 3), (ex, cy + 3)], fill=DEEP)
        else: label(bot, str(v), VR, cy, TXT, align="r")
    scrollbar(bot, 284, 38, 180, 0, 4, len(rows))
    touch((272, 38, COL_R, 180), "scrollbar (drag)", (284, 38, 289, 180))
    action_bar(bot, "Cancel", (), "SAVE", primary_g="START")
    return top, bot

@screen("settings_discard", "Settings · descartar mudanças?", "Modelo diálogo. O som muda na hora, então sair com Ⓑ e mudanças pendentes pergunta antes. Em cima ficam as mudanças, de → para. Embaixo, Ⓑ Back volta a editar, Ⓨ Discard (o destrutivo, junto do Back) e Ⓐ SAVE.", GS7)
def v_settings_discard():
    top = top_dim("dungeon", a=150); P = (40, 30, 360, 216); parchment(top, P)
    banner(top, "UNSAVED CHANGES", TW / 2, 38); meander(top, 56, 344, 64)
    for k, (a, b, c) in enumerate([("Music Volume", "80", "60"), ("Low Hearts Alarm", "ON", "OFF")]):
        y = 84 + k * 20; label(top, a, 56, y, TXT)
        put_at(top, group([("t", b, TXT2), ("arr", DEEP), ("t", c, TXT)], 5), 344, y, "r")
    meander(top, 56, 344, 128)
    label(top, "You are hearing the new values now.", TW // 2, 146, TXT2, align="c")
    cue(top, "Keep them?", TW // 2, 196)
    bot = Image.new("RGBA", (BW, BH), BG_IN); parchment(bot, (4, 4, BW - 5, BH - 5), corners=False)
    label(bot, "Save your changes?", BW // 2, 80, TXT, HD, "c")
    label(bot, "2 settings changed on this page.", BW // 2, 106, TXT2, align="c")
    action_bar(bot, "Back", [dict(lab="Discard", acc="red", g="Y")], "SAVE")
    return top, bot

# ================================================================ in-game HUD skeleton
def hud_tabs(im, active, paused=False):
    """Folder tabs: a gear tab (START opens the pause) and Items | Quest | Map. SELECT cycles the three
    (its seal sits after the last tab, like Ⓛ Ⓡ beside the settings tabs)."""
    d = ImageDraw.Draw(im)
    shape(im, (8, 4, 59, 32), 4, ROW, outline=DARK, hl=ROW_HI); d.line((9, 31, 58, 31), fill=DEEP)
    put(im, group([("icon", tint(ICON["gearIcon"], DEEP)), ("g", "START", INK, WHITE)], 4), (8, 4, 59, 31))
    touch((8, 0, 59, 32), "tab:pause (START)", (8, 4, 59, 32))
    labels = [(IT["sword1"], "Items"), (IT["instrument0"], "Quest"), (IT["dmap"], "Map")]
    x0, w = 64, 68
    for k, (ic, lab) in enumerate(labels):
        x = x0 + k * (w + 3); on = k == active; ty = 0 if on else 4
        shape(im, (x, ty, x + w - 1, 32), 4, PAGE if on else ROW, outline=DARK, hl=(252, 244, 222, 255) if on else ROW_HI)
        if not on: d.line((x + 1, 31, x + w - 2, 31), fill=DEEP)
        put(im, group([("icon", ic if on else tint(ic, DEEP)), ("t", lab, TXT)], 4), (x, ty, x + w - 1, 31))
        touch((x, 0, x + w - 1, 32), f"tab:{lab}", (x, ty, x + w - 1, 32))
    seal(im, "SELECT", 279, 11, fill=INK)
    return x0 + active * (w + 3), w

def hud_panel(bot, active, deco=False):
    ax, aw = hud_tabs(bot, active)
    parchment(bot, (4, 28, BW - 5, BH - 5), corners=False, deco=deco); open_tab(bot, ax, ax + aw - 1, 28)

def wallet(im, cy, rupees="151"):
    put_at(im, group([("icon", RUBY), ("t", rupees, TXT)], 3), COL_R, cy, "r")

def item_cell(im, x, y, name, count=None, level=None, size=32, focus=False, badge=None):
    if focus: shape(im, (x, y, x + size - 1, y + size - 1), 2, SEL, outline=EDGE)
    else: inset(im, (x, y, x + size - 1, y + size - 1))
    if badge: btn_glyph(im, badge, x + 2, y + 2)
    if name:
        spr = IT[name]; sx = x + (size - spr.width) // 2 + (2 if badge else 0); sy = y + (size - spr.height) // 2 - (2 if (count or level) else 0)
        im.alpha_composite(spr, (sx, sy))
        tag_ = count or level
        if tag_: put_at(im, group([("t", tag_, DEEP if level else TXT)]), x + size - 3, y + size - 7, "r")
    if focus: focus_cell(im, x, y, size)

INV = ["hookshot", "magicRod", "pegasusBoots", "ocarina", "shovel", "boomerang", "stonelifter"] + [None] * 8
EQUIP = {"L": "powder", "X": "feather", "R": "bomb", "Y": "bow", "A": "shield", "B": "sword1"}
COUNT = {"bomb": "20", "bow": "23", "powder": "15"}
LEVEL = {"sword1": "L-1", "shield": "L-1", "stonelifter": "L-1"}
SLOTS = {"L": (16, 42), "X": (50, 42), "R": (84, 42), "Y": (16, 76), "A": (84, 76), "B": (50, 110)}

def inv_screen(paused=False, empty=False):
    if paused:
        top = top_dim("inv_armed", a=150); P = (40, 30, 360, 216); parchment(top, P)
        banner(top, "HOOKSHOT", TW / 2, 38); meander(top, 56, 344, 64)
        inset(top, (56, 76, 87, 107)); _paste_c(top, IT["hookshot"], (56, 76, 87, 107))
        label(top, "Fires a chain that pulls you to what it hits", 98, 84, TXT)
        label(top, "and grabs items that are out of reach.", 98, 98, TXT)
        meander(top, 56, 344, 120)
        for k, (a, b) in enumerate([("Found in", "Catfish's Maw, Level 5"), ("Now on", "no button")]):
            y = 136 + k * 16; label(top, a, 56, y, TXT2); label(top, b, 344, y, TXT, align="r")
        put_at(top, group([("t", "Press", TXT2)] + [("g", g, INK, WHITE) for g in "XYABLR"] + [("t", "to equip it.", TXT2), ("tri", DEEP)], 3), TW // 2, 196, "c")
    else:
        top = Image.open(f"{CAP}/inv_armed.png").convert("RGBA").crop((0, 0, TW, TH))
    bot = Image.new("RGBA", (BW, BH), BG_IN); hud_panel(bot, 0)
    for g, (x, y) in SLOTS.items():
        n = None if empty and g not in ("B",) else EQUIP[g]
        item_cell(bot, x, y, n, COUNT.get(n), LEVEL.get(n), badge=g); touch((x, y, x + 31, y + 31), f"slot {g}")
    inv = [None] * 15 if empty else INV
    for i, n in enumerate(inv):
        r, c = divmod(i, 5); x, y = 136 + c * 34, 42 + r * 34
        item_cell(bot, x, y, n, COUNT.get(n), LEVEL.get(n), focus=(i == 0 and not empty)); touch((x, y, x + 31, y + 31), f"item {n}")
    info_box(bot, (COL_L, 152, COL_R, 174))
    if empty:
        label(bot, "No items yet. They will appear here.", BW // 2, 163, TXT2, align="c")
    elif paused:
        label(bot, "Hookshot", 24, 163, TXT)
        put_at(bot, group([("t", "press a button to equip", TXT2)]), COL_R - 8, 163, "r")
    else:
        label(bot, "Hookshot", 24, 163, TXT)
        put_at(bot, group([("t", "now tap a slot, or drag it there", TXT2)]), COL_R - 8, 163, "r")
    if paused: put_at(bot, group([("g", "START", INK, WHITE), ("t", "Resume", TXT)], 4), COL_L, 205)
    else: bot.alpha_composite(PIN, (COL_L, 199)); label(bot, "Mabe Village", COL_L + 14, 205, TXT)
    wallet(bot, 205, "000" if empty else "151")
    return top, bot

@screen("game_inv", "Jogo · Items", "A tela de baixo enquanto se joga. Abas: a engrenagem com START (pausa) e Items | Quest | Map, que o SELECT alterna. Os 6 botões ficam como no 3DS: L e R nos cantos de cima, X em cima, Y e A dos lados, B embaixo, com o selo dentro da casa. Grade 5×3. Com o jogo correndo, equipar é só por toque (item → casa, casa → item ou arrastar), para um toque acidental não trocar a espada no meio da luta. Itens possuídos ficam em casas rebaixadas; só o foco acende. Embaixo, o lugar atual e as rupias. Sem meandro, sem textura.", GH7)
def v_game_inv(): return inv_screen()

@screen("game_inv_paused", "Jogo · Items navegável (pausa → Inventory)", "O caminho só por botões. Pela pausa (Inventory), o HUD fica navegável: o D-pad move o foco, e apertar X Y A B L R equipa o item focado. Isso é seguro porque o jogo está parado. A tela de cima, livre do jogo, vira a ficha do item. START volta ao jogo.", GH7)
def v_game_inv_paused(): return inv_screen(paused=True)

# ================================================================ Quest tab (key items)
INSTR = ["Full Moon Cello", "Conch Horn", "Sea Lily's Bell", "Surf Harp", "Wind Marimba", "Coral Triangle", "Organ of Evening Calm", "Thunder Drum"]
@screen("game_quest", "Jogo · Quest (key items)", "A aba nova pedida pelo usuário, como o Quest Status do Minish Cap. Mostra os 8 instrumentos, as 5 chaves das dungeons, nadadeiras, poção, túnica, o item de troca atual, as golden leaves (3/5), os pedaços de coração (2/4) e as conchas secretas. O que falta aparece em silhueta. Um toque mostra o nome embaixo; pela pausa, a tela de cima vira a ficha completa (aqui, o Full Moon Cello).", GH7)
def v_game_quest():
    s = SAVES[0]
    top = top_dim("inv_armed", a=150); P = (40, 30, 360, 216); parchment(top, P)
    banner(top, "FULL MOON CELLO", TW / 2, 38); meander(top, 56, 344, 64)
    inset(top, (56, 76, 87, 107)); _paste_c(top, IT["instrument0"], (56, 76, 87, 107))
    label(top, "The first of the eight Instruments of the Sirens.", 98, 84, TXT)
    label(top, "Its song is one part of the Ballad of the Wind Fish.", 98, 98, TXT2)
    meander(top, 56, 344, 120)
    for k, (a, b) in enumerate([("Found in", "Tail Cave, Level 1"), ("Instruments", "3 of 8"), ("Next", "Key Cavern, Level 3")]):
        y = 136 + k * 16; label(top, a, 56, y, TXT2); label(top, b, 344, y, TXT, align="r")
    cue(top, "Browse with the D-pad.", TW // 2, 200)
    bot = Image.new("RGBA", (BW, BH), BG_IN); hud_panel(bot, 1)
    X0 = COL_L + 2
    for k in range(8):
        x = X0 + k * 36; got = s["inst"][k]; spr = IT[f"instrument{k}"]
        inset(bot, (x, 40, x + 31, 71)) if k else shape(bot, (x, 40, x + 31, 71), 2, SEL, outline=EDGE)
        _paste_c(bot, spr if got else tint(spr, ORN), (x, 40, x + 31, 71))
        if k == 0: focus_cell(bot, x, 40)
        touch((x, 40, x + 31, 71), f"instrument {k}")
    row2 = [("dkey1", True), ("dkey2", True), ("dkey3", False), ("dkey4", False), ("dkey5", False), ("flippers", True), ("potion", True), ("cloak", False)]
    for k, (n, got) in enumerate(row2):
        x = X0 + k * 36; inset(bot, (x, 78, x + 31, 109))
        spr = IT[n] if n != "cloak" else IT[n].crop((0, 0, 16, 15))
        _paste_c(bot, spr if got else tint(spr, ORN), (x, 78, x + 31, 109)); touch((x, 78, x + 31, 109), n)
    ImageDraw.Draw(bot).line((X0 + 5 * 36 - 3, 82, X0 + 5 * 36 - 3, 105), fill=EDGE)          # keys | other key items
    row3 = [("trade3", None), ("goldLeaf", "3/5"), ("heartMeter", "2/4"), ("shell", "7")]
    for k, (n, c) in enumerate(row3):
        x = X0 + k * 36; item_cell(bot, x, 116, n, c); touch((x, 116, x + 31, 147), n)
    info_box(bot, (COL_L, 154, COL_R, 176))
    label(bot, INSTR[0], 24, 165, TXT); label(bot, "Tail Cave, Level 1", COL_R - 8, 165, TXT2, align="r")
    put_at(bot, group([("g", "START", INK, WHITE), ("t", "Resume", TXT)], 4), COL_L, 205)
    wallet(bot, 205)
    return top, bot

# ================================================================ map template (island + dungeon)
WIN = (12, 36, 307, 183)                              # framed map window, inside the panel
NAMEBOX = (12, 190, 307, 226)
SEA = (64, 88, 248, 255)                            # the minimap's own sea blue
FOG, FOG_L = (52, 48, 68, 255), (34, 32, 46, 255)
EXPLORED = {(c, r) for c in range(0, 6) for r in range(9, 16)} | {(c, r) for c in range(6, 10) for r in range(13, 16)} | {(6, 12), (7, 12)}
LINK_CELL = (3, 12)

def map_window(bot, fill):
    shape(bot, WIN, 2, fill, outline=DARK)
    d = ImageDraw.Draw(bot)
    if fill == SEA:
        for y in range(WIN[1] + 3, WIN[3] - 1, 4):
            for x in range(WIN[0] + 3 + (y // 4 % 2) * 2, WIN[2] - 1, 4): d.point((x, y), fill=(255, 255, 255, 60))

def island_img(zoom=1):
    im = ISLAND.copy(); d = ImageDraw.Draw(im)
    for c in range(16):
        for r in range(16):
            if (c, r) in EXPLORED: continue
            x, y = c * 10, r * 9; d.rectangle((x, y, x + 9, y + 8), fill=FOG_L); d.rectangle((x + 1, y + 1, x + 8, y + 7), fill=FOG)
    return im.resize((im.width * zoom, im.height * zoom), Image.NEAREST) if zoom > 1 else im

def ring(im, box, col=WHITE):
    d = ImageDraw.Draw(im); x0, y0, x1, y1 = box
    d.rectangle((x0 - 1, y0 - 1, x1 + 1, y1 + 1), outline=DARK); d.rectangle((x0, y0, x1, y1), outline=col); d.rectangle((x0 + 1, y0 + 1, x1 - 1, y1 - 1), outline=DARK)

def zoom_pair(bot, minus_on, plus_on):
    for k, (lab, on) in enumerate((("−", minus_on), ("+", plus_on))):
        x = 240 + k * 34; box = (x, 147, x + 31, 178)
        if on:
            shape(bot, box, 3, ROW, outline=DARK, hl=ROW_HI); ImageDraw.Draw(bot).rectangle((x + 2, 176, x + 29, 177), fill=BTN_LIP)
        else: shape(bot, box, 3, ROW, outline=EDGE)
        d = ImageDraw.Draw(bot); col = TXT if on else ORN; cx, cy = x + 15, 161                 # hand-drawn signs: 2 px stroke, 10 px arm
        d.rectangle((cx - 5, cy, cx + 4, cy + 1), fill=col)
        if lab == "+": d.rectangle((cx - 1, cy - 4, cx, cy + 5), fill=col)
        if on: touch(box, f"zoom {lab}")

def name_box(bot, line1, line2=None, chip=None):
    box = NAMEBOX if not chip else (NAMEBOX[0], NAMEBOX[1], 233, NAMEBOX[3])
    info_box(bot, box); cx = (box[0] + box[2]) // 2
    if line2: label(bot, line1, cx, 201, TXT, align="c"); label(bot, line2, cx, 215, TXT2, align="c")
    else: label(bot, line1, cx, 208, TXT, align="c")
    if chip: action(bot, (239, NAMEBOX[1] + 2, COL_R + 4, NAMEBOX[3] - 1), chip[0], "secondary", icon=chip[1], acc=None)

def map_screen(zoom=False):
    top = Image.open(f"{CAP}/map.png").convert("RGBA").crop((0, 0, TW, TH))
    bot = Image.new("RGBA", (BW, BH), BG_IN); hud_panel(bot, 2)
    map_window(bot, SEA)
    iw, ih = WIN[2] - WIN[0] - 1, WIN[3] - WIN[1] - 1
    if not zoom:
        isl = island_img(); ix, iy = WIN[0] + 1 + (iw - isl.width) // 2, WIN[1] + 1 + (ih - isl.height) // 2
        bot.alpha_composite(isl, (ix, iy)); c, r = LINK_CELL
        ring(bot, (ix + c * 10, iy + r * 9, ix + c * 10 + 9, iy + r * 9 + 8))
        touch((ix, iy, ix + isl.width - 1, iy + isl.height - 1), "map: tap a region")
        zoom_pair(bot, False, True)
        name_box(bot, "Mabe Village")
    else:
        isl = island_img(2); c, r = LINK_CELL
        lx, ly = c * 20 + 10, r * 18 + 9
        ox = max(0, min(isl.width - iw, lx - iw // 2)); oy = max(0, min(isl.height - ih, ly - ih // 2))
        bot.alpha_composite(isl.crop((ox, oy, ox + iw, oy + ih)), (WIN[0] + 1, WIN[1] + 1))
        bx, by = WIN[0] + 1 + c * 20 - ox, WIN[1] + 1 + r * 18 - oy
        ring(bot, (bx, by, bx + 19, by + 17))
        tc = (6, 12); tx, ty = WIN[0] + 1 + tc[0] * 20 - ox, WIN[1] + 1 + tc[1] * 18 - oy          # the tapped region
        d = ImageDraw.Draw(bot); G_ = ACC["green"][0]                                               # green = selection: corner brackets
        for (x, y, sx, sy) in ((tx - 2, ty - 2, 1, 1), (tx + 21, ty - 2, -1, 1), (tx - 2, ty + 19, 1, -1), (tx + 21, ty + 19, -1, -1)):
            d.rectangle((min(x, x + 5 * sx), min(y, y + sy), max(x, x + 5 * sx), max(y, y + sy)), fill=G_)
            d.rectangle((min(x, x + sx), min(y, y + 5 * sy), max(x, x + sx), max(y, y + 5 * sy)), fill=G_)
        touch((WIN[0] + 1, WIN[1] + 1, WIN[2] - 1, WIN[3] - 1), "map: drag / tap", group="zone:map")
        zoom_pair(bot, True, False)
        name_box(bot, "Ukuku Prairie", "east of Mabe Village")
    return top, bot

@screen("game_map", "Jogo · Map (ilha inteira)", "Como no próprio HD: o mapa numa janela emoldurada, com o − + lado a lado no canto de baixo e o nome do lugar numa caixa própria embaixo. A ilha inteira cabe a 1×, então não há arrasto nem Recenter. A névoa cobre o que não foi explorado, e o Link pisca na sala onde está. Aqui o − fica desligado, porque já é o zoom mínimo.", GH7)
def v_game_map(): return map_screen()

@screen("game_map_zoom", "Jogo · Map a 2× (zoom, lugar tocado)", "O + aproxima a 2× centrado no Link, e só aqui o mapa se arrasta (limiar de 6 px antes de virar arrasto). O − volta à ilha inteira e faz o papel do Recenter. Um toque marca a região, e a caixa mostra o nome e onde fica. O + fica desligado no zoom máximo.", GS7)
def v_game_map_zoom(): return map_screen(zoom=True)

DUNGEON = {(3, 6): "v", (3, 5): "v", (2, 5): "cv", (4, 5): "v", (4, 4): "cv", (3, 4): "v", (2, 4): "c", (5, 4): "u", (1, 3): "u", (2, 3): "c",
           (3, 3): "v", (4, 3): "u", (5, 3): "c", (6, 3): "u", (1, 2): "u", (2, 2): "u", (3, 2): "u", (5, 2): "u", (6, 2): "u", (6, 1): "b", (5, 1): "u"}
@screen("game_dungeon", "Jogo · Map numa dungeon", "Mesmo modelo de mapa. As salas foram redesenhadas com passo de 16 px e ícones a 1× (baú, chefe), mais a seta de entrada. O Link pisca na sala atual. À esquerda, por dentro da janela, ficam os itens da dungeon sem relevo (não são botões): mapa e bússola pegos, Stone Beak e Nightmare Key em silhueta, e as chaves pequenas. A dungeon cabe inteira, então o − + fica desligado. A caixa do nome traz 'Tail Cave / Level 1' e o chip Island, que troca para a ilha (e, de lá, 'Tail Cave' volta).", GH7)
def v_game_dungeon():
    top = Image.open(f"{CAP}/dungeon.png").convert("RGBA").crop((0, 0, TW, TH))
    bot = Image.new("RGBA", (BW, BH), BG_IN); hud_panel(bot, 2)
    NAVY = (40, 48, 80, 255); map_window(bot, NAVY)
    for k, (n, got) in enumerate([("dmap", True), ("compass", True), ("stonebeak", False), ("nightmarekey", False)]):
        spr = IT[n]; bot.alpha_composite(spr if got else tint(spr, (72, 80, 120, 255)), (22 + (8 - spr.width) // 2, 44 + k * 22))
    bot.alpha_composite(IT["smallkey"], (22, 134)); label(bot, "×2", 32, 141, PAGE)
    ImageDraw.Draw(bot).line((40, 42, 40, 176), fill=(64, 72, 112, 255))
    cols = [c for c, r in DUNGEON]; rows_ = [r for c, r in DUNGEON]
    gw, gh = (max(cols) - min(cols) + 1) * 16, (max(rows_) - min(rows_) + 1) * 16 + 10
    ox = 44 + (WIN[2] - 1 - 44 - gw) // 2 - min(cols) * 16; oy = WIN[1] + 1 + (WIN[3] - WIN[1] - 1 - gh) // 2 - min(rows_) * 16
    d = ImageDraw.Draw(bot)
    for (c, r), kind in DUNGEON.items():
        x, y = ox + c * 16, oy + r * 16; visited = "v" in kind
        shape(bot, (x, y, x + 13, y + 13), 2, (176, 184, 216, 255) if visited else (88, 96, 140, 255), outline=(24, 28, 52, 255))
        if "c" in kind: _paste_c(bot, CHEST if not visited else tint(CHEST, (120, 128, 168, 255)), (x, y, x + 13, y + 13))
        if kind == "b": _paste_c(bot, BOSS, (x, y, x + 13, y + 13))
    ex, ey = ox + 3 * 16, oy + 6 * 16; bot.alpha_composite(ARROW_UP, (ex + 4, ey + 16))
    lx, ly = ox + 3 * 16, oy + 5 * 16; ring(bot, (lx - 1, ly - 1, lx + 14, ly + 14))
    zoom_pair(bot, False, False)
    name_box(bot, "Tail Cave", "Level 1", chip=("Island", tint(IT["dmap"], DEEP)))
    return top, bot

# ================================================================ render + audit
index = []
for name, title, note, group_, fn in SCREENS:
    TOUCH.clear(); im = compose(*fn())
    im.save(f"{OUT}/{name}.png")
    small, gap, pair = audit()
    index.append(dict(name=name, title=title, note=note, group=group_, touch_boxes=len(TOUCH), under_32=small,
                      min_drawn_gap=gap, gap_pair=pair,
                      drawn_under_32=[f"{l} {b[2]-b[0]+1}x{b[3]-b[1]+1}" for l, _, b, _ in TOUCH if min(b[2]-b[0]+1, b[3]-b[1]+1) < T]))
    print(f"{name:18s} touch {len(TOUCH):2d}  under {T}: {small or 'none'}  min gap {gap} {pair or ''}")
json.dump(index, open(f"{OUT}/index.json", "w"), ensure_ascii=False, indent=1)
print("ok", len(index), "screens ->", OUT)
