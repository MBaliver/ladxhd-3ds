#!/usr/bin/env python3
"""v8 sample: the Quest tab redone after the three v7 critiques, and the Player Select footer A/B.

Quest: the v7 grid read as "Items, page 2". v8 gives it its own layout: the eight instruments in a ring
around the Wind Fish's egg (LA's own picture of the quest), and labelled shelves with counts for the
dungeon keys, the key items and the collection. Missing things are a dark silhouette with an outline,
never a name (no spoilers). Paused, the top screen becomes the Quest Status sheet; the bottom keeps
only the pictures (the name strip is gone, it repeated the top).

Footer: A = v7 bar (Back pill + secondaries + green primary). B = no bar: tapping a file starts it,
COPY and ERASE are two plates under the files, as in LADX's own file select; Back is a corner hint.
usage: menu_mockups_v8.py <HD game dir> <fonts dir> <captures dir> <out dir>
"""
import os, sys, json, math
HERE = os.path.dirname(os.path.abspath(__file__))
_src = open(os.path.join(HERE, "menu_mockups_v7.py")).read()
exec(_src.split("\nindex = []")[0])
from PIL import Image, ImageDraw
SCREENS.clear()
G8 = "v8 · amostra"

SIL = (150, 112, 86, 255)                      # silhouette ink: darker than ORN, reads as "a thing is missing"
def silhouette(spr): return tint(spr, SIL)

def egg(im, cx, cy):
    """The Wind Fish's egg, hand-drawn at 1x: 22x28, white shell, lilac shade, dark outline."""
    d = ImageDraw.Draw(im); w, h = 22, 28; x0, y0 = cx - w // 2, cy - h // 2
    d.ellipse((x0 - 1, y0 - 1, x0 + w, y0 + h), fill=DARK)
    d.ellipse((x0, y0, x0 + w - 1, y0 + h - 1), fill=(250, 246, 238, 255))
    d.ellipse((x0 + 9, y0 + 10, x0 + w - 2, y0 + h - 2), fill=(222, 210, 228, 255))
    d.ellipse((x0 + 4, y0 + 4, x0 + 8, y0 + 9), fill=WHITE)
    for (sx, sy) in ((x0 + 13, y0 + 6), (x0 + 6, y0 + 17), (x0 + 15, y0 + 19)):
        d.rectangle((sx, sy, sx + 2, sy + 1), fill=(176, 150, 196, 255))

def disc_cell(im, cx, cy, spr, got, focus=False, r=14):
    d = ImageDraw.Draw(im)
    if focus:
        d.ellipse((cx - r - 2, cy - r - 2, cx + r + 1, cy + r + 1), fill=DARK)
        d.ellipse((cx - r, cy - r, cx + r - 1, cy + r - 1), fill=SEL)
    else:
        d.ellipse((cx - r - 1, cy - r - 1, cx + r, cy + r), fill=EDGE if got else ORN)
        d.ellipse((cx - r, cy - r, cx + r - 1, cy + r - 1), fill=ROW)
        d.arc((cx - r, cy - r, cx + r - 1, cy + r - 1), 200, 340, fill=DEEP)        # recessed: dark top lip
    _paste_c(im, spr if got else silhouette(spr), (cx - r, cy - r, cx + r - 1, cy + r - 1))
    if focus: d.rectangle((cx - 6, cy + r - 5, cx + 5, cy + r - 4), fill=ACC["green"][0])

def shelf_label(im, t, count, x0, x1, y):
    label(im, t, x0, y, TXT2); label(im, count, x1, y, TXT, align="r")
    ImageDraw.Draw(im).line((x0, y + 6, x1, y + 6), fill=ORN)

