#!/bin/sh
# Create an isolated Azahar environment (config + nand + SD with game assets, packs and a save).
# usage: az-make-env.sh <dir> [--desktop]
#   default : muted (null audio sink), user's controller unbound, software renderer -> for headless/agents
#   --desktop: keeps the user's controller, audio and Vulkan -> for the instance the user plays on
. "$(dirname "$0")/env.sh"
AZ=$1; MODE=$2; [ -n "$AZ" ] || { echo "usage: $0 <dir> [--desktop]"; exit 1; }
mkdir -p "$AZ/config/azahar-emu" "$AZ/data/azahar-emu/sdmc/3ds/ladxhd/cache"
cp "$AZREAL/config/azahar-emu/qt-config.ini" "$AZ/config/azahar-emu/"
cp -r "$AZREAL/data/azahar-emu/nand" "$AZREAL/data/azahar-emu/sysdata" "$AZ/data/azahar-emu/"
cp "$AZREAL/data/azahar-emu/sdmc/3ds/dspfirm.cdc" "$AZ/data/azahar-emu/sdmc/3ds/"
L="$AZ/data/azahar-emu/sdmc/3ds/ladxhd"
cp -r "$GAME/Data" "$GAME/Content" "$L/"
cp -r "$PROJ/build/save" "$L/"
cp "$PROJ/assets-out/SoundEffects.pack" "$L/Content/"
cp "$PROJ/assets-out/textures.pak" "$PROJ/assets-out/animations.pak" "$L/cache/"
python3 -I - "$AZ/config/azahar-emu/qt-config.ini" "$AZ" "$MODE" <<'PY'
import sys, re
f, az, mode = sys.argv[1], sys.argv[2], sys.argv[3] if len(sys.argv) > 3 else ''
setv = {'nand_directory': az + '/data/azahar-emu/nand/', 'sdmc_directory': az + '/data/azahar-emu/sdmc/',
        'confirmClose': 'false'}
if mode != '--desktop':
    setv.update({'output_type': '1', 'volume': '0', 'graphics_api': '0'})
out = []
for line in open(f).read().split('\n'):
    k = line.split('=', 1)[0]
    if k in setv: line = k + '=' + setv[k]
    elif k.endswith('\\default') and k[:-8] in setv: line = k + '=false'
    if mode != '--desktop': line = re.sub(r'guid:[0-9a-f]{32}', 'guid:' + '0' * 32, line)
    out.append(line)
open(f, 'w').write('\n'.join(out))
PY
echo "env ready: $AZ ($([ "$MODE" = --desktop ] && echo desktop || echo muted/headless))"
