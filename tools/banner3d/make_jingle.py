#!/usr/bin/env python3
"""HOME Menu jingle: renders the opening of a GBS track (the HD's awakening.gbs) with
libgme, fades it out and writes a 16-bit stereo WAV for bannertool.

usage: make_jingle.py <awakening.gbs> <out.wav> [track=0] [seconds=3.0]
"""
import ctypes, struct, sys

gbs, out = sys.argv[1], sys.argv[2]
track = int(sys.argv[3]) if len(sys.argv) > 3 else 0
secs = float(sys.argv[4]) if len(sys.argv) > 4 else 3.0
RATE = 32728   # bannertool resamples anyway; keep it modest so the banner stays small

gme = ctypes.CDLL("libgme.so.0")
V, P, I = ctypes.c_void_p, ctypes.c_char_p, ctypes.c_int
gme.gme_open_file.argtypes = [P, ctypes.POINTER(V), ctypes.c_long]; gme.gme_open_file.restype = V
gme.gme_track_count.argtypes = [V]; gme.gme_track_count.restype = I
gme.gme_start_track.argtypes = [V, I]; gme.gme_start_track.restype = V
gme.gme_play.argtypes = [V, I, ctypes.POINTER(ctypes.c_short)]; gme.gme_play.restype = V
emu = ctypes.c_void_p()
err = gme.gme_open_file(gbs.encode(), ctypes.byref(emu), RATE)
if err: sys.exit(ctypes.string_at(err).decode())
print("tracks:", gme.gme_track_count(emu))
gme.gme_start_track(emu, track)
n = int(RATE * secs) * 2
buf = (ctypes.c_short * n)()
gme.gme_play(emu, n, buf)
fade = int(RATE * 0.8) * 2
samples = list(buf)
for i in range(fade):
    samples[n - fade + i] = int(samples[n - fade + i] * (1 - i / fade))
# skip leading silence
start = next((i for i, v in enumerate(samples) if abs(v) > 200), 0) & ~1
samples = samples[start:]
peak = max(1, max(abs(v) for v in samples))
samples = [int(v * 26000 / peak) for v in samples]   # normalise
data = struct.pack(f"<{len(samples)}h", *samples)
hdr = b"RIFF" + struct.pack("<I", 36 + len(data)) + b"WAVEfmt " + struct.pack("<IHHIIHH", 16, 1, 2, RATE, RATE * 4, 4, 16) \
    + b"data" + struct.pack("<I", len(data))
open(out, "wb").write(hdr + data)
print("ok", out, f"{len(samples) / 2 / RATE:.2f}s")