def counter(im, spr, val, x, cy, got=True):
    im.alpha_composite(spr if got else silhouette(spr), (x, cy - spr.height // 2)); label(im, val, x + spr.width + 3, cy, TXT)

INSTR = ["Full Moon Cello", "Conch Horn", "Sea Lily's Bell", "Surf Harp", "Wind Marimba", "Coral Triangle", "Organ of Evening Calm", "Thunder Drum"]
DUNG = ["Tail Cave", "Bottle Grotto", "Key Cavern", "Angler's Tunnel", "Catfish's Maw", "Face Shrine", "Eagle's Tower", "Turtle Rock"]
KEYS = [("dkey1", "Tail Key", True), ("dkey2", "Slime Key", True), ("dkey3", "Angler Key", False), ("dkey4", "Face Key", False), ("dkey5", "Bird Key", False)]

def quest_bottom(focus=0, paused=True):
    s = SAVES[0]; bot = Image.new("RGBA", (BW, BH), BG_IN); hud_panel(bot, 1)
    # left: the ring of instruments around the egg
    shelf_label(bot, "Instruments", f"{sum(s['inst'])}/8", COL_L, 150, 42)
    cx, cy, R = 83, 118, 50
    egg(bot, cx, cy)
    for k in range(8):
        a = -math.pi / 2 + k * math.pi / 4; x, y = round(cx + R * math.cos(a)), round(cy + R * math.sin(a))
        disc_cell(bot, x, y, IT[f"instrument{k}"], s["inst"][k], focus=(k == focus))
        touch((x - 16, y - 16, x + 15, y + 15), f"instrument {k}")
    # right: labelled shelves
    X0, X1 = 164, COL_R
    shelf_label(bot, "Dungeon Keys", "2/5", X0, X1, 42)
    for k, (n, _, got) in enumerate(KEYS):
        x = X0 + k * 28; inset(bot, (x, 52, x + 25, 79)); _paste_c(bot, IT[n] if got else silhouette(IT[n]), (x, 52, x + 25, 79))
        if not got: label(bot, str(k + 1), x + 21, 74, TXT2, align="r")
        touch((x - 1, 50, x + 26, 81), n)
    shelf_label(bot, "Key Items", "", X0, X1, 92)
    for k, (n, got) in enumerate([("flippers", True), ("potion", True), ("cloak", False), ("trade3", True)]):
        x = X0 + k * 36; inset(bot, (x, 102, x + 31, 133))
        spr = IT[n] if n != "cloak" else IT[n].crop((0, 0, 16, 15))
        _paste_c(bot, spr if got else silhouette(spr), (x, 102, x + 31, 133)); touch((x, 102, x + 31, 133), n)
    shelf_label(bot, "Collection", "", X0, X1, 144)
    for k, (n, v, got) in enumerate([("goldLeaf", "3/5", True), ("heartMeter", "2/4", True), ("shell", "7", True), ("ocarina1", "1/3", True)]):
        x = X0 + k * 36; counter(bot, IT[n], v, x, 162, got); touch((x - 2, 150, x + 33, 181), n)
    # footer: place + wallet (paused: START resumes, written in ink)
    if paused: put_at(bot, group([("g", "START", INK, WHITE), ("t", "Resume", TXT)], 4), COL_L, 205)
    else: bot.alpha_composite(PIN, (COL_L, 199)); label(bot, "Mabe Village", COL_L + 14, 205, TXT)
    wallet(bot, 205)
    return bot

def quest_top(focus=0):
    s = SAVES[0]; top = top_dim("inv_armed", a=170); parchment(top, (12, 8, TW - 13, TH - 7))
    banner(top, "QUEST STATUS", TW / 2, 14); meander(top, 28, 372, 40)
    # left column: the eight instruments, names only once found
    label(top, "Instruments of the Sirens", 28, 56, TXT2); label(top, "3 of 8", 196, 56, TXT, align="r")
    for k in range(8):
        y = 70 + k * 13; got = s["inst"][k]
        if k == focus: shape(top, (26, y - 6, 198, y + 6), 2, SEL, outline=EDGE)
        top.alpha_composite(IT[f"instrument{k}"] if got else silhouette(IT[f"instrument{k}"]), (30, y - 6 + (13 - IT[f"instrument{k}"].height) // 2 + 0))
        label(top, INSTR[k] if got else "? ? ?", 50, y, TXT if got else TXT2)
        label(top, f"L{k + 1}", 196, y, TXT2, align="r")
    # right column: keys, key items, collection
    x0, x1 = 214, 372
    label(top, "Dungeon Keys", x0, 56, TXT2); label(top, "2 of 5", x1, 56, TXT, align="r")
    label(top, "Tail Key, Slime Key", x0, 70, TXT)
    label(top, "Key Items", x0, 90, TXT2)
    label(top, "Flippers, Secret Medicine", x0, 104, TXT); label(top, "Trade: Hibiscus", x0, 117, TXT)
    label(top, "Collection", x0, 137, TXT2)
    for k, (a, b) in enumerate([("Golden Leaves", "3 of 5"), ("Heart Pieces", "2 of 4"), ("Secret Shells", "7 · next at 10"), ("Songs", "1 of 3")]):
        y = 151 + k * 13; label(top, a, x0, y, TXT); label(top, b, x1, y, TXT2, align="r")
    meander(top, 28, 372, 180)
    label(top, "Full Moon Cello — found in Tail Cave. The first", 28, 196, TXT)
    label(top, "of the eight instruments that wake the Wind Fish.", 28, 209, TXT2)
    tri_down(top, 366, 213, DEEP)
    return top

@screen("quest_paused", "Quest · pausa (ficha completa em cima)", "Refeita do zero. Embaixo, os 8 instrumentos em anel em volta do ovo do Wind Fish (a imagem do próprio LA), e à direita três prateleiras com rótulo e contagem: Dungeon Keys, Key Items e Collection (folhas, pedaços de coração, conchas, canções). O que falta é silhueta escura, sem nome; as chaves que faltam mostram o número da dungeon. Em cima, com o jogo pausado, o Quest Status: os nomes, os totais, o próximo prêmio das conchas e a descrição do item focado. A faixa de nome de baixo saiu: ela repetia a de cima.", G8)
def v_quest_paused(): return quest_top(), quest_bottom()

@screen("quest_play", "Quest · jogando (em cima, o jogo)", "A mesma aba com o jogo correndo: em cima fica o jogo, embaixo só as figuras. Um toque num item mostra o nome numa fala breve (não desenhada aqui). Embaixo, o lugar atual e as rupias, como na aba Items.", G8)
def v_quest_play():
    top = Image.open(f"{CAP}/inv_armed.png").convert("RGBA").crop((0, 0, TW, TH))
    return top, quest_bottom(focus=-1, paused=False)

# ---------------------------------------------------------------- Player Select footer A/B
RED, RED_LO = ACC["red"][0], ACC["red"][2]
def select_B(mode=None, hold=None):
    """mode None: tap a file to play. mode 'erase': touch and HOLD a file for 1 s; the strip fills red
    from the left while the finger stays down; letting go early cancels. No extra dialog."""
    if mode == "erase":
        s = SAVES[0]; top = card_top(70)
        banner(top, "LINK", TW / 2, 16); meander(top, 40, 360, 42)
        save_card(top, 40, 56, 320, s); instruments_block(top, 40, 360, 106, s)
        place_line(top, 40, 360, 150, "Mabe Village", "Saved 12 min ago")
        cue(top, "Keep holding: this file will be gone for good.", TW // 2, 184, (140, 36, 28, 255))
    else:
        top, _ = select_screen()
    bot = Image.new("RGBA", (BW, BH), BG_IN); parchment(bot, (4, 4, BW - 5, BH - 5), corners=False)
    for i, sv in enumerate(SAVES):
        y = 12 + i * 50; sel = i == 0; box = (28, y, COL_R, y + 43)
        off = mode == "erase" and sv is None
        if off: shape(bot, box, 3, ROW, outline=EDGE)
        else: strip_sel(bot, box, sel)
        if mode == "erase" and sv:
            if sel and hold is not None:                    # the held strip fills red from the left
                fx = box[0] + 1 + int((box[2] - box[0] - 2) * hold)
                face = Image.new("RGBA", bot.size); shape(face, box, 3, (236, 170, 156, 255), outline=RED)
                bot.alpha_composite(face.crop((0, 0, fx + 1, bot.height)), (0, 0))
                ImageDraw.Draw(bot).line((fx + 1, box[1] + 2, fx + 1, box[3] - 2), fill=RED)
            ImageDraw.Draw(bot).rectangle((box[0] + 2, box[1] + 2, box[2] - 2, box[3] - 2), outline=RED)
        if not off: touch(box, f"slot{i + 1}")
        nbadge(bot, i + 1, 48, y + 22, sel and not off)
        sp = link_sprite(sv["cloak"]) if sv else tint(link_sprite("green", False), ORN if off else DEEP)
        bot.alpha_composite(sp, (66, y + 22 - sp.height // 2))
        if sv: label(bot, sv["name"], 88, y + 22, TXT, HD)
        else: label(bot, L("main_menu_new_game", "New Game") if not mode else "Empty", 88, y + 22, TXT2 if not off else EDGE)
        if mode == "erase" and sv and sel and hold is not None:
            put_at(bot, group([("t", "1 s", RED)]), COL_R - 10, y + 22, "r")
        if sel and mode is None: bot.alpha_composite(FAIRY, (12, y + 22 - FAIRY.height // 2))
        if sel and mode == "erase": bot.alpha_composite(tint(FAIRY, RED), (12, y + 22 - FAIRY.height // 2))
    if mode == "erase":
        label(bot, "Touch and hold a file to erase it.", BW // 2, 166, TXT, align="c")
        put_at(bot, group([("t", "Or hold", TXT2), ("g", "A", INK, WHITE), ("t", "for 1 second. Let go to stop.", TXT2)], 3), BW // 2, 182, "c")
        action(bot, (COL_L, 198, COL_L + 79, 229), "Done", "tertiary", g="B")
    else:
        for k, (lab, g, acc) in enumerate([("Copy", "X", "blue"), ("Erase", "Y", "red")]):
            x = 72 + k * 92; action(bot, (x, 162, x + 83, 193), lab, "secondary", acc=acc, g=g)
        action(bot, (COL_L, 198, COL_L + 79, 229), "Title", "tertiary", g="B")
        put_at(bot, group([("t", "Tap a file to play", TXT2)]), COL_R, 216, "r")
    return top, bot

@screen("select_A", "Player Select · rodapé A (v7)", "Como está na v7: barra com Ⓑ Back escuro, Ⓨ Erase e Ⓧ Copy como chips, e Ⓐ START verde grande à direita. O originality-critic acha que é o traço de NFSU2 que mais sobrou.", G8)
def v_select_A(): return select_screen()

@screen("select_B", "Player Select · rodapé B (sem barra)", "Sem barra: tocar a faixa já começa o jogo (é o primário), então o START some. COPY e ERASE viram duas placas centradas embaixo dos arquivos, como na tela de arquivos do LADX. O voltar é uma placa de 80×32 no canto (Ⓑ Title), desenhada do tamanho do toque.", G8)
def v_select_B(): return select_B()

@screen("select_B_erase", "Player Select · apagar (tocar e segurar)", "Erase não apaga nada: liga o modo. As faixas com save ganham filete vermelho e o slot vazio fica desligado. Para apagar, toque e segure a faixa do arquivo por 1 segundo: ela enche de vermelho da esquerda para a direita (aqui em 60 %), e soltar antes cancela. Não há diálogo extra. Pelos botões, o D-pad escolhe e segurar Ⓐ faz o mesmo. Em cima, a ficha de tudo o que será perdido, em vermelho. No fim, um som e o arquivo vira vazio; Ⓑ Done volta.", G8)
def v_select_B_erase(): return select_B("erase", 0.6)

# ---------------------------------------------------------------- Minish Cap arrangement (layout only, our parchment kit)
# One frame per page, the page name on a plate that bites into the top-left corner, two side tabs (◀ ▶)
# at mid-height to turn pages (SELECT does the same), and a dark name strip under the frame.
FR = (6, 16, 313, 192)                         # the page frame
STRIP = (88, 197, 231, 236)                    # dark name strip between the two page buttons
PAGEBTN = [(4, 197, 83, 236), (236, 197, 315, 236)]   # 80x40 drawn = touch (~15x7.7 mm on a small N3DS)
PAGES_TMC = [("Items", "sword1"), ("Quest", "instrument0"), ("Map", "dmap")]

def tmc_frame(bot, page):
    parchment(bot, FR, corners=True)
    # page plate, top-left, overlapping the frame
    t = PAGES_TMC[page][0].upper() if page != 1 else "QUEST STATUS"
    w = HD.width(t) + 30; shape(bot, (4, 3, 4 + w, 25), 3, ROW, outline=DARK, hl=ROW_HI)
    bot.alpha_composite(IT[PAGES_TMC[page][1]], (9, 6)); text(bot, t, 25, 0, TXT, HD, vcenter=14)
    # page buttons: big, at the thumb's reach, drawn box = touch box; neighbour page icon + name + arrow
    for side, nb in ((0, (page - 1) % 3), (1, (page + 1) % 3)):
        box = PAGEBTN[side]; x0, y0, x1, y1 = box
        shape(bot, box, 4, ROW, outline=DARK, hl=ROW_HI); ImageDraw.Draw(bot).rectangle((x0 + 2, y1 - 3, x1 - 2, y1 - 1), fill=BTN_LIP)
        name, ic = PAGES_TMC[nb]
        parts = [("icon", IT[ic]), ("t", name, TXT)]
        if side == 1:                                   # SELECT = next page: its hint lives inside this button, small
            put(bot, group(parts, 4), (x0, y0, x1 - 10, y1 - 13))
            put(bot, group([("t", "SELECT", DEEP)]), (x0, y1 - 15, x1 - 10, y1 - 4))
        else:
            put(bot, group(parts, 4), (x0 + 10, y0, x1, y1 - 3))
        d = ImageDraw.Draw(bot); ay = (y0 + y1) // 2 - 1
        for k in range(5):
            if side == 0: d.line((x0 + 7 + k, ay - k, x0 + 7 + k, ay + k), fill=TXT)
            else: d.line((x1 - 7 - k, ay - k, x1 - 7 - k, ay + k), fill=TXT)
        touch(box, f"page {name}")
    shape(bot, STRIP, 3, INK, outline=DARK)

def strip_mid(bot, g):
    if isinstance(g, str): g = group([("t", g, PAGE)])
    put(bot, g, STRIP)

def big_cell(bot, box, spr, val=None, focus=False, k=2):
    inset(bot, box) if not focus else shape(bot, box, 3, SEL, outline=DARK)
    x0, y0, x1, y1 = box; b = big(spr, k)
    _paste_c(bot, b, (x0, y0, x1, y1 - (8 if val else 0)))
    if val: label(bot, val, (x0 + x1) // 2, y1 - 8, TXT, align="c")
    if focus: ImageDraw.Draw(bot).rectangle((x0 + 8, y1 - 3, x1 - 8, y1 - 2), fill=ACC["green"][0])
    touch(box, "big")

def quest_tmc(paused=True):
    s = SAVES[0]; bot = Image.new("RGBA", (BW, BH), BG_IN); tmc_frame(bot, 1)
    # left: four big cells (counters you grow), like TMC's figurine / heart / scroll / kinstone bag
    cells = [("heartMeter", "2/4"), ("shell", "x7"), ("goldLeaf", "3/5"), ("trade3", None)]
    for i, (n, v) in enumerate(cells):
        x = 26 + (i % 2) * 58; y = 32 + (i // 2) * 54; big_cell(bot, (x, y, x + 51, y + 49), IT[n], v)
    # right: the instruments in a ring around the egg (TMC's element cluster)
    cx, cy, R = 224, 90, 46
    ImageDraw.Draw(bot).ellipse((cx - R - 17, cy - R - 17, cx + R + 16, cy + R + 16), fill=ROW, outline=ORN)
    egg(bot, cx, cy)
    for k in range(8):
        a = -math.pi / 2 + k * math.pi / 4; x, y = round(cx + R * math.cos(a)), round(cy + R * math.sin(a))
        disc_cell(bot, x, y, IT[f"instrument{k}"], s["inst"][k], focus=(k == 0 and paused))
        touch((x - 16, y - 16, x + 15, y + 15), f"instrument {k}")
    # bottom-left: the five dungeon keys in one long recessed box (TMC's long empty box)
    inset(bot, (26, 140, 137, 187))
    for k, (n, _, got) in enumerate(KEYS):
        x = 30 + k * 21; _paste_c(bot, IT[n] if got else silhouette(IT[n]), (x, 143, x + 19, 169))
        label(bot, str(k + 1), x + 10, 178, TXT if got else TXT2, align="c")
    touch((26, 140, 137, 187), "dungeon keys")
    # bottom-right: key items as plates (where TMC has SLEEP / SAVE)
    for k, (n, got) in enumerate([("flippers", True), ("potion", True), ("cloak", False), ("ocarina1", True)]):
        x = 152 + k * 38; box = (x, 156, x + 33, 187)
        spr = IT[n] if n != "cloak" else IT[n].crop((0, 0, 16, 15))
        inset(bot, box); _paste_c(bot, big(spr) if got else big(silhouette(spr)), box); touch(box, n)
    if paused: tmc_strip = group([("g", "START", PAGE, INK), ("t", "Resume", PAGE)], 4)
    else: tmc_strip = "Mabe Village"
    # strip: paused -> START Resume + rupees; playing -> place + rupees (a tapped item's name replaces the place)
    strip_mid(bot, tmc_strip)
    return bot

def quest_top2():
    s = SAVES[0]; top = top_dim("inv_armed", a=170); parchment(top, (12, 8, TW - 13, TH - 7))
    banner(top, "QUEST STATUS", TW / 2, 14); meander(top, 28, 372, 40)
    label(top, "Instruments of the Sirens", 28, 55, TXT2); label(top, "3 of 8", 200, 55, TXT, align="r")
    for k in range(8):
        y = 72 + k * 17; got = s["inst"][k]; spr = IT[f"instrument{k}"]
        if k == 0: shape(top, (25, y - 8, 202, y + 8), 2, SEL, outline=EDGE)
        top.alpha_composite(spr if got else silhouette(spr), (30, y - spr.height // 2))
        label(top, INSTR[k] if got else "? ? ?", 52, y, TXT if got else TXT2); label(top, f"L{k + 1}", 198, y, TXT2, align="r")
    x0, x1 = 218, 372
    label(top, "Dungeon Keys", x0, 55, TXT2); label(top, "2 of 5", x1, 55, TXT, align="r")
    label(top, "Tail Key, Slime Key", x0, 70, TXT)
    label(top, "Key Items", x0, 90, TXT2); label(top, "Flippers, Medicine", x0, 105, TXT); label(top, "Trade: Hibiscus", x0, 119, TXT)
    label(top, "Collection", x0, 139, TXT2)
    for k, (a, b) in enumerate([("Golden Leaves", "3 of 5"), ("Heart Pieces", "2 of 4"), ("Shells", "7 (next: 10)"), ("Songs", "1 of 3")]):
        y = 154 + k * 15; label(top, a, x0, y, TXT); label(top, b, x1, y, TXT2, align="r")
    meander(top, 28, 372, 214); cue(top, "Full Moon Cello, from Tail Cave.", TW // 2, 224)
    return top

@screen("tmc_quest", "TMC · Quest Status (pausa)", "Disposição do Minish Cap, tema nosso. Placa do nome no canto de cima à esquerda mordendo a moldura; dois botões de página grandes nas pontas da faixa de baixo (80×40 px, uns 15×7,7 mm num N3DS comum, desenho = área de toque, ao alcance do polegar), com o ícone e o nome da página vizinha; o SELECT avança como o botão da direita, e a dica dele fica dentro desse botão, pequena (sem selo solto no canto). À esquerda, 4 casas grandes com o que cresce (pedaços de coração, conchas, folhas, item de troca). À direita, os 8 instrumentos em anel em volta do ovo, no lugar dos elementos do TMC. Embaixo à esquerda, a caixa comprida com as 5 chaves de dungeon; à direita, onde o TMC tem SLEEP/SAVE, os itens-chave. Faixa escura embaixo. Em cima, o Quest Status completo.", G8)
def v_tmc_quest(): return quest_top2(), quest_tmc()

def items_tmc(paused=False):
    bot = Image.new("RGBA", (BW, BH), BG_IN); tmc_frame(bot, 0)
    # 5x3 grid of owned items (TMC's 4x4), top-left
    for i, n in enumerate(INV):
        r, c = divmod(i, 5); x, y = 116 + c * 36, 34 + r * 36
        item_cell(bot, x, y, n, COUNT.get(n), LEVEL.get(n), focus=(i == 0)); touch((x, y, x + 31, y + 31), f"item {n}")
    # equip column on the right, the 3DS button diamond (TMC shows its A/B badges top-right)
    S2 = {"L": (24, 34), "R": (76, 34), "X": (50, 70), "Y": (24, 106), "A": (76, 106), "B": (50, 142)}
    for g, (x, y) in S2.items():
        n = EQUIP[g]; item_cell(bot, x, y, n, COUNT.get(n), LEVEL.get(n), badge=g); touch((x, y, x + 31, y + 31), f"slot {g}")
    # bottom row: bottles-like row = the quick counters TMC keeps under the grid
    for k, (n, v) in enumerate([("bomb", "20"), ("arrow", "23"), ("powder", "15")]):
        x = 116 + k * 60; inset(bot, (x, 150, x + 51, 181)); bot.alpha_composite(IT[n], (x + 8, 166 - IT[n].height // 2)); label(bot, v, x + 44, 166, TXT, align="r")
    strip_mid(bot, "Hookshot")
    return bot

@screen("tmc_items", "TMC · Items (jogando)", "Mesma moldura. Os 6 botões do 3DS em losango à esquerda (L R em cima, X, Y A, B), como na v7, e a grade 5×3 dos itens à direita, no lugar da 4×4 do TMC. Embaixo da grade, os consumíveis com contagem. A faixa escura dá o nome do item focado: com o jogo correndo, a tela de cima é o jogo, então aqui não repete nada.", G8)
def v_tmc_items():
    return Image.open(f"{CAP}/inv_armed.png").convert("RGBA").crop((0, 0, TW, TH)), items_tmc()

@screen("tmc_dungeon", "TMC · Map numa dungeon", "Como o mapa de dungeon do TMC: à esquerda, a coluna de andares (aqui um andar só, com o Link e a caveira do chefe), e embaixo dela as três casas de itens da dungeon (mapa, bússola, Stone Beak). À direita, a janela escura com as salas. As chaves pequenas ficam no canto da janela. A faixa escura embaixo traz o nome da dungeon.", G8)
def v_tmc_dungeon():
    top = Image.open(f"{CAP}/dungeon.png").convert("RGBA").crop((0, 0, TW, TH))
    bot = Image.new("RGBA", (BW, BH), BG_IN); tmc_frame(bot, 2)
    inset(bot, (24, 34, 89, 142))
    for k, f in enumerate(["2F", "1F", "B1"]):
        y = 44 + k * 32; on = f == "1F"
        shape(bot, (36, y, 77, y + 27), 2, SEL if on else ROW, outline=DARK if on else EDGE)
        text(bot, f, 57, 0, TXT if on else TXT2, HD, align="c", vcenter=y + 14); touch((32, y - 2, 81, y + 29), f"floor {f}")
    bot.alpha_composite(BOSS, (79, 52))
    pt = link_sprite("green"); bot.alpha_composite(pt, (25, 90 - pt.height // 2))
    for k, (n, got) in enumerate([("dmap", True), ("compass", True), ("stonebeak", False)]):
        x = 24 + k * 23; inset(bot, (x, 148, x + 20, 187)); _paste_c(bot, IT[n] if got else silhouette(IT[n]), (x, 148, x + 20, 187))
    NAVY = (40, 48, 80, 255); shape(bot, (96, 34, 299, 187), 2, NAVY, outline=DARK)
    cols = [c for c, r in DUNGEON]; rows_ = [r for c, r in DUNGEON]
    gw, gh = (max(cols) - min(cols) + 1) * 16, (max(rows_) - min(rows_) + 1) * 16
    ox = 96 + (200 - gw) // 2 - min(cols) * 16; oy = 36 + (150 - gh) // 2 - min(rows_) * 16
    for (c, r), kind in DUNGEON.items():
        x, y = ox + c * 16, oy + r * 16; visited = "v" in kind
        shape(bot, (x, y, x + 13, y + 13), 2, (176, 184, 216, 255) if visited else (88, 96, 140, 255), outline=(24, 28, 52, 255))
        if "c" in kind: _paste_c(bot, CHEST if not visited else tint(CHEST, (120, 128, 168, 255)), (x, y, x + 13, y + 13))
        if kind == "b": _paste_c(bot, BOSS, (x, y, x + 13, y + 13))
    lx, ly = ox + 3 * 16, oy + 5 * 16; ring(bot, (lx - 1, ly - 1, lx + 14, ly + 14))
    bot.alpha_composite(IT["smallkey"], (270, 40)); label(bot, "x2", 290, 46, PAGE, align="r")
    strip_mid(bot, "Tail Cave, Level 1")
    return top, bot

# ================================================================ v8b: layout A everywhere in game (island map, Items paused, Settings)
G8B = "v8 · disposição A: resto do jogo + Cheats e Camera"

def page_buttons(bot, left, right, hint_l=None, hint_r=None):
    """The two 80x40 page buttons of layout A. left/right = (icon, name) or None. hint = small key under the name."""
    for side, it, hint in ((0, left, hint_l), (1, right, hint_r)):
        if not it: continue
        box = PAGEBTN[side]; x0, y0, x1, y1 = box
        shape(bot, box, 4, ROW, outline=DARK, hl=ROW_HI); ImageDraw.Draw(bot).rectangle((x0 + 2, y1 - 3, x1 - 2, y1 - 1), fill=BTN_LIP)
        ic, name = it; parts = ([("icon", ic)] if ic is not None else []) + [("t", name, TXT)]
        inner = (x0 + 10, y0, x1, y1) if side == 0 else (x0, y0, x1 - 10, y1)
        if hint: put(bot, group(parts, 4), (inner[0], y0, inner[2], y1 - 13)); put(bot, group([("t", hint, DEEP)]), (inner[0], y1 - 15, inner[2], y1 - 4))
        else: put(bot, group(parts, 4), (inner[0], y0, inner[2], y1 - 3))
        d = ImageDraw.Draw(bot); ay = (y0 + y1) // 2 - 1
        for k in range(5):
            if side == 0: d.line((x0 + 7 + k, ay - k, x0 + 7 + k, ay + k), fill=TXT)
            else: d.line((x1 - 7 - k, ay - k, x1 - 7 - k, ay + k), fill=TXT)
        touch(box, f"page {name}")

def plate(bot, icon, t, sub=None):
    w = HD.width(t) + 30 + (SM.width(sub) + 8 if sub else 0)
    shape(bot, (4, 3, 4 + w, 25), 3, ROW, outline=DARK, hl=ROW_HI)
    bot.alpha_composite(icon, (9, 14 - icon.height // 2)); text(bot, t, 25, 0, TXT, HD, vcenter=14)
    if sub: label(bot, sub, 25 + HD.width(t) + 6, 15, TXT2)

def mid_button(bot, lab, g="START"):
    """Middle of the strip as a button (Settings): parchment plate, the key seal, the word."""
    x0, y0, x1, y1 = STRIP; shape(bot, STRIP, 4, ROW, outline=DARK, hl=ROW_HI)
    ImageDraw.Draw(bot).rectangle((x0 + 2, y1 - 3, x1 - 2, y1 - 1), fill=BTN_LIP)
    put(bot, group([("g", g, INK, WHITE), ("t", lab, TXT, HD)], 5), (x0, y0, x1, y1 - 3)); touch(STRIP, f"mid {lab}")

def segmented(bot, box, opts, on, sel=False):
    """Segmented choice: one recessed track, the chosen segment raised in SEL with a dark rim."""
    x0, y0, x1, y1 = box; n = len(opts); w = (x1 - x0 + 1) // n
    inset(bot, box)
    for k, o in enumerate(opts):
        sx0 = x0 + k * w; sx1 = x1 if k == n - 1 else sx0 + w - 1
        if k == on: shape(bot, (sx0 + 1, y0 + 1, sx1 - 1, y1 - 1), 2, SEL, outline=DARK, hl=(255, 250, 236, 255))
        elif k: ImageDraw.Draw(bot).line((sx0, y0 + 4, sx0, y1 - 4), fill=EDGE)
        put(bot, group([("t", o, TXT if k == on else TXT2)]), (sx0, y0, sx1, y1))
        touch((sx0, y0 - 4, sx1, y1 + 4), f"seg {o}")

ROWS_Y0, ROW_H, ROW_GAP = 32, 32, 4
LIST_R = 281                                       # rows end here, the scrollbar zone is 284..307
def set_row(bot, i, name, kind, val=None, sel=False, indent=0, disabled=False, warn=False):
    y = ROWS_Y0 + i * (ROW_H + ROW_GAP); box = (14 + indent, y, LIST_R, y + ROW_H - 1); cy = y + 15
    if disabled: shape(bot, box, 3, ROW, outline=EDGE)
    else: strip_sel(bot, box, sel); touch(box, name)
    if sel: sel_mark(bot, box)
    if indent: ImageDraw.Draw(bot).line((14 + indent // 2, y - ROW_GAP, 14 + indent // 2, cy), fill=EDGE); ImageDraw.Draw(bot).line((14 + indent // 2, cy, 14 + indent - 2, cy), fill=EDGE)
    col = EDGE if disabled else (ACC["red"][0] if warn else TXT)
    label(bot, name, 24 + indent, cy, col)
    VR = LIST_R - 8
    if kind == "toggle" and not disabled: knob_toggle(bot, VR - 27, cy, val)
    elif kind == "seg": segmented(bot, (VR - 170, y + 4, VR, y + ROW_H - 5), val[0], val[1], sel)
    elif kind == "sub": put_at(bot, group([("t", val or "", TXT2), ("t", ">", TXT, HD)], 5), VR, cy, "r")
    elif kind == "slider":
        px = VR - 20 - 100; pips(bot, px, cy, 10, round(val / 10)); label(bot, str(val), VR, cy, TXT, align="r")
    elif kind == "text": label(bot, val, VR, cy, EDGE if disabled else TXT, align="r")

SET7 = [("game", "Game"), ("redux", "Redux"), ("camera", "Camera"), ("video", "Video"), ("audio", "Audio"), ("controls", "Controls"), ("cheats", "Cheats")]
def set_icon(pk, col):
    return tint(SKULL, col) if pk == "cheats" else page_icon(pk, col)

def settings_bottom(pk, rows, first=0, total=None, sub=None, back=None, mid="Done"):
    bot = Image.new("RGBA", (BW, BH), BG_IN); parchment(bot, FR, corners=True)
    i = [p for p, _ in SET7].index(pk)
    if sub: plate(bot, set_icon(pk, TXT), SET7[i][1].upper(), f"> {sub}")
    else: plate(bot, set_icon(pk, TXT), SET7[i][1].upper(), f"{i + 1}/7")
    for k, r in enumerate(rows): set_row(bot, k, *r)
    total = total or len(rows)
    if total > len(rows): scrollbar(bot, 292, ROWS_Y0, 172, first, len(rows), total); touch((282, ROWS_Y0, 313, 172), "scrollbar (drag)", (292, ROWS_Y0, 297, 172))
    if back: page_buttons(bot, back, None)
    else:
        pl, pr = SET7[(i - 1) % 7], SET7[(i + 1) % 7]
        page_buttons(bot, (set_icon(pl[0], DEEP), pl[1]), (set_icon(pr[0], DEEP), pr[1]), "L", "R")
    mid_button(bot, mid)
    return bot

def set_top(title, icon, lines, extra=None, warn=None, base="dungeon"):
    top = top_dim(base, a=150); P = (40, 44, 360, 232); parchment(top, P)          # below the HUD hearts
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

# ---------------------------------------------------------------- Cheats
CHEATS = [("Invincibility", False), ("Infinite Rupees", True), ("Infinite Magic Powder", False), ("Infinite Bombs", False),
          ("Infinite Arrows", False), ("Disable Clipping", False), ("One Hit Kills", False), ("Have All Items", False)]
@screen("set_cheats", "Settings › Cheats (7ª página)", "Página nova no mesmo molde de Settings da disposição A: placa CHEATS 7/7, lista de toggles e, embaixo, os botões de página grandes (L/R também trocam) com Done no meio (START). Rolado até o fim, foco em Have All Items. Em cima: o que faz, a faixa vermelha fixa 'Cheats mark this save' (o save ganha um selo CHEATS na Player Select e na pausa) e o que muda de verdade. Disable Clipping ganha o aviso do próprio HD na ficha dele.", G8B)
def v_set_cheats():
    top = set_top("HAVE ALL ITEMS", IT["sword2"],
                  [("Every equippable item, at its highest tier.", TXT), ("Turning it off gives back only what you found.", TXT2)],
                  [("Sword, Shield, Bracelet", "L-1 to L-2"), ("Bombs, Powder, Arrows", "30, 20, 30"), ("Cheats on in this file", "1 (Infinite Rupees)")],
                  warn="Cheats mark this save with a CHEATS seal.")
    rows = [(n, "toggle", v, n == "Have All Items") for n, v in CHEATS[4:]]
    return top, settings_bottom("cheats", rows, first=4, total=8)

@screen("set_cheats_confirm", "Cheats › ligar Have All Items", "Have All Items mexe no inventário, então ligar pede confirmação. Não é destrutivo (desligar devolve o que foi achado), por isso é um toque simples e não segurar, e o botão não é vermelho. Em cima, a lista exata do que entra e do que muda. Embaixo, a pergunta e os dois botões no mesmo lugar dos botões de página: Ⓑ Back à esquerda, Ⓐ Turn on no meio.", G8B)
def v_set_cheats_confirm():
    top = top_dim("dungeon", a=150); P = (40, 44, 360, 232); parchment(top, P)
    banner(top, "HAVE ALL ITEMS", TW / 2, 52); meander(top, 56, 344, 78)
    label(top, "These go into your bag now:", 56, 92, TXT2)
    for k, n in enumerate(["sword2", "mirror shield", "stonelifter", "hookshot", "magicRod", "pegasusBoots", "ocarina", "feather", "shovel", "boomerang", "bow", "bomb", "powder"]):
        x = 56 + (k % 13) * 22; inset(top, (x, 100, x + 19, 119)); _paste_c(top, IT[n], (x, 100, x + 19, 119))
    for k, (a, b) in enumerate([("Sword, Shield, Bracelet", "L-1 to L-2"), ("Bombs, Powder, Arrows", "30, 20, 30"), ("Your button slots", "kept")]):
        y = 134 + k * 14; label(top, a, 56, y, TXT2); label(top, b, 344, y, TXT, align="r")
    meander(top, 56, 344, 180)
    label(top, "Turn it off later and you get back only", TW // 2, 196, TXT, align="c")
    label(top, "the items you found yourself.", TW // 2, 210, TXT, align="c")
    bot = Image.new("RGBA", (BW, BH), BG_IN); parchment(bot, FR, corners=True)
    plate(bot, set_icon("cheats", TXT), "CHEATS", "> confirm")
    label(bot, "Turn it on?", BW // 2, 86, TXT, HD, "c")
    label(bot, "The list of what changes is on the top screen.", BW // 2, 112, TXT2, align="c")
    page_buttons(bot, (None, "Back"), None, "B")
    mid_button(bot, "Turn on", "A")
    return top, bot

# ---------------------------------------------------------------- Camera
@screen("set_camera", "Settings › Camera (tipo Custom)", "O Type vira um seletor segmentado Modern | Classic | Custom (o HD tem as três). Com Custom, a linha 'Customize Camera ›' entra recuada logo embaixo, ligada ao Type por um filete. As opções do Classic que não valem agora ficam desligadas (texto claro, sem alvo), e não escondidas, para a lista não pular. Em cima, o jogo fica a 100 % (a câmera precisa ser vista) com uma ficha baixa da linha focada.", G8B)
def v_set_camera():
    top = Image.open(f"{CAP}/dungeon.png").convert("RGBA").crop((0, 0, TW, TH))
    parchment(top, (20, 168, TW - 21, 230))
    label(top, "Type: Custom Camera", 36, 184, TXT); label(top, "camera 3/14", TW - 36, 184, TXT2, align="r")
    label(top, "Each kind of place picks Modern or Classic: see Customize Camera.", 36, 200, TXT2)
    label(top, "This room: Dungeons = Classic (the screen moves room by room).", 36, 214, TXT2)
    rows = [("Type", "seg", (["Modern", "Classic", "Custom"], 2), True), ("Customize Camera", "sub", "8 areas", False, 16),
            ("Map Discovery Fog", "toggle", True, False), ("Classic Border", "text", "Normal", False, 0, True)]
    return top, settings_bottom("camera", rows, first=0, total=14)

AREAS = [("Overworld", 0), ("Houses", 1), ("Caves", 1), ("Dungeons", 1), ("Castle", 0), ("Egg", 0), ("2D Maps", 1), ("Bosses", 0)]
@screen("set_camera_custom", "Camera › Customize (subpágina)", "Subpágina: a placa mostra CAMERA › Customize, e o botão da esquerda volta para Camera (Ⓑ), não sai do Settings. As 8 áreas do HD usam o mesmo seletor Modern | Classic, porque ON/OFF não diz nada aqui. Em cima, a área focada: um recorte do lugar e o que cada modo faz. Done salva tudo (START).", G8B)
def v_set_camera_custom():
    top = set_top("DUNGEONS", IT["dkey1"],
                  [("Modern: the camera follows Link smoothly.", TXT2), ("Classic: the screen moves room by room, like the GB.", TXT)],
                  [("Now", "Classic"), ("Default", "Modern"), ("Areas on Classic", "4 of 8")])
    rows = [(n, "seg", (["Modern", "Classic"], v), n == "Dungeons") for n, v in AREAS[1:5]]
    bot = settings_bottom("camera", rows, first=1, total=8, sub="Customize", back=(set_icon("camera", DEEP), "Camera"))
    return top, bot

# ---------------------------------------------------------------- island map + Items paused, layout A
@screen("tmc_map", "Map · ilha (disposição A)", "A ilha inteira na janela, sem − + (cabe a 1×): o zoom é um toque duplo no lugar, e um toque marca a região e dá o nome na faixa. O Link pisca na sala atual; a névoa cobre o que não foi explorado. Botões de página iguais aos das outras páginas.", G8B)
def v_tmc_map():
    top = Image.open(f"{CAP}/map.png").convert("RGBA").crop((0, 0, TW, TH))
    bot = Image.new("RGBA", (BW, BH), BG_IN); tmc_frame(bot, 2)
    W2 = (14, 32, 305, 187); map_window_box = W2
    shape(bot, W2, 2, SEA, outline=DARK)
    isl = island_img(); ix, iy = W2[0] + 1 + (W2[2] - W2[0] - 1 - isl.width) // 2, W2[1] + 1 + (W2[3] - W2[1] - 1 - isl.height) // 2
    bot.alpha_composite(isl, (ix, iy)); c, r = LINK_CELL
    ring(bot, (ix + c * 10, iy + r * 9, ix + c * 10 + 9, iy + r * 9 + 8))
    touch((ix, iy, ix + isl.width - 1, iy + isl.height - 1), "map: tap / double tap to zoom")
    strip_mid(bot, "Mabe Village")
    return top, bot

@screen("tmc_items_paused", "Items · pausa (D-pad)", "Pela pausa → Items: o jogo parado, então em cima vira a ficha do item focado (aqui o Hookshot) e os botões equipam (X Y A B L R). Embaixo, a mesma página, com a faixa dizendo START Resume. O SELECT e os botões de página continuam trocando de página.", G8B)
def v_tmc_items_paused():
    top = top_dim("inv_armed", a=150); P = (40, 30, 360, 216); parchment(top, P)
    banner(top, "HOOKSHOT", TW / 2, 38); meander(top, 56, 344, 64)
    inset(top, (56, 76, 87, 107)); _paste_c(top, IT["hookshot"], (56, 76, 87, 107))
    label(top, "Fires a chain that pulls you to what it hits", 98, 84, TXT)
    label(top, "and grabs items that are out of reach.", 98, 98, TXT)
    meander(top, 56, 344, 120)
    for k, (a, b) in enumerate([("Found in", "Catfish's Maw, Level 5"), ("Now on", "no button")]):
        y = 136 + k * 16; label(top, a, 56, y, TXT2); label(top, b, 344, y, TXT, align="r")
    put_at(top, group([("t", "Press", TXT2)] + [("g", g, INK, WHITE) for g in "XYABLR"] + [("t", "to equip it.", TXT2), ("tri", DEEP)], 3), TW // 2, 196, "c")
    bot = items_tmc()
    shape(bot, STRIP, 3, INK, outline=DARK); strip_mid(bot, group([("g", "START", PAGE, INK), ("t", "Resume", PAGE)], 4))
    return top, bot

index = []
for name, title, note, group_, fn in SCREENS:
    TOUCH.clear(); im = compose(*fn())
    im.save(f"{OUT}/{name}.png")
    small, gap, pair = audit()
    index.append(dict(name=name, title=title, note=note, group=group_, touch_boxes=len(TOUCH), under_32=small, min_drawn_gap=gap, gap_pair=pair))
    print(f"{name:14s} touch {len(TOUCH):2d}  under {T}: {small or 'none'}  min gap {gap} {pair or ''}")
json.dump(index, open(f"{OUT}/index.json", "w"), ensure_ascii=False, indent=1)
print("ok", len(index), "screens ->", OUT)
