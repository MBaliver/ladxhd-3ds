#!/usr/bin/env python3
"""Beta 0.9 menus, v6: the v5.2 parchment kit plus what carries over from the NFSU2 3DS port
(docs/bottom-screen-ui.md there):
  * touch floor 32 px, checked by an audit (every touch box is recorded; index.json lists misses)
  * one skeleton on every bottom screen: optional folder tabs on top, content, the action bar
  * templates: slot picker, list, grid, dialog, in-game HUD (inventory / map)
  * a top-screen cue pointing down when the screen waits for an action on the bottom
  * the in-game map full-bleed with floating chips (zoom, place strip), as NFSU2's free-roam map
  * a tap activates directly; every touch target also has its button
usage: menu_mockups_v6.py <HD game dir> <fonts dir> <captures dir> <out dir>
"""
import os, sys, json
HERE = os.path.dirname(os.path.abspath(__file__))
_src = open(os.path.join(HERE, "menu_mockups_v5.py")).read()
exec(_src.split("\nindex = []")[0])
from PIL import Image, ImageDraw
SCREENS.clear()

T = 32                                   # touch floor (NFSU2: 32 px)
BAR_Y, BAR_H = 192, 32                   # bar y 192..223; inner border at 231 -> 8 px clear
TOUCH = []
def touch(box, label):
    x0, y0, x1, y1 = [int(v) for v in box]; TOUCH.append((label, x1 - x0 + 1, y1 - y0 + 1))

_action5 = action
def action(im, box, label, level, **kw):
    touch(box, f"{level}:{label}"); _action5(im, box, label, level, **kw)

def action_bar(im, back="Back", secondary=(), primary=None, primary_acc="green", primary_g="A"):
    """The skeleton's footer, 32 px tall: Back pill | secondaries (destructive first) | primary."""
    x = 13
    if back: w = tertiary_w(back); action(im, (x, BAR_Y, x + w - 1, BAR_Y + BAR_H - 1), back, "tertiary"); x += w + 6
    n = len(secondary)
    if n:
        sw = min(70, int((BW - 13 - 100 - 6 - x - 6 * (n - 1)) / n))
        for sec in secondary: action(im, (x, BAR_Y, x + sw - 1, BAR_Y + BAR_H - 1), level="secondary", **sec); x += sw + 6
    if primary: action(im, (BW - 13 - 100, BAR_Y - 1, BW - 14, BAR_Y + BAR_H), primary, "primary", acc=primary_acc, g=primary_g)

def cue(im, t, cx, cy):
    """Top-screen attention cue (NFSU2 '▼ PAUSE ▼'): the action is on the touch screen below."""
    w = SM.width(t) + 30; x0 = int(cx - w / 2)
    shape(im, (x0, cy - 7, x0 + w, cy + 7), 6, DARK, outline=DARK, hl=(84, 56, 44, 255))
    d = ImageDraw.Draw(im)
    for x in (x0 + 8, x0 + w - 13): d.polygon([(x, cy - 2), (x + 5, cy - 2), (x + 2, cy + 2)], fill=KNOB)
    ink_text(im, t, cx, cy, PAGE)

def scrollbar(im, x, y0, y1, first, shown, total):
    """Draggable list bar (NFSU2 uiListBar): DEEP track, gold thumb sized to the visible part."""
    shape(im, (x, y0, x + 5, y1), 2, ROW, outline=EDGE)
    h = (y1 - y0) * shown / total; ty = y0 + (y1 - y0 - h) * first / max(1, total - shown)
    shape(im, (x, int(ty), x + 5, int(ty + h)), 2, KNOB, outline=DARK)

