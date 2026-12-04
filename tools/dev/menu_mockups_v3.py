#!/usr/bin/env python3
"""Beta 0.9 menus, v3: every screen rebuilt from the Zelda moodboard (docs/moodboard).

Reuses the assets, fonts, styles A/B and helpers of menu_mockups_all.py (everything above its
"screens" marker), then draws new layouts:
  * LADX file select: ONE serrated window on the bricks, the title plate sitting on its top
    border, slots separated by dotted rules, COPY / ERASE as words inside the window
  * ALBW: diamond number badges, a fixed (B) Back tab and an (A) action capsule on the touch screen
  * MM3D / ST / FSAE: each slot line summarises the save (hearts, sword/shield, instruments, time)
  * LA naming screen: one underlined cell per letter
  * TMC Quest Status: page plate with < > arrows on its sides + icon page tabs
  * PH / ST: icon + label tabs, capsule buttons; ALttP / ALBW: fairy cursor
usage: menu_mockups_v3.py <HD game dir> <fonts dir> <captures dir> <out dir>
"""
import os, sys, json
HERE = os.path.dirname(os.path.abspath(__file__))
src = open(os.path.join(HERE, "menu_mockups_all.py")).read()
exec(src.split("\nindex = []")[0])   # v2 setup, styles, helpers, SAVES/PAGES/DESC and its screens (not rendered)
from PIL import Image, ImageDraw

ICON = {n: Image.open(f"{FONTS}/{n}.png").convert("RGBA") for n in ("copyIcon", "gearIcon", "trashIcon")}
PAGE_ICON = {"game": ICON["gearIcon"], "redux": IT["feather"], "camera": IT["compass"], "video": IT["heartMeter"],
             "audio": IT["ocarina"], "controls": IT["pegasusBoots"]}

# ------------------------------------------------------------------ components
def glyph(im, ch, x, y, dark=True):
    """3DS button glyph: a filled circle with the letter (ALBW draws (B) Close like this)."""
    d = ImageDraw.Draw(im)
    d.ellipse((x, y, x + 12, y + 12), fill=(248, 248, 248, 255) if dark else (40, 40, 40, 255), outline=(0, 0, 0, 255))
    SM.center(im, ch, x + 6.5, y + 0, (20, 20, 20, 255) if dark else (248, 248, 248, 255))
    return x + 15

