#!/usr/bin/env python3
"""48x48 HOME Menu icon from the HD's own egg icon. usage: make_icon.py <Icon.png> <out.png>"""
import sys
from PIL import Image

e = Image.open(sys.argv[1]).convert("RGBA")
e = e.crop(e.getbbox())
e.thumbnail((46, 46), Image.LANCZOS)
b = Image.new("RGBA", (48, 48), (0, 0, 0, 0))
b.alpha_composite(e, ((48 - e.width) // 2, (48 - e.height) // 2))
b.save(sys.argv[2])