def hud_tabs(im, active):
    """In-game bottom: Items / Map folder tabs on the left, the START Menu pill on the right."""
    labels = [(IT["sword1"], "Items"), (IT["dmap"], "Map")]
    for k, (ic, lab) in enumerate(labels):
        x = 8 + k * 92; on = k == active; ty = 0 if on else 4
        shape(im, (x, ty, x + 88, 32), 4, PAGE if on else ROW, outline=DARK, hl=(252, 244, 222, 255) if on else ROW_HI)
        if not on: ImageDraw.Draw(im).line((x + 1, 31, x + 87, 31), fill=DEEP)
        w = ic.width + 4 + SM.width(lab); sx = x + 44 - w / 2
        im.alpha_composite(ic, (int(sx), int(ty + 16 - ic.height / 2))); text(im, lab, sx + ic.width + 4, 0, TXT, vcenter=ty + 16)
        touch((x, 0, x + 88, 32), f"tab:{lab}")      # hit box runs to the screen edge
    x0 = BW - 8 - 76; shape(im, (x0, 0, BW - 8, 27), 5, PILL, outline=DARK, hl=PILL_HI)
    gx = x0 + 8; ink_text(im, "START", gx + 15, 13, KNOB); text(im, "Menu", gx + 34, 0, PAGE, vcenter=13)
    touch((x0, 0, BW - 8, 31), "pill:Menu")            # hit box runs to the tab line
    return 8 + active * 92, 88

G6 = "v6 · kit pergaminho + lições do NFSU2"
GH = "v6 · tela de baixo durante o jogo (HUD)"

