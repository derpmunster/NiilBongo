# Packs the voices of the made sounds: pictures of whole numbers (engine/Throat.h) -> the words that Unpack there reads.
# A record of how engine/RobotNumbers.h was written; the pictures themselves came from the bench where the voices were found (see "Made hits" in dev/HANDOFF.md).
# usage: python3 niilbongo/tools/voicecode.py <pictures.pkl> <Name> "<what they are>" > niilbongo/engine/<Name>Numbers.h
# A binary range coder: every yes or no has a chance of its own that learns from those before it, the mean of a quick and a slow memory. Whole numbers only.
import pickle, struct, sys
import numpy as np

COURSES = ('ap', 'L', 'FC', 'LO', 'HI', 'P', 'v', 'M', 'lv') # the order of enum Course: breath, broad colour, fine colour, quick swings low and high, beats, voiced, a machine's mouth, its loudness
CLASSES = [1, 1, 2, 3, 4, 5, 7, 9, 12, 16, 21, 28, 37] # what lies beside a number says how large it may be
FINENESS = (1., .8, 1.25, 1.5)

class Chance:
    __slots__ = ('quick', 'slow', 'seen')
    def __init__(s): s.quick = s.slow = 32768; s.seen = 0

class Pack:
    def __init__(s): s.low = 0; s.range = 0xffffffff; s.cache = 0; s.size = 1; s.out = bytearray(); s.chances = {}
    def shift(s):
        if s.low < 0xff000000 or s.low > 0xffffffff:
            c = s.cache
            while s.size: s.out.append((c + (s.low >> 32)) & 255); c = 255; s.size -= 1
            s.cache = (s.low >> 24) & 255
        s.size += 1; s.low = (s.low & 0xffffff) << 8
    def put(s, v, chance):
        b = (s.range >> 16) * chance
        if v: s.range = b
        else: s.low += b; s.range -= b
        while s.range < 1 << 24: s.range = (s.range << 8) & 0xffffffff; s.shift()
    def bit(s, key, v):
        c = s.chances.setdefault(key, Chance()); s.put(v, (c.quick + c.slow) >> 1); t = 65535 if v else 0; c.seen = min(c.seen + 1, 7)
        c.quick = min(max(c.quick + ((t - c.quick) >> min(c.seen, 4)), 48), 65487); c.slow = min(max(c.slow + ((t - c.slow) >> c.seen), 48), 65487)
    def raw(s, v, bits):
        for i in range(bits - 1, -1, -1): s.put(v >> i & 1, 32768)
    def end(s):
        for _ in range(5): s.shift()
        while len(s.out) > 1 and s.out[-1] == 0: s.out.pop()
        return bytes(s.out)

def zone(k, t, f, m):
    late = 0
    while late < 5 and (t >= 20 * ((2 << late) - 1) if k in (3, 4) else 2 * t >= 5 * ((2 << late) - 1)): late += 1
    return late * 3 + ((0 if f < 3 else 1 if f < m // 4 else 2) if k in (2, 7) else min(2, f * 3 // m) if m > 1 else 0)

def picture(e, k, q):
    q = np.asarray(q); rows, m = q.shape; a = np.minimum(np.abs(q), 60); z = np.zeros((rows + 3, m + 4), int); z[3:, 3:-1] = a
    around = 2 * z[2:-1, 3:-1] + 2 * z[3:, 2:-2] + 2 * z[2:-1, 4:] + z[2:-1, 2:-2] + z[1:-2, 3:-1] + z[3:, 1:-3] + z[:-3, 3:-1] + z[3:, :-4]; classes = np.searchsorted(CLASSES, around, 'right').tolist()
    for t, row in enumerate(q.tolist()):
        for f, v in enumerate(row):
            a, c = abs(v), classes[t][f]; e.bit((k, 0, zone(k, t, f, m), c), int(a > 0))
            if not a: continue
            e.put(int(v < 0), 32768); i = 1
            while i < 15:
                e.bit((k, 1, c, i), int(a > i))
                if a <= i: break
                i += 1
            if i == 15:
                x = a - 14; bits = x.bit_length() - 1
                for j in range(20):
                    e.bit((k, 2, j), int(bits > j))
                    if bits <= j: break
                e.raw(x - (1 << bits), bits)

def voice(e, o): # a voice, a mouth that a machine speaks with, or both
    v = 'FC' in o; e.raw(int(v), 1); e.raw(int('M' in o), 1); e.raw(o['T'], 10)
    if v:
        e.raw(FINENESS.index(o['q']), 2); e.raw(o['loud'], 1); e.raw(o['beats'], 1); e.raw(o.get('low', 0), 1); e.raw(o.get('still', 0), 2); e.raw(o['seed'], 14)
        if o['beats']: e.raw(o['P0'], 12); e.raw(o['P1'], 23); picture(e, 5, o['P']); picture(e, 6, o['v'])
        for k in range(5): picture(e, k, o[COURSES[k]])
    if 'M' in o: picture(e, 8, o['lv']); picture(e, 7, o['M'])

if __name__ == '__main__':
    voices = pickle.load(open(sys.argv[1], 'rb')); voices = voices['voices'] if isinstance(voices, dict) else voices; e = Pack()
    for o in voices: voice(e, o)
    b = e.end(); n = len(b); b += b'\0' * (-n % 4); w = struct.unpack('<%dI' % (len(b) // 4), b); name = sys.argv[2]
    print('// written by niilbongo/tools/voicecode.py: %s, as whole numbers packed by a range coder (Unpack in Throat.h). No recording.' % sys.argv[3])
    print('#pragma once\n#include <cstdint>\n\nnamespace nb::making {\n\ninline constexpr int k%sBytes = %d;\ninline constexpr uint32_t k%sNumbers[] = {' % (name, n, name))
    for i in range(0, len(w), 20): print('    ' + ', '.join('0x%x' % v for v in w[i:i + 20]) + ',')
    print('};\n\n} // namespace nb::making')
