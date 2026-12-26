"""Is the sound the same as on the author's Mac?   usage: check.py OUT.wav test/expected.wav"""
import array, math, sys, wave
def read(f): w = wave.open(f, "rb"); assert (w.getframerate(), w.getnchannels(), w.getsampwidth()) == (16000, 1, 2), f; a = array.array("h", w.readframes(w.getnframes())); return a.byteswap() or a if sys.byteorder == "big" else a
a, b = read(sys.argv[1]), read(sys.argv[2]); assert len(a) == len(b), (len(a), len(b)); d = 10 * math.log10(sum((x - y) ** 2 for x, y in zip(a, b)) / sum(y * y for y in b) + 1e-12)
print("difference %.0f dB" % d); sys.exit(d > -30)