def capsule(im, st, box, label, kind="row", icon=None, g=None):
    """PH / ST capsule button: pill with bevel, optional sprite icon and button glyph."""
    d = ImageDraw.Draw(im); x0, y0, x1, y1 = box; r = (y1 - y0) // 2
    fills = {B: {"row": (22, 22, 34, 255), "sel": (52, 60, 112, 255), "danger": (96, 18, 28, 255)},
             A: {"row": (163, 163, 140, 255), "sel": (230, 230, 170, 255), "danger": (220, 160, 150, 255)}}[st]
    edge = (248, 248, 248, 255) if st is B else (0, 0, 0, 255)
    if kind == "sel": d.rounded_rectangle((x0 - 2, y0 - 2, x1 + 2, y1 + 2), r + 2, outline=(248, 248, 248, 255) if st is B else (40, 40, 40, 255), width=2)
    d.rounded_rectangle(box, r, fill=fills[kind], outline=edge if (st is A or kind == "sel") else (130, 130, 150, 255))
    d.line((x0 + r, y0 + 1, x1 - r, y0 + 1), fill=(255, 255, 255, 80) if st is B else (240, 240, 220, 255))
    d.line((x0 + r, y1 - 1, x1 - r, y1 - 1), fill=(0, 0, 0, 120) if st is B else (120, 120, 100, 255))
    parts_w = SM.width(label) + (icon.width + 4 if icon is not None else 0) + (15 if g else 0)
    x = (x0 + x1) / 2 - parts_w / 2; cy = (y0 + y1) // 2
    if g: x = glyph(im, g, int(x), cy - 6, st is B)
    if icon is not None: im.alpha_composite(icon, (int(x), cy - icon.height // 2)); x += icon.width + 4
    SM.draw(im, label, x, cy - 6, st.TEXT)

def diamond(im, n, cx, cy, on):
    d = ImageDraw.Draw(im)
    d.polygon([(cx, cy - 8), (cx + 8, cy), (cx, cy + 8), (cx - 8, cy)], fill=(160, 32, 40, 255) if on else (40, 40, 56, 255), outline=(248, 248, 248, 255))
    SM.center(im, str(n), cx + 0.5, cy - 6, (248, 248, 248, 255))

def plate(im, st, t, cx, y):
    """Title plate sitting ON the window's top border (LADX 'PLAYER SELECT', ALttP, TMC)."""
    d = ImageDraw.Draw(im); w = HD.width(t)
    box = (int(cx - w / 2 - 12), y, int(cx + w / 2 + 12), y + 22)
    if st is B: serrated(d, box, (0, 0, 0, 255))
    else:
        d.rounded_rectangle(box, 4, fill=(230, 230, 170, 255), outline=(0, 0, 0, 255), width=2)
        d.line((box[0] + 4, box[1] + 2, box[2] - 4, box[1] + 2), fill=(255, 255, 236, 255))
    HD.center(im, t, cx, y + 3, st.TEXT if st is A else (248, 248, 248, 255))

def dotted(d, x0, x1, y, col=(110, 110, 130, 255)):
    for x in range(x0, x1, 3): d.point((x, y), fill=col)

def back_tab(im, st, label="Back"):
    """ALBW / MM3D: the fixed (B) tab in the touch screen's bottom-left corner."""
    d = ImageDraw.Draw(im); w = SM.width(label) + 28
    box = (-6, BH - 24, w, BH + 6)
    d.rounded_rectangle(box, 6, fill=(160, 32, 40, 255), outline=(248, 248, 248, 255) if st is B else (0, 0, 0, 255), width=2)
    x = glyph(im, "B", 4, BH - 19); SM.draw(im, label, x, BH - 19, (248, 248, 248, 255))

def bricks_window(title):
    """Top screen outside the game: bricks + one big LADX window + plate on its border."""
    top = Image.new("RGBA", (TW, TH)); tile(top, BRICKS, (0, 0, TW, TH))
    d = ImageDraw.Draw(top); serrated(d, (22, 20, TW - 23, TH - 13), (0, 0, 0, 255))
    plate(top, B, title, TW / 2, 9)
    return top, d

def mini_equip(im, s, x, y):
    im.alpha_composite(IT["sword2" if s["sword2"] else "sword1"], (x, y - 3))
    im.alpha_composite(IT["mirror shield" if s["mirror"] else "shield"], (x + 10, y))

SCREENS.clear()

# ------------------------------------------------------------------ outside the game (B, LADX)
@screen("title", "Title", "Logo só em cima. Embaixo: a cena viva, PRESS START numa placa serrilhada (LADX) e a versão.", "Fora do jogo · estilo B (LADX)")
def v_title():
    top, bot = s_title()
    ov = ImageDraw.Draw(bot); serrated(ov, (BW // 2 - 62, 186, BW // 2 + 62, 208), (0, 0, 0, 255))
    SM.center(bot, "PRESS START", BW / 2, 190, (248, 248, 248, 255))
    return top, bot

@screen("select", "Player Select", "LADX: uma janela serrilhada nos tijolos, placa no topo, linhas com regra pontilhada e COPY · ERASE dentro dela. Cada linha resume o save (MM3D/ST): selo em losango (ALBW), Link na cor da túnica, corações, espada/escudo, instrumentos, mortes e tempo. A fada marca a linha. Embaixo: a ficha, Ⓐ Start em cápsula e Ⓑ Back fixo.", "Fora do jogo · estilo B (LADX)")
def v_select():
    top, d = bricks_window("PLAYER SELECT")
    for i, s in enumerate(SAVES):
        y = 38 + i * 52
        if i == 0: d.rounded_rectangle((34, y - 4, TW - 35, y + 42), 4, fill=(52, 60, 112, 255), outline=(248, 248, 248, 255), width=2)
        if i: dotted(d, 40, TW - 40, y - 6)
        diamond(top, i + 1, 52, y + 19, i == 0)
        if s:
            top.alpha_composite(big(link_sprite(s["cloak"])), (66, y + 3))
            SM.draw(top, s["name"], 100, y + 1, B.TEXT)
            hearts(top, 100, y + 17, min(7, s["maxh"]), min(s["hp"], 28))
            if s["maxh"] > 7: hearts(top, 100, y + 26, s["maxh"] - 7, max(0, s["hp"] - 28))
            mini_equip(top, s, 172, y + 3)
            for k in range(8):
                spr = IT[f"instrument{k}"]
                top.alpha_composite(spr if s["inst"][k] else tint(spr, (110, 110, 130, 255)), (198 + k * 17, y + 1))
            top.alpha_composite(CLOCK, (TW - 104, y + 22)); SM.draw(top, s["time"], TW - 93, y + 19, B.TEXT)
            top.alpha_composite(SKULL, (TW - 58, y + 22)); SM.draw(top, str(s["deaths"]), TW - 44, y + 19, B.ACC if s["deaths"] == 0 else B.TEXT)
        else:
            top.alpha_composite(tint(big(link_sprite("green", False)), (60, 60, 80, 255)), (66, y + 3))
            SM.draw(top, L("main_menu_new_game", "New Game"), 100, y + 13, B.DIM)
    dotted(d, 40, TW - 40, 192)
    SM.draw(top, "COPY", 120, 198, B.TEXT); SM.draw(top, "ERASE", 236, 198, B.TEXT)
    fairy(top, 26, 50)
    bot = BEACH.copy(); d = ImageDraw.Draw(bot); s = SAVES[0]
    serrated(d, (8, 10, BW - 9, 178), (0, 0, 0, 255)); plate(bot, B, s["name"].upper(), BW / 2, 2)
    # equipment cells (ALBW gear) + hearts
    for k, (spr, lab) in enumerate([(IT["sword1"], "L-1"), (IT["shield"], ""), (IT["cloak"], "")]):
        x = 20 + k * 30; d.rounded_rectangle((x, 32, x + 26, 58), 4, fill=(30, 30, 44, 255), outline=(170, 170, 185, 255))
        bot.alpha_composite(spr, (x + 13 - spr.width // 2, 45 - spr.height // 2))
    hearts(bot, 116, 36, s["maxh"], s["hp"])
    SM.draw(bot, f"{s['hp'] / 4:g} / {s['maxh']} hearts", 116, 46, B.DIM)
    for k, (ic, val) in enumerate([(CLOCK, s["time"]), (SKULL, str(s["deaths"])), (RUBY, str(s["rupees"])), (SHELL, str(s["shells"]))]):
        x = 20 + k * 74; bot.alpha_composite(ic, (x, 70)); SM.draw(bot, val, x + 12, 67, B.TEXT)
    dotted(d, 16, BW - 16, 86)
    SM.draw(bot, "Instruments of the Sirens", 20, 90, B.DIM); SM.right(bot, f"{sum(s['inst'])} / 8", BW - 20, 90, B.TEXT)
    for k in range(8):
        x = 20 + k * 36; got = s["inst"][k]
        d.rounded_rectangle((x, 108, x + 32, 140), 5, fill=(230, 230, 170, 255) if got else (30, 30, 42, 255), outline=(248, 248, 248, 255) if got else (120, 120, 140, 255))
        spr = big(IT[f"instrument{k}"]); bot.alpha_composite(spr if got else tint(spr, (120, 120, 140, 255)), (x, 108))
    SM.center(bot, "Koholint · Mabe Village", BW / 2, 152, B.DIM)
    capsule(bot, B, (92, 188, 228, 214), "Start", "sel", g="A")
    capsule(bot, B, (238, 188, 278, 214), "", "row", icon=ICON["copyIcon"]); capsule(bot, B, (284, 188, 316, 214), "", "danger", icon=ICON["trashIcon"])
    back_tab(bot, B)
    return top, bot

def name_v3(page):
    top, d = bricks_window(L("main_menu_new_game", "New Game").upper())
    SM.center(top, "What is your name?", TW / 2, 40, B.DIM)
    name = "João" if page == "acc" else "Link"
    for k in range(10):   # LA naming screen: one underlined cell per letter
        x = TW / 2 - 5 * 22 + k * 22
        if k < len(name): HD.center(top, name[k], x + 10, 66, B.TEXT)
        d.rectangle((x + 2, 88, x + 18, 89), fill=(248, 248, 248, 255) if k == len(name) else (110, 110, 130, 255))
    top.alpha_composite(big(link_sprite("green")), (TW // 2 - 14, 108))
    SM.center(top, f"{len(name)} / 10", TW / 2, 146, B.DIM)
    dotted(d, 40, TW - 40, 192)
    x = 96; x = glyph(top, "A", x, 198); x = SM.draw(top, "Type", x, 197, B.TEXT) + 14
    x = glyph(top, "B", x, 198); x = SM.draw(top, "Delete", x, 197, B.TEXT) + 14
    SM.draw(top, "START  Done", x, 197, B.TEXT)
    bot = BEACH.copy(); d = ImageDraw.Draw(bot); serrated(d, (4, 8, BW - 5, BH - 32), (0, 0, 0, 255))
    tabs = [("ABC", "up"), ("abc", "low"), ("ÀÉÇ", "acc"), ("123", "num")]
    for k, (lab, key) in enumerate(tabs):
        x = 16 + k * 74; capsule(bot, B, (x, 14, x + 66, 34), lab, "sel" if key == page else "row")
    chars = {"up": "ABCDEFGHIJKLMNOPQRSTUVWXYZ.,-'!?&", "acc": "ÁÀÂÃÄÉÈÊËÍÌÎÏÓÒÔÕÖÚÙÛÜÇÑáàâãéêíóôõúç"}[page if page in ("up", "acc") else "up"]
    cols, kw, kh = 9, 30, 34
    for i, ch in enumerate(chars[:36]):
        r, c = divmod(i, cols); x, y = 18 + c * (kw + 2), 42 + r * (kh + 2)
        sel = (page == "up" and i == 11) or (page == "acc" and i == 3)
        d.rounded_rectangle((x, y, x + kw, y + kh), 3, fill=(52, 60, 112, 255) if sel else (16, 16, 26, 255), outline=(248, 248, 248, 255) if sel else (90, 90, 110, 255), width=2 if sel else 1)
        HD.center(bot, ch, x + kw / 2, y + 5, B.TEXT) if False else SM.center(bot, ch, x + kw / 2, y + 8, B.TEXT)
        if sel: heart_cursor(bot, x + kw - 9, y + 2)
    capsule(bot, B, (60, BH - 28, 150, BH - 6), "Space", "row"); capsule(bot, B, (156, BH - 28, 236, BH - 6), "Delete", "row", g="B")
    capsule(bot, B, (242, BH - 28, BW - 6, BH - 6), "Done", "sel")
    back_tab(bot, B, "Cancel") if False else None
    return top, bot

@screen("name", "New Game · nome", "Tela de nome do LA: uma casa sublinhada por letra, a casa atual acesa e o contador 4 / 10. Embaixo, a grade ABC numa janela serrilhada, abas em cápsula, teclas grandes (30×28 px) e o coração no foco do d-pad.", "Fora do jogo · estilo B (LADX)")
def v_name(): return name_v3("up")
@screen("name_acc", "New Game · acentos", "Página de acentos latinos e pontuação.", "Fora do jogo · estilo B (LADX)")
def v_name_acc(): return name_v3("acc")

def slot_lines(top, d, sel, src=None):
    for i, s in enumerate(SAVES):
        y = 40 + i * 50
        if i == sel: d.rounded_rectangle((34, y - 4, TW - 35, y + 38), 4, fill=(52, 60, 112, 255), outline=(248, 248, 248, 255), width=2)
        if i: dotted(d, 40, TW - 40, y - 6)
        diamond(top, i + 1, 52, y + 17, i == sel)
        if s:
            top.alpha_composite(big(link_sprite(s["cloak"])), (66, y + 1)); SM.draw(top, s["name"], 100, y + 2, B.TEXT); hearts(top, 100, y + 19, min(7, s["maxh"]), min(28, s["hp"]))
            SM.right(top, s["time"], TW - 46, y + 12, B.TEXT)
        else: SM.draw(top, "Empty", 100, y + 11, B.DIM)
        if src == i:
            d.rounded_rectangle((TW - 150, y + 9, TW - 90, y + 25), 3, fill=(248, 200, 72, 255), outline=(0, 0, 0, 255)); SM.center(top, "FROM", TW - 120, y + 11, (0, 0, 0, 255))
        if i == sel: fairy(top, 26, y + 10)

@screen("copy", "Copy", "COPY dentro da janela LADX: a origem ganha a etiqueta FROM e a fada escolhe o destino. Embaixo, as duas fichas com a seta e as cápsulas Copy / Cancel.", "Fora do jogo · estilo B (LADX)")
def v_copy():
    top, d = bricks_window("COPY"); slot_lines(top, d, 2, src=0)
    dotted(d, 40, TW - 40, 192); SM.center(top, "Choose where to copy Link's adventure", TW / 2, 198, B.TEXT)
    bot = BEACH.copy(); d = ImageDraw.Draw(bot); serrated(d, (8, 10, BW - 9, 172), (0, 0, 0, 255)); plate(bot, B, "COPY?", BW / 2, 2)
    for k, (s, lab) in enumerate([(SAVES[0], "1"), (None, "3")]):
        x = 24 + k * 158; d.rounded_rectangle((x, 40, x + 114, 150), 5, fill=(16, 16, 26, 255), outline=(170, 170, 185, 255))
        diamond(bot, lab, x + 57, 54, k == 1)
        if s: bot.alpha_composite(big(link_sprite(s["cloak"])), (x + 43, 72)); SM.center(bot, s["name"], x + 57, 108, B.TEXT); hearts(bot, x + 29, 126, 7, 22)
        else: SM.center(bot, "Empty", x + 57, 96, B.DIM)
    d.polygon([(148, 86), (164, 96), (148, 106)], fill=(248, 200, 72, 255))
    capsule(bot, B, (60, 186, 180, 212), "Copy", "sel", g="A"); capsule(bot, B, (190, 186, 300, 212), "Cancel", "row")
    back_tab(bot, B)
    return top, bot

@screen("erase", "Erase", "ERASE: a linha some em vermelho; embaixo a ficha do save e uma cápsula 'Hold to erase' que enche em 1 s (ou segure Ⓐ). Soltar cancela.", "Fora do jogo · estilo B (LADX)")
def v_erase():
    top, d = bricks_window("ERASE"); slot_lines(top, d, 0)
    dotted(d, 40, TW - 40, 192); SM.center(top, "This cannot be undone", TW / 2, 198, (248, 150, 150, 255))
    bot = BEACH.copy(); d = ImageDraw.Draw(bot); serrated(d, (8, 10, BW - 9, 150), (0, 0, 0, 255)); plate(bot, B, "ERASE?", BW / 2, 2)
    bot.alpha_composite(big(link_sprite("green")), (BW // 2 - 14, 36)); SM.center(bot, "Link", BW / 2, 72, B.TEXT); hearts(bot, BW // 2 - 28, 88, 7, 22)
    SM.center(bot, "03:41 played · 3 / 8 instruments · 151 rupees", BW / 2, 104, B.DIM)
    box = (40, 160, BW - 40, 190); capsule(bot, B, box, "", "danger")
    d.rounded_rectangle((41, 161, 41 + int((box[2] - 41) * 0.55), 189), 14, fill=(208, 40, 56, 255))
    x = BW / 2 - (SM.width("Hold to erase") + 15) / 2; glyph(bot, "A", int(x), 169); SM.draw(bot, "Hold to erase", x + 15, 168, (248, 248, 248, 255))
    capsule(bot, B, (110, 200, 210, 224), "Cancel", "row")
    back_tab(bot, B)
    return top, bot

# ------------------------------------------------------------------ inside the game (A, stone)
def stone_window(im, box, title=None):
    d = ImageDraw.Draw(im); A.panel(d, box, "frame")
    x0, y0, x1, y1 = box; d.rounded_rectangle((x0 + 3, y0 + 3, x1 - 3, y1 - 3), 2, outline=(139, 139, 119, 255))   # inner rule (OoT3D stone)
    if title: plate(im, A, title, (x0 + x1) / 2, y0 - 10)
    return d

def tab_bar(im, active, tabs):
    """PH / ST touch bar: icon + label tabs along the bottom edge."""
    d = ImageDraw.Draw(im); w = BW // len(tabs)
    for k, (lab, ic) in enumerate(tabs):
        x = k * w; on = k == active
        d.rounded_rectangle((x + 2, BH - 30, x + w - 2, BH + 6), 6, fill=(230, 230, 170, 255) if on else (163, 163, 140, 255), outline=(0, 0, 0, 255), width=2 if on else 1)
        bw = ic.width + 4 + SM.width(lab); bx = x + w / 2 - bw / 2
        im.alpha_composite(ic, (int(bx), BH - 16 - ic.height // 2)); SM.draw(im, lab, bx + ic.width + 4, BH - 22, A.TEXT)

@screen("pause", "Pausa", "Janela de pedra com bisel e régua interna (OoT3D) e a placa PAUSED na borda. As opções são cápsulas e a fada é o cursor. Embaixo: a ficha do save, as 4 ações em cápsulas grandes com ícone e as abas Items / Map / Settings (ST/PH).", "Dentro do jogo · estilo A (pedra)")
def v_pause():
    top = top_ingame(); stone_window(top, (110, 40, TW - 110, 214), "PAUSED")
    opts = [("Return to Game", None), (L("game_menu_settings", "Settings"), None), ("Save & Continue", None), ("Quit to Menu", None)]
    for k, (o, _) in enumerate(opts):
        y = 62 + k * 36; capsule(top, A, (128, y, TW - 128, y + 26), o, "sel" if k == 0 else "row")
    fairy(top, 112, 68)
    bot = BOT_IN.copy(); d = stone_window(bot, (6, 8, BW - 6, 58))
    bot.alpha_composite(big(link_sprite("green")), (14, 18)); SM.draw(bot, "Link", 46, 14, A.TEXT); hearts(bot, 46, 31, 7, 22)
    bot.alpha_composite(CLOCK, (46, 42)); SM.draw(bot, "03:41", 57, 39, A.TEXT)
    for k in range(8):
        spr = IT[f"instrument{k}"]; bot.alpha_composite(spr if k < 3 else tint(spr, (110, 110, 96, 255)), (150 + k * 20, 26))
    acts = [("Resume", link_sprite("green")), ("Settings", ICON["gearIcon"]), ("Save", SAVEI), ("Quit", None)]
    for k, (lab, ic) in enumerate(acts):
        r, c = divmod(k, 2); x, y = 10 + c * 152, 70 + r * 62
        capsule(bot, A, (x, y, x + 146, y + 52), lab, "sel" if k == 0 else "row", icon=ic)
    tab_bar(bot, 0, [("Items", IT["sword1"]), ("Map", IT["dmap"]), ("Settings", ICON["gearIcon"])])
    return top, bot

def settings_v3(pi):
    key, hkey, rows = PAGES[pi]
    top = top_ingame(); stone_window(top, (34, 146, TW - 34, 226))
    k0 = rows[0][0]
    top.alpha_composite(big(PAGE_ICON[key]), (48, 158)); HD.draw(top, L(k0, k0), 88, 156, A.TEXT)
    words, lines, cur = DESC.get(k0, "What this option does, in one line (EN + PT-BR).").split(), [], ""
    for w_ in words:   # wrap to the window
        t_ = (cur + " " + w_).strip()
        if SM.width(t_) > TW - 34 - 88 - 10: lines.append(cur); cur = w_
        else: cur = t_
    lines.append(cur)
    for n_, ln in enumerate(lines[:2]): SM.draw(top, ln, 88, 178 + n_ * 12, A.TEXT)
    SM.draw(top, "Live preview behind this box", 88, 206, A.DIM)
    bot = BOT_IN.copy(); d = stone_window(bot, (4, 4, BW - 4, BH - 4))
    # TMC: page plate with < > on its sides, icon tabs for every page
    title = L(hkey, key).replace(" Settings", "").upper()
    plate(bot, A, title, BW / 2, 8)
    for side, x in ((-1, 30), (1, BW - 30)):
        d.polygon([(x + 6 * side, 19), (x - 6 * side, 12), (x - 6 * side, 26)], fill=(40, 40, 40, 255))
    SM.draw(bot, "L", 10, 13, A.TEXT); SM.right(bot, "R", BW - 9, 13, A.TEXT)
    for k, (pk, _, _) in enumerate(PAGES):
        x = BW / 2 - len(PAGES) * 15 + k * 30; on = k == pi
        d.rounded_rectangle((x, 36, x + 26, 60), 4, fill=(230, 230, 170, 255) if on else (163, 163, 140, 255), outline=(40, 40, 40, 255), width=2 if on else 1)
        ic = PAGE_ICON[pk]; bot.alpha_composite(ic, (int(x + 13 - ic.width / 2), 48 - ic.height // 2))
    for i, (k, v) in enumerate(rows[:5]):
        y = 68 + i * 28; A.panel(d, (12, y, BW - 12, y + 25), "sel" if i == 0 else "row")
        SM.draw(bot, L(k, k), 24, y + 6, A.TEXT)
        if isinstance(v, bool): toggle(d, BW - 48, y + 7, v, bot)
        elif isinstance(v, int):
            d.rounded_rectangle((BW - 120, y + 9, BW - 24, y + 15), 3, fill=(236, 236, 214, 255), outline=(0, 0, 0, 255))
            d.rounded_rectangle((BW - 120, y + 9, BW - 120 + int(96 * v / 100), y + 15), 3, fill=(206, 0, 41, 255), outline=(0, 0, 0, 255))
            SM.right(bot, str(v), BW - 128, y + 6, A.TEXT)
        else:
            SM.right(bot, f"< {v} >", BW - 22, y + 6, A.TEXT)
        if i == 0: heart_cursor(bot, 4, y + 9)
    if len(rows) > 5: SM.center(bot, f"more below · {len(rows) - 5}", BW / 2, 208, A.DIM)
    back_tab(bot, A)
    return top, bot

for _i, (_k, _h, _r) in enumerate(PAGES):
    screen(f"settings_{_k}", f"Settings · {L(_h, _k)}",
           ("TMC Quest Status: placa da página com setas < > nas laterais (L/R também), uma aba de ícone por página (engrenagem, pena, bússola, coração, ocarina, botas), linhas de 25 px e Ⓑ Back fixo. Em cima: ícone, nome e descrição da opção sobre o jogo, com o efeito ao vivo atrás." if _i == 0 else "Mesma estrutura; o ícone da página e a placa mudam."),
           "Dentro do jogo · estilo A (pedra)")(lambda _i=_i: settings_v3(_i))

@screen("quit", "Quit to Menu", "OoS: janela de pedra com placa e o ícone de save. As escolhas são cápsulas e a destrutiva é vermelha, com rótulo explícito.", "Dentro do jogo · estilo A (pedra)")
def v_quit():
    top = top_ingame(); stone_window(top, (80, 70, TW - 80, 170), "QUIT?")
    SM.center(top, "Progress since your last save will be lost.", TW / 2, 96, A.TEXT); top.alpha_composite(big(SAVEI), (TW // 2 - 14, 120))
    bot = BOT_IN.copy()
    for k, (lab, kind, ic) in enumerate([("Save & Quit", "sel", SAVEI), ("Quit without saving", "danger", None), ("Cancel", "row", None)]):
        capsule(bot, A, (24, 22 + k * 60, BW - 24, 68 + k * 60), lab, kind, icon=ic)
    fairy(bot, 8, 38); back_tab(bot, A)
    return top, bot

@screen("gameover", "Game Over", "LADX + PH: o logo GAME OVER sozinho em cima, com Link caído no jogo escurecido. Embaixo, cápsulas grandes (PH/ALBW) e a fada no cursor.", "Dentro do jogo · estilo A (pedra)")
def v_gameover():
    top = top_ingame(210); go = big(GAMEOVER, 3); top.alpha_composite(go, (TW // 2 - go.width // 2, 64))
    bot = darken(BOT_IN.copy(), 60)
    for k, (lab, kind) in enumerate([(L("gameover_continue", "Continue"), "sel"), ("Save & Quit", "row"), (L("gameover_quit", "Quit"), "row")]):
        capsule(bot, A, (50, 34 + k * 62, BW - 50, 80 + k * 62), lab, kind)
    fairy(bot, 30, 50)
    return top, bot

order = SCREENS
index = []
for name, title, note, group, fn in order:
    compose(*fn()).save(f"{OUT}/{name}.png"); index.append(dict(name=name, title=title, note=note, group=group))
json.dump(index, open(f"{OUT}/index.json", "w"), ensure_ascii=False, indent=1)
print("ok", len(index), "screens ->", OUT)
