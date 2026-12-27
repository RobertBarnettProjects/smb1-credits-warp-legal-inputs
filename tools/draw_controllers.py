"""Draw two tiny pixel controllers on recorded game frames (needs frame images and pads_*.txt logs, not included). usage: draw_controllers.py framedir start end out.mp4 | framedir 0 0 out.png frame..."""
import functools, glob, subprocess, sys
from PIL import Image
V, A, B, OUT = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), sys.argv[4]
R, L, D, U, ST, SE, BB, AA = [1 << i for i in range(8)]
ON, BODY, EDGE, OFF, RED, TXT = (255, 224, 32), (188, 188, 188), (0, 0, 0), (40, 40, 40), (160, 24, 24), (0, 0, 0)
W, H = 47, 17
@functools.lru_cache(None)
def pad(v, n):
    im = Image.new("RGB", (W, H), EDGE); im.paste(BODY, (1, 1, W-1, H-1))
    box = lambda x, y, w, h, c: im.paste(c, (x, y, x+w, y+h))
    box(6, 6, 5, 5, OFF)                                  # D-pad: centre and four arms
    for bit, x, y in ((L, 2, 6), (R, 10, 6), (U, 6, 2), (D, 6, 10)): box(x, y, 5, 5, OFF)
    for bit, x, y in ((L, 2, 7), (R, 11, 7), (U, 7, 2), (D, 7, 11)):
        if v & bit: box(x, y, 4 if bit in (L, R) else 3, 3 if bit in (L, R) else 4, ON)
    box(17, 10, 4, 2, ON if v & SE else OFF); box(22, 10, 4, 2, ON if v & ST else OFF)
    for bit, x in ((BB, 29), (AA, 37)):                   # round B and A
        c = ON if v & bit else RED; box(x+1, 5, 5, 7, c); box(x, 6, 7, 5, c)
    glyph = {"P": ("111", "101", "111", "100", "100"), "1": ("010", "110", "010", "010", "111"), "2": ("111", "001", "111", "100", "111")}
    for i, ch in enumerate("P" + n):
        for y, row in enumerate(glyph[ch]):
            for x, b in enumerate(row):
                if b == "1": im.putpixel((18 + i*4 + x, 3 + y), TXT)
    return im
DIG = {"0": "01110 10001 10011 10101 11001 10001 01110", "1": "00100 01100 00100 00100 00100 00100 01110", "2": "01110 10001 00001 00110 01000 10000 11111",
       "3": "01110 10001 00001 00110 00001 10001 01110", "4": "00010 00110 01010 10010 11111 00010 00010", "5": "11111 10000 11110 00001 00001 10001 01110",
       "6": "00110 01000 10000 11110 10001 10001 01110", "7": "11111 00001 00010 00100 01000 01000 01000", "8": "01110 10001 10001 01110 10001 10001 01110", "9": "01110 10001 10001 01111 00001 00010 01100"}
@functools.lru_cache(4)
def counter(n):
    t = f"{n:04d}"; im = Image.new("RGB", (6*len(t) + 5, 13), EDGE)
    for i, ch in enumerate(t):
        for y, row in enumerate(DIG[ch].split()):
            for x, b in enumerate(row):
                if b == "1": im.putpixel((3 + 6*i + x, 3 + y), (255, 255, 255))
    return im
rows, END = {}, 10**9
for f in glob.glob(V + "/pads_*.txt"):
    for l in open(f): 
        a = l.split(); rows[int(a[0])] = (int(a[1], 16), int(a[2], 16))
        if a[3] == "2" and a[4] == "7": END = min(END, int(a[0]))   # World 8 ending mode
def frame(f):
    im = Image.open(f"{V}/g{f:05d}.png").convert("RGB")
    assert im.size in ((256, 240), (256, 224)), im.size
    y = im.size[1] - H - 5
    im.paste(pad(rows[f][0], "1"), (8, y)); im.paste(pad(rows[f][1], "2"), (256 - W - 8, y))
    c = counter(min(f, END)); im.paste(c, ((256 - c.size[0])//2, y + 2))
    return im.resize((im.size[0]*3, im.size[1]*3), Image.NEAREST)
if OUT.endswith(".png"):
    fs = [int(x) for x in sys.argv[5:]]; im = [frame(f) for f in fs]; sh = Image.new("RGB", (768*len(fs), im[0].size[1]))
    for i, x in enumerate(im): sh.paste(x, (768*i, 0))
    sh.save(OUT); print(im[0].size)
else:
    w, h = frame(A).size
    p = subprocess.Popen(["ffmpeg", "-v", "error", "-y", "-f", "rawvideo", "-pix_fmt", "rgb24", "-s", f"{w}x{h}", "-r", "601/10", "-i", "-", "-c:v", "libx264", "-threads", "3", "-crf", "18", "-pix_fmt", "yuv420p", OUT], stdin=subprocess.PIPE)
    for f in range(A, B): p.stdin.write(frame(f).tobytes())
    p.stdin.close(); print(A, B, "ffmpeg", p.wait())
