"""The release's video: NiilBongo's real window, filmed while it plays the groove reel, under the reel's own sound (dev/video.sh runs it).

    python3 video.py <reel.mp3> <starts.txt> <film.exe> <out dir> <version> [wide|tall] [only these examples, by number: 2,11,...]

wide is the whole reel, 1920 x 1080. tall is a short for phones, 1080 x 1920: the examples that reel.txt names in its line "# short:". film.cpp plays each example again exactly as the reel does and
hands over its window 30 times a second; here the pads are cut out of it and set beside the groove's name, its pattern and, where a setting switches, that setting.
Colors, type and wordmark are the window's own, so a new look or kit shows up here by itself. Needs Pillow, numpy, ffmpeg, and Wine with a screen of 2600 x 1800 (DISPLAY).
"""
import os, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
import numpy as np
from PIL import Image, ImageDraw, ImageFont
reel, starts, film, outdir, V = sys.argv[1:6]; kind = sys.argv[6] if len(sys.argv) > 6 else "wide"
SHORT = next(([int(n) for n in l.split(":", 1)[1].split(",")] for l in open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "reel.txt"), encoding="utf-8") if l.startswith("# short:")), None); assert SHORT, 'reel.txt needs a line "# short: 1, 2, 3", the numbers of the short\'s examples'
here = os.path.dirname(os.path.abspath(__file__)); root = os.path.join(here, "..", "..", "..")
FPS, END, TALL = 30, 3.0, kind == "tall"; W, H = (1080, 1920) if TALL else (1920, 1080); ZOOM = 2.2 if TALL else 2.0  # ZOOM: the window's size, so that its pads need no scaling here
WORDS, QUIET, ACCENT, INK = (244, 246, 244), (178, 192, 185), (255, 208, 0), (20, 22, 21)
GROUND, BAND, EDGE, WELL, TRACK, LAMP = (28, 35, 32), (0, 104, 56), (250, 250, 246), (13, 16, 15), (58, 69, 64), (72, 220, 128)  # kSkins[0] in ui/DrumPanel.cpp
px = lambda *b: [int(round(v * ZOOM)) for v in b]
MARK, PADS, KNOBS = px(14, 10, 186, 54), px(7, 71, 481, 545), px(484, 398, 1032, 566)  # in the window at 100 %: the wordmark, the sixteen pads, FX and AGGRO
font = lambda size, bold=True: ImageFont.truetype(os.path.join(root, "ui", "fonts", "IBMPlexSansCondensed-%s.ttf" % ("SemiBold" if bold else "Medium")), size)
HEAD = 150 if TALL else 104
if TALL: X, COL, PAD_AT = 60, 960, ((W - PADS[2] + PADS[0]) // 2, 430); NAME_Y, NAME, ROLL = 186, 104, (60, 1506, 960, 190)
else: X, COL, PAD_AT = 64, 820, (W - 40 - (PADS[2] - PADS[0]), HEAD + 4 + (H - 10 - HEAD - 4 - (PADS[3] - PADS[1])) // 2); NAME_Y, NAME, ROLL = 170, 116, (64, 640, 820, 270)

rows = []
for line in open(os.path.join(here, "reel.txt"), encoding="utf-8"):
    if line.strip() and line[0] not in "#>": p = [q.strip() for q in line.split("|")]; rows.append(dict(spec=p[0], name=p[1].split(",")[0].replace(" + ", " +\n"), what=p[2].strip("()"), steps=len(p) > 3))
at = [tuple(map(float, l.split())) for l in open(starts)]; assert len(at) == len(rows), "the reel and reel.txt differ"
total = float(subprocess.run(["ffprobe", "-v", "error", "-show_entries", "format=duration", "-of", "csv=p=0", reel], capture_output=True, text=True, check=True).stdout)
for i, r in enumerate(rows): r["at"], r["music"] = at[i]; r["to"] = at[i + 1][0] if i + 1 < len(rows) else total
pick = [int(n) for n in sys.argv[7].split(",")] if len(sys.argv) > 7 else SHORT if TALL else range(1, len(rows) + 1)
show = [rows[n - 1] for n in pick]; t = 0
for r in show: r["frames"] = round((t + r["to"] - r["at"]) * FPS) - round(t * FPS); t += r["to"] - r["at"]  # whole pictures that never drift from the sound
assert not TALL or t + END < 60, "the short is longer than a minute"; work = tempfile.mkdtemp()

def shoot(spec, frames, second=False, zoom=ZOOM):
    return subprocess.Popen(["wine", film, str(round(zoom * 100)), "%.4f" % (frames / FPS), spec] + ["second"] * second, stdout=subprocess.PIPE, stderr=subprocess.PIPE, env=dict(PATH="/usr/bin:/bin", HOME=os.environ["HOME"], LC_ALL="C.UTF-8", DISPLAY=os.environ["DISPLAY"], WINEDEBUG="-all"))  # nothing else: Wine trips over some of what a cloud workspace sets
def told(p):  # what the film says before its first picture
    d = dict(hits=[])
    for line in iter(p.stderr.readline, b""):
        w = line.decode("latin-1").strip().split(" ", 1)
        if w[0] == "size": d["size"] = tuple(map(int, w[1].split()))
        elif w[0] == "kit": d["kit"] = w[1]
        elif w[0] == "steps": d["steps"] = int(w[1])
        elif w[0] == "hit": d["hits"].append(tuple(map(float, w[1].split())))
        elif w[0] == "go": return d
    raise SystemExit("the film did not start: " + repr(d))

def fitted(d, text, size, wide):
    while max(d.textlength(l, font=font(size)) for l in text.split("\n")) > wide: size -= 2
    return size
def wrapped(d, text, size, wide):
    if "\n" in text or d.textlength(text, font=font(size)) <= wide: return text
    w = text.split(); return min((" ".join(w[:k]) + "\n" + " ".join(w[k:]) for k in range(1, len(w))), key=lambda s: max(d.textlength(l, font=font(size)) for l in s.split("\n")), default=text)
def base(mark):
    im = Image.new("RGB", (W, H), GROUND); d = ImageDraw.Draw(im); d.rectangle((0, 0, W, HEAD), BAND); d.rectangle((0, HEAD, W, HEAD + 3), EDGE)
    im.paste(mark, (X - 6, (HEAD - mark.height) // 2)); d.text((W - X, HEAD // 2), V, font=font(44), fill=(255, 255, 255), anchor="rm"); return im
def roll(hits, steps):  # the groove as dots, a row for each pad that plays: as it waits, and as it is once played
    x, y, w, h = ROLL; pads = sorted({p for _, p, _ in hits}); n = max(1, len(pads)); both = []
    for lit in (False, True):
        im = Image.new("RGB", (w, h), WELL); d = ImageDraw.Draw(im); lane = (h - 28) / max(n, 6); top = (h - lane * n) / 2; r = min(lane * .42, w / steps * .46, 11)
        for b in range(0, steps, 4): d.line((14 + (w - 28) * b / steps,) * 1 + (0,) + (14 + (w - 28) * b / steps, h), fill=(46, 56, 52) if b % 16 == 0 else (24, 30, 28))
        for a, p, v in hits:
            cx, cy, q = 14 + (w - 28) * (a % steps) / steps + r, top + lane * (n - 1 - pads.index(p) + .5), max(2.2, r * (.45 + .55 * v)); d.rectangle((cx - q, cy - q, cx + q, cy + q), ACCENT if lit else (118, 130, 124))
        both.append(np.asarray(im))
    return both

def segment(k):
    r = show[k]; out = os.path.join(work, "%02d.mp4" % k); n = r["frames"]; kits = r["spec"].split("@")[0].split(":"); pair = len(kits) > 5; cut = n // 2 if pair else n
    films = [shoot(r["spec"], n)] + ([shoot(r["spec"], n, True)] if pair else []); info = [told(p) for p in films]; fw, fh = info[0]["size"]
    bpm = float(re.search(r"(\d+) BPM", r["what"])[1]); bpm = 60 * int(kits[3]) * 4 / r["music"]; kit = " + ".join(i["kit"] for i in info); new = "new kit" in r["what"]
    take = lambda p: np.frombuffer(p.stdout.read(fw * fh * 4), np.uint8).reshape(fh, fw, 4)[:, :, 2::-1]; now = [take(p) for p in films]
    if now[0][PADS[1]:PADS[3], PADS[0]:PADS[2]].std() < 5: raise SystemExit("the window of %s is not in the picture: is there a screen on DISPLAY?" % r["name"])
    mark = Image.fromarray(now[0][MARK[1]:MARK[3], MARK[0]:MARK[2]].copy()); im = base(mark); d = ImageDraw.Draw(im)
    name = wrapped(d, r["name"], NAME, COL); size = fitted(d, name, NAME, COL); d.multiline_text((X - 4, NAME_Y), name, font=font(size), fill=WORDS, spacing=0); y = NAME_Y + (name.count("\n") + 1) * int(size * 1.26) + (10 if TALL else 26)
    d.text((X, y), kit, font=font(46), fill=ACCENT); x = X + d.textlength(kit, font=font(46)) + 24; d.text((x, y), "%d bpm" % round(bpm), font=font(46, False), fill=QUIET); x += d.textlength("%d bpm" % round(bpm), font=font(46, False)) + 28
    if new: w = d.textlength("New kit", font=font(34)); d.rectangle((x, y + 8, x + w + 28, y + 54), ACCENT); d.text((x + 14 + w / 2, y + 31), "New kit", font=font(34), fill=INK, anchor="mm")
    if not TALL: d.text((X, H - 74), "Every sound is synthesized by NiilBongo. No samples.", font=font(32, False), fill=QUIET); d.text((X + COL, H - 74), "%d / %d" % (k + 1, len(show)), font=font(32), fill=QUIET, anchor="ra")
    for j, q in enumerate(show):  # the whole reel along the bottom edge
        a, b = W * sum(z["frames"] for z in show[:j]) / LONG, W * sum(z["frames"] for z in show[:j + 1]) / LONG; d.rectangle((a, H - 10, b - 3, H), ACCENT if j < k else TRACK)
    ground = np.asarray(im); px0 = W * sum(z["frames"] for z in show[:k]) / LONG; rx, ry, rw, rh = ROLL; bar, both = 240 / bpm, [roll(i["hits"], i["steps"]) for i in info]
    kx, ky = X, ry - 10 if TALL else ry - 40  # where a setting switches, its knobs stand in the pattern's place
    enc = subprocess.Popen(["ffmpeg", "-v", "error", "-y", "-f", "rawvideo", "-pix_fmt", "rgb24", "-s", "%dx%d" % (W, H), "-r", str(FPS), "-i", "-", "-vf", "scale=out_color_matrix=bt709:out_range=tv", "-c:v", "libx264", "-preset", "medium", "-crf", "19", "-tune", "animation", "-threads", "2",
                            "-pix_fmt", "yuv420p", "-colorspace", "bt709", "-color_primaries", "bt709", "-color_trc", "bt709", "-video_track_timescale", "15360", out], stdin=subprocess.PIPE)
    for f in range(n):
        if f: now = [take(p) for p in films]
        s = int(f >= cut); shot, (dim, lit), i = now[s], both[s], info[s]; page = ground.copy(); pads = shot[PADS[1]:PADS[3], PADS[0]:PADS[2]]; page[PAD_AT[1]:PAD_AT[1] + pads.shape[0], PAD_AT[0]:PAD_AT[0] + pads.shape[1]] = pads
        if r["steps"]:
            q = Image.fromarray(shot[KNOBS[1]:KNOBS[3], KNOBS[0]:KNOBS[2]].copy()); q = q.resize((COL, q.height * COL // q.width), Image.LANCZOS); page[ky:ky + q.height, kx:kx + COL] = np.asarray(q)
        else:
            sec = f / FPS; on = sec < r["music"]; where = int(14 + (rw - 28) * ((sec / bar * 16) % i["steps"]) / i["steps"]) if on else rw; lap = page[ry:ry + rh, rx:rx + rw]; lap[:] = dim; lap[:, :where] = lit[:, :where]
            if on: lap[:, where:where + 4] = LAMP
        page[H - 10:, int(px0):max(int(px0) + 1, int(px0 + W * (f + 1) / LONG))] = ACCENT
        enc.stdin.write(page.tobytes())
    enc.stdin.close(); assert enc.wait() == 0
    for p in films: p.stdout.close(); p.wait()
    print("%2d  %5.1f s  %s" % (k + 1, n / FPS, r["name"].replace("\n", " ")), flush=True)

LONG = sum(r["frames"] for r in show)
with ThreadPoolExecutor(max(1, (os.cpu_count() or 2) - 1)) as crew: list(crew.map(segment, range(len(show))))
p = shoot(show[0]["spec"], 1, zoom=3); fw, fh = told(p)["size"]; big = np.frombuffer(p.stdout.read(fw * fh * 4), np.uint8).reshape(fh, fw, 4)[30:162, 42:558, 2::-1]; p.wait(); big = Image.fromarray(big.copy())  # the wordmark, drawn large
im = Image.new("RGB", (W, H), BAND); d = ImageDraw.Draw(im); mid = H // 2
im.paste(big, ((W - big.width) // 2, mid - 230)); d.text((W // 2, mid + 30), "Free for Windows and Mac", font=font(76), fill=(255, 255, 255), anchor="mm"); d.text((W // 2, mid + 118), "FL Studio plugin and VST3", font=font(50, False), fill=(196, 228, 210), anchor="mm")
d.text((W // 2, mid + 230), "eetusalin.fi/projects/niilbongo", font=font(50), fill=ACCENT, anchor="mm"); im.save(os.path.join(work, "end.png"))
subprocess.run(["ffmpeg", "-v", "error", "-y", "-loop", "1", "-r", str(FPS), "-t", str(END), "-i", work + "/end.png", "-vf", "scale=out_color_matrix=bt709:out_range=tv", "-c:v", "libx264", "-preset", "medium", "-crf", "19", "-tune", "animation", "-pix_fmt", "yuv420p", "-colorspace", "bt709", "-color_primaries", "bt709", "-color_trc", "bt709", "-video_track_timescale", "15360", work + "/end.mp4"], check=True)
open(work + "/list.txt", "w").write("".join("file '%02d.mp4'\n" % k for k in range(len(show))) + "file 'end.mp4'\n")
cuts = "".join("[0:a]atrim=%.4f:%.4f,asetpts=PTS-STARTPTS[a%d];" % (r["at"], r["to"], k) for k, r in enumerate(show)) + "".join("[a%d]" % k for k in range(len(show))) + "concat=n=%d:v=0:a=1,apad=pad_dur=%g[a]" % (len(show), END)
name = os.path.join(outdir, "NiilBongo-%s-%s.mp4" % (V, "Short" if TALL else "Groove-reel"))
subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", reel, "-f", "concat", "-i", work + "/list.txt", "-filter_complex", cuts, "-map", "1:v", "-map", "[a]", "-c:v", "copy", "-c:a", "aac", "-b:a", "320k", "-aac_tns", "0", "-aac_pns", "0", "-movflags", "+faststart", name], check=True)
print("%s: %.1f s, %.1f MB" % (name, LONG / FPS + END, os.path.getsize(name) / 1e6))