# ================================================================ slot picker template
@screen("select", "Player Select · modelo seletor de slot", "Modelo seletor de slot, também usado em Copy e Erase. Em cima fica a informação densa do save focado e o aviso ▼ Choose a file ▼ apontando para baixo. Embaixo ficam três faixas de 296×44 (um toque abre o save) e a barra de 32 px: Ⓑ Back · Ⓨ Erase · Ⓧ Copy · Ⓐ START.", G6)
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
    cue(top, "Choose a file", TW / 2, 214)
    bot = Image.new("RGBA", (BW, BH), BG_IN); B = (4, 4, BW - 5, BH - 5); parchment(bot, B, corners=False)
    for i, sv in enumerate(SAVES):
        y = 13 + i * 56; sel = i == 0; box = (20, y, BW - 21, y + 47)
        strip_sel(bot, box, sel); touch(box, f"slot{i + 1}")
        nbadge(bot, i + 1, 40, y + 24, sel)
        sp = link_sprite(sv["cloak"]) if sv else tint(link_sprite("green", False), DEEP)
        bot.alpha_composite(sp, (58, y + 24 - sp.height // 2))
        text(bot, sv["name"] if sv else L("main_menu_new_game", "New Game"), 80, 0, TXT, HD if sv else SM, vcenter=y + 24)
        if sv: hearts(bot, BW - 30 - 7 * 9, y + 20, min(7, sv["maxh"]), min(28, sv["hp"]))
        if sel: bot.alpha_composite(FAIRY, (10, y + 24 - FAIRY.height // 2))
    action_bar(bot, "Back", [dict(label="Erase", acc="red", g="Y", hold=0), dict(label="Copy", acc="blue", g="X")], "START")
    return top, bot

# ================================================================ dialog template
@screen("erase", "Erase · modelo diálogo", "Modelo diálogo, também usado em Quit e nas confirmações. Em cima, tudo o que será perdido: a ficha do save, os instrumentos e o tempo, com o aviso ▼. Embaixo, uma pergunta curta e a barra. Aqui a primária é vermelha (Ⓐ HOLD), a única exceção ao verde, e se enche enquanto o Ⓐ ou o dedo fica pressionado por 1 s.", G6)
def v_erase():
    s = SAVES[0]
    top = scene_top(70); P = (12, 8, TW - 13, TH - 7); parchment(top, P)
    banner(top, "ERASE FILE 1", TW / 2, 16); meander(top, 40, 360, 42)
    save_card(top, 40, 56, 320, s)
    instruments_block(top, 40, 360, 106, s)
    place_line(top, 40, 360, 150, "Mabe Village", "Saved 12 min ago")
    text(top, "This file and its progress will be gone for good.", TW / 2, 0, (140, 36, 28, 255), align="c", vcenter=176)
    cue(top, "Confirm on the touch screen", TW / 2, 214)
    bot = Image.new("RGBA", (BW, BH), BG_IN); B = (4, 4, BW - 5, BH - 5); parchment(bot, B, corners=False)
    text(bot, "Erase Link's file?", BW / 2, 0, TXT, HD, "c", vcenter=70)
    text(bot, "Hold to confirm.  Let go to cancel.", BW / 2, 0, TXT2, align="c", vcenter=96)
    nbadge(bot, 1, BW // 2 - 28, 136, True); sp = link_sprite("green"); bot.alpha_composite(sp, (BW // 2 - 8, 136 - sp.height // 2))
    bx = (BW - 13 - 100, BAR_Y - 1, BW - 14, BAR_Y + BAR_H)
    action_bar(bot, "Cancel", (), "HOLD", primary_acc="red")
    fill_w = int((bx[2] - bx[0] - 4) * 0.4); d = ImageDraw.Draw(bot)
    d.rectangle((bx[0] + 2, bx[3] - 4, bx[0] + 2 + fill_w, bx[3] - 2), fill=KNOB)        # 1 s hold progress (40 %)
    return top, bot

# ================================================================ grid template
@screen("name", "New Game · modelo grade", "Modelo grade, também usado no inventário. Em cima, as casas do nome, o retrato e onde o nome aparece. Embaixo, as abas de pasta com 32 px, as teclas de 32×32 px (um toque digita) e a barra Ⓑ Cancel · Ⓨ Delete · Ⓧ Space · Ⓐ DONE.", G6)
def v_name():
    top = scene_top(40); P = (12, 8, TW - 13, TH - 7); parchment(top, P)
    banner(top, L("main_menu_new_game", "New Game").upper(), TW / 2, 16); meander(top, 40, 360, 42)
    text(top, "What is your name?", TW / 2, 0, TXT2, align="c", vcenter=58)
    name = "Link"
    for k in range(10):
        x = int(TW / 2 - 5 * 26 + k * 26); inset(top, (x, 68, x + 21, 93), lit=k < len(name))
        if k < len(name): ink_text(top, name[k], x + 11, 80, TXT, HD)
        if k == len(name): ImageDraw.Draw(top).rectangle((x + 4, 88, x + 17, 89), fill=ACC["green"][0])
    portrait(top, 40, 108); text(top, f"{len(name)} / 10 letters", 84, 0, TXT, vcenter=116)
    text(top, "Marin and the islanders will call you this.", 84, 0, TXT2, vcenter=132)
    meander(top, 40, 360, 154)
    text(top, "Hold B to clear the whole name.", 40, 0, TXT2, vcenter=172)
    bot = Image.new("RGBA", (BW, BH), BG_IN)
    tx, tw = tabs_row(bot, ["ABC", "abc", "ÀÉÇ", "123"], 0, 22, BW - 23, shoulder=True)
    for k in range(4): touch((22 + k * (tw + 2), 0, 22 + k * (tw + 2) + tw, 32), "tab")
    B = (4, 28, BW - 5, BH - 5); parchment(bot, B, corners=False); open_tab(bot, int(tx), int(tx + tw), 28)
    chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ.,-'!?&"
    cols, kw, kh, gx, gy = 9, 32, 32, 1, 2
    x0 = (BW - (cols * kw + (cols - 1) * gx)) // 2
    for i, ch in enumerate(chars[:36]):
        r, c = divmod(i, cols); x, y = x0 + c * (kw + gx), 37 + r * (kh + gy); sel = i == 11
        if sel: shape(bot, (x, y, x + kw - 1, y + kh - 1), 3, SEL, outline=DARK, hl=(255, 250, 236, 255))
        else: shape(bot, (x, y, x + kw - 1, y + kh - 1), 3, ROW, outline=EDGE, hl=ROW_HI); ImageDraw.Draw(bot).line((x + 2, y + kh - 2, x + kw - 3, y + kh - 2), fill=EDGE)
        ink_text(bot, ch, x + kw / 2, y + kh / 2 - 1, TXT, HD if ch.isalpha() else SM)
        if sel: ImageDraw.Draw(bot).rectangle((x + 4, y + kh - 5, x + kw - 5, y + kh - 4), fill=ACC["green"][0])
        touch((x, y, x + kw - 1, y + kh - 1), "key")
    action_bar(bot, "Cancel", [dict(label="Delete", g="Y"), dict(label="Space", g="X")], "DONE")
    return top, bot

# ================================================================ list template (root): pause
@screen("pause", "Pausa · modelo lista (raiz)", "Modelo lista. Em cima, o jogo escurecido, a ficha e o aviso ▼ PAUSED ▼ (NFSU2) apontando para as escolhas. Embaixo, 4 faixas de 36 px com ícone e a fada no foco. 'Quit without Saving' é vermelha e abre o diálogo. Ⓑ Resume fica no canto fixo.", G6)
def v_pause():
    top = top_game(); P = (40, 22, 360, 196); parchment(top, P)
    banner(top, "LINK", TW / 2, 30); meander(top, 56, 344, 56)
    save_card(top, 56, 68, 288, SAVES[0])
    instruments_block(top, 56, 344, 118, SAVES[0])
    place_line(top, 56, 344, 172, "Tail Cave", "Saved 12 min ago")
    cue(top, "PAUSED", TW / 2, 218)
    bot = Image.new("RGBA", (BW, BH), BG_IN); B = (4, 4, BW - 5, BH - 5); parchment(bot, B, corners=False)
    RED_T = (140, 36, 28, 255)
    opts = [(L("game_menu_settings", "Settings"), tint(ICON["gearIcon"], DEEP), TXT), ("Save & Continue", tint(SAVEI, DEEP), TXT),
            ("Save & Quit", tint(SAVEI, DEEP), TXT), ("Quit without Saving", quit_icon(RED_T), RED_T)]
    for k, (o, ic, col) in enumerate(opts):
        y = 12 + k * 43; sel = k == 0; box = (28, y, BW - 21, y + 36)
        strip_sel(bot, box, sel); touch(box, o)
        bot.alpha_composite(ic, (40, y + 18 - ic.height // 2)); text(bot, o, 62, 0, col, vcenter=y + 18)
        if sel: bot.alpha_composite(FAIRY, (12, y + 18 - FAIRY.height // 2))
    action_bar(bot, "Resume")
    return top, bot

# ================================================================ list template: settings
SET_PAGES = ["game", "redux", "camera", "video", "audio", "controls"]
@screen("settings_audio", "Settings · modelo lista", "Mesmo modelo lista. Abas de pasta de 32 px com Ⓛ Ⓡ, linhas de 32 px (4 visíveis) e uma barra de rolagem que se arrasta (NFSU2 uiListBar), além do D-pad. Os valores se alinham à direita. Em cima ficam a página, o nome, o ícone, a descrição, o que está tocando, o padrão e o passo.", G6)
def v_settings():
    pi = [p[0] for p in PAGES].index("audio"); key, hkey, rows = PAGES[pi]
    top = top_game(); P = (40, 30, 360, 204); parchment(top, P)
    k0, v0 = rows[0]
    text(top, L(hkey, key).replace(" Settings", "") + "  -  1 of 6", TW / 2, 0, TXT2, align="c", vcenter=42)
    banner(top, L(k0, k0), TW / 2, 50); meander(top, 56, 344, 76)
    inset(top, (56, 88, 75, 107), lit=True); ic = IT["ocarina"]; top.alpha_composite(ic, (66 - ic.width // 2, 98 - ic.height // 2))
    text(top, DESC.get(k0, "Volume of the music."), 84, 0, TXT, vcenter=94)
    text(top, "Music, fanfares and the jingles of the shop.", 84, 0, TXT2, vcenter=108)
    meander(top, 56, 344, 124)
    for k, (a, b) in enumerate([("Now playing", "Tail Cave"), ("Default", "80"), ("Step", "10 %")]):
        y = 140 + k * 16; text(top, a, 56, 0, TXT2, vcenter=y); text(top, b, 344, 0, TXT, align="r", vcenter=y)
    text(top, "Changes are heard at once; SAVE keeps them.", TW / 2, 0, TXT2, align="c", vcenter=190)
    bot = Image.new("RGBA", (BW, BH), BG_IN)
    icons = [(tint(PAGE_ICON[pk], DEEP) if pk == "game" else PAGE_ICON[pk]) for pk in SET_PAGES]
    tx, tw = tabs_row(bot, icons, pi)
    for k in range(6): touch((22 + k * (tw + 2), 0, 22 + k * (tw + 2) + tw, 32), "tab")
    B = (4, 28, BW - 5, BH - 5); parchment(bot, B, corners=False); open_tab(bot, int(tx), int(tx + tw), 28)
    d = ImageDraw.Draw(bot); VR = 262
    for i, (k, v) in enumerate(rows[:4]):
        y = 38 + i * 37; sel = i == 0; cy = y + 16; box = (16, y, BW - 50, y + 31)
        strip_sel(bot, box, sel); touch(box, L(k, k))
        if sel: sel_mark(bot, box)
        text(bot, L(k, k), 26, 0, TXT, vcenter=cy)
        if isinstance(v, bool): knob_toggle(bot, VR - 27, cy, v)
        elif isinstance(v, int):
            px = VR - 20 - 100; pips(bot, px, cy, 10, round(v / 10)); text(bot, str(v), VR, 0, TXT, align="r", vcenter=cy)
            if sel:
                d.polygon([(px - 8, cy), (px - 5, cy - 3), (px - 5, cy + 3)], fill=DEEP); ex = px + 101
                d.polygon([(ex + 3, cy), (ex, cy - 3), (ex, cy + 3)], fill=DEEP)
        else: text(bot, str(v), VR, 0, TXT, align="r", vcenter=cy)
    scrollbar(bot, BW - 31, 38, 184, 0, 4, len(rows))
    touch((BW - 44, 38, BW - 12, 184), "scrollbar (drag zone)")         # 33 px drag zone around the 6 px bar
    action_bar(bot, "Cancel", (), "SAVE")
    return top, bot

# ================================================================ in-game HUD: inventory
# equipped items live in their button slot, not in the grid (LADX swaps them)
INV = [("hookshot", None), ("magicRod", None), ("pegasusBoots", None), ("ocarina", None), ("shovel", None),
       ("boomerang", None), ("stonelifter", None), (None, None), (None, None), (None, None),
       (None, None), (None, None), (None, None), (None, None), (None, None)]
EQUIP = {"X": "feather", "Y": "bow", "A": "shield", "B": "sword1", "L": "powder", "R": "bomb"}   # six buttons (L/R mappable)
COUNT = {"bomb": "20", "bow": "23", "powder": "15"}

def item_cell(im, x, y, name, count=None, lit=False, size=32):
    inset(im, (x, y, x + size - 1, y + size - 1), lit=lit)
    if name:
        spr = IT[name]; im.alpha_composite(spr, (x + size // 2 - spr.width // 2, y + size // 2 - spr.height // 2 - (3 if count else 0)))
        if count: ink_text(im, count, x + size - 9, y + size - 7, TXT)

@screen("game_inv", "Jogo · inventário", "O HUD fica embaixo durante o jogo, e em cima o jogo continua. Abas Items | Map de 32 px e a pílula START Menu no canto. À esquerda ficam os 6 botões mapeáveis: o losango X/Y/A/B como no 3DS, com L e R nos cantos de cima, onde ficam os gatilhos (com a opção Six Buttons desligada, L e R somem). À direita, a grade 5×3 de 32 px. Para equipar: toca o item (acende e vem o nome) e depois o botão, ou só aperta o botão físico com o item aceso. Embaixo ficam os itens passivos e as chaves.", GH)
def v_game_inv():
    top = Image.open(f"{CAP}/inv_armed.png").convert("RGBA").crop((0, 0, TW, TH))
    bot = Image.new("RGBA", (BW, BH), BG_IN)
    ax, aw = hud_tabs(bot, 0)
    B = (4, 28, BW - 5, BH - 5); parchment(bot, B, corners=False); open_tab(bot, ax, ax + aw, 28)
    cx, cy = 70, 110                                   # diamond pitch 34: columns 20 / 54 / 88
    for g, (dx, dy) in {"X": (0, -34), "Y": (-34, 0), "A": (34, 0), "B": (0, 34)}.items():
        x, y = cx + dx - 16, cy + dy - 16; item_cell(bot, x, y, EQUIP[g], COUNT.get(EQUIP[g]), lit=True)
        glyph_btn(bot, g, x - 3, y + 3, fill=INK); touch((x, y, x + 31, y + 31), f"slot {g}")
    # L / R shoulder slots on the top corners, where the 3DS triggers are (hidden when Six Buttons is off)
    for g, x in (("L", 20), ("R", 88)):
        y = 40; item_cell(bot, x, y, EQUIP[g], COUNT.get(EQUIP[g]), lit=True)
        glyph_btn(bot, g, x - 3, y + 3, fill=INK); touch((x, y, x + 31, y + 31), f"slot {g}")
    ink_text(bot, "+", cx, cy, DEEP)
    gx0, gy0 = 135, 44                                  # grid pitch 34 → ends at 302
    for i, (n, c) in enumerate(INV):
        r, col = divmod(i, 5); x, y = gx0 + col * 34, gy0 + r * 34; sel = n == "hookshot"
        item_cell(bot, x, y, n, c, lit=bool(n))
        if sel:
            ImageDraw.Draw(bot).rectangle((x - 1, y - 1, x + 32, y + 32), outline=DARK)
            ImageDraw.Draw(bot).rectangle((x + 4, y + 28, x + 27, y + 29), fill=ACC["green"][0])
        touch((x, y, x + 31, y + 31), f"item {n}")
    shape(bot, (135, 152, 302, 172), 3, SEL, outline=DARK)
    text(bot, "Hookshot", 143, 0, TXT, vcenter=162); text(bot, "now tap a button", 294, 0, TXT2, align="r", vcenter=162)
    meander(bot, 17, 303, 186)
    for k, (n, c) in enumerate([("flippers", None), ("potion", None), ("trade3", None), ("smallkey", "2"), ("shell", "7")]):
        item_cell(bot, 17 + k * 26, 200, n, c, lit=True, size=22)
    tag(bot, "Level 1 key", 302, 211, "count")
    return top, bot

# ================================================================ in-game HUD: island map (full-bleed)
MM = Image.open(f"{DATA}/Map Objects/minimap.png").convert("RGBA")
ISLAND = MM.crop((0, 0, 160, 144))
@screen("game_map", "Jogo · mapa da ilha", "Como o mapa do NFSU2: ocupa o painel inteiro, de borda a borda, a 2×, e se arrasta. Por cima flutuam o − / + de 32 px à direita, a pílula Recenter (só quando o mapa sai do lugar) e a faixa do lugar embaixo, com o nome e o marcador. Um toque num lugar mostra o nome, e o Link pisca onde está.", GH)
def v_game_map():
    top = Image.open(f"{CAP}/map.png").convert("RGBA").crop((0, 0, TW, TH))
    bot = Image.new("RGBA", (BW, BH), BG_IN)
    ax, aw = hud_tabs(bot, 1)
    B = (4, 28, BW - 5, BH - 5); parchment(bot, B, corners=False, deco=False); open_tab(bot, ax, ax + aw, 28)
    big_map = ISLAND.resize((320, 288), Image.NEAREST)
    win = (7, 31, 312, 232); ww, wh = win[2] - win[0] + 1, win[3] - win[1] + 1
    ox, oy = 0, 288 - wh
    bot.alpha_composite(big_map.crop((ox + 8, oy, ox + 8 + ww, oy + wh)), (win[0], win[1]))
    d = ImageDraw.Draw(bot); d.rectangle((win[0], win[1], win[2], win[1]), fill=DEEP)
    lx, ly = 92, 150
    d.ellipse((lx - 9, ly - 9, lx + 9, ly + 9), outline=KNOB); d.ellipse((lx - 10, ly - 10, lx + 10, ly + 10), outline=DARK)
    sp = link_sprite("green"); bot.alpha_composite(sp, (lx - sp.width // 2, ly - sp.height // 2))
    for k, lab in enumerate(("+", "-")):
        y = 44 + k * 38; shape(bot, (272, y, 303, y + 31), 4, SEL, outline=DARK, hl=(255, 250, 236, 255))
        ImageDraw.Draw(bot).rectangle((274, y + 29, 301, y + 30), fill=EDGE); ink_text(bot, lab, 288, y + 15, TXT, HD)
        touch((272, y, 303, y + 31), f"zoom {lab}")
    shape(bot, (16, 44, 98, 75), 5, PILL, outline=DARK, hl=PILL_HI); text(bot, "Recenter", 30, 0, PAGE, vcenter=60)
    touch((16, 44, 98, 75), "recenter")
    shape(bot, (16, 192, BW - 17, 223), 4, SEL, outline=DARK, hl=(255, 250, 236, 255))
    bot.alpha_composite(PIN, (26, 202)); text(bot, "Mabe Village", 40, 0, TXT, HD, vcenter=207)
    text(bot, "You are here", BW - 26, 0, TXT2, align="r", vcenter=207)
    return top, bot

# ================================================================ in-game HUD: dungeon map
@screen("game_dungeon", "Jogo · mapa da dungeon", "Mesmo modelo de mapa. Em cima, à esquerda, ficam as fichas do que já foi pego (mapa, bússola, Stone Beak, Nightmare Key) e as chaves pequenas. A pílula Island volta ao mapa da ilha. A faixa embaixo traz o nome e o andar. As salas com baú e o chefe vêm da arte do HD, a 2×.", GH)
def v_game_dungeon():
    top = Image.open(f"{CAP}/dungeon.png").convert("RGBA").crop((0, 0, TW, TH))
    bot = Image.new("RGBA", (BW, BH), BG_IN)
    ax, aw = hud_tabs(bot, 1)
    B = (4, 28, BW - 5, BH - 5); parchment(bot, B, corners=False, deco=False); open_tab(bot, ax, ax + aw, 28)
    cap = Image.open(f"{CAP}/dungeon.png").convert("RGBA").crop((40, 240, 360, 480))
    import numpy as np
    a = np.array(cap)[:, :, :3]; m = (abs(a[:, :, 0].astype(int) - 40) < 3) & (abs(a[:, :, 1].astype(int) - 48) < 3) & (abs(a[:, :, 2].astype(int) - 80) < 3)
    m[:, :170] = False                                   # the map panel is the right half of the HD bottom screen
    ys, xs = np.where(m); x0_, x1_ = xs.min(), xs.max() + 1
    rows_ = [y for y in range(ys.min(), ys.max() + 1) if m[y, x0_:x1_].mean() > 0.3]   # drop the HD panel strip under it
    dm = cap.crop((x0_, rows_[0], x1_, rows_[-1] + 1))
    k = 1 if dm.height > 150 else 2 if dm.height * 2 <= 150 else 1
    dm2 = dm.resize((dm.width * k, dm.height * k), Image.NEAREST) if k > 1 else dm
    win = (7, 31, 312, 232); shape(bot, win, 0, (40, 48, 80, 255), outline=(40, 48, 80, 255))
    bot.alpha_composite(dm2, (int(160 - dm2.width / 2), int(118 - dm2.height / 2)))
    for k_, n in enumerate(["dmap", "compass", "stonebeak", "nightmarekey"]):
        got = k_ < 2; item_cell(bot, 14 + k_ * 26, 38, n, None, lit=got, size=22)
        if not got: shape(bot, (15 + k_ * 26, 39, 34 + k_ * 26, 58), 2, ROW, outline=EDGE); ic = tint(IT[n], DEEP); bot.alpha_composite(ic, (25 + k_ * 26 - ic.width // 2, 49 - ic.height // 2))
    shape(bot, (14, 64, 64, 84), 3, SEL, outline=DARK); bot.alpha_composite(IT["smallkey"], (20, 67)); text(bot, "x 2", 34, 0, TXT, vcenter=74)
    shape(bot, (BW - 17 - 76, 38, BW - 17, 69), 5, PILL, outline=DARK, hl=PILL_HI); text(bot, "Island", BW - 17 - 60, 0, PAGE, vcenter=54)
    glyph_btn(bot, "X", BW - 17 - 74 + 4, 54, fill=WHITE) if False else None
    touch((BW - 17 - 76, 38, BW - 17, 69), "island")
    shape(bot, (16, 192, BW - 17, 223), 4, SEL, outline=DARK, hl=(255, 250, 236, 255))
    text(bot, "Tail Cave", 26, 0, TXT, HD, vcenter=207); tag(bot, "Level 1  -  1F", BW - 26, 207, "count")
    return top, bot

index = []
for name, title, note, group, fn in SCREENS:
    TOUCH.clear(); im = compose(*fn())
    im.save(f"{OUT}/{name}.png")
    small = [f"{l} {w}x{h}" for l, w, h in TOUCH if min(w, h) < T]
    index.append(dict(name=name, title=title, note=note, group=group, touch_boxes=len(TOUCH), under_32=small))
    print(f"{name:14s} touch {len(TOUCH):2d}  under {T}px: {small if small else 'none'}")
json.dump(index, open(f"{OUT}/index.json", "w"), ensure_ascii=False, indent=1)
print("ok", len(index), "screens ->", OUT)
