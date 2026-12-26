/* Copyright (c) 2026 Pieter Ibelings, N4IP. SPDX-License-Identifier: BSD-2-Clause */
/* rade2_rx: RADE V2 in a WAV file (8 kHz, 16 bit, first channel) to speech in a WAV file (16 kHz). Speech keeps its place in time; where nothing is received there is silence. */
#include "rx2.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static unsigned le(const unsigned char *b, int n) { unsigned v = 0; while (n--) v = v << 8 | b[n]; return v; }
static void put(FILE *f, unsigned v, int n) { while (n--) { fputc(v & 255, f); v >>= 8; } }
static void head(FILE *f, unsigned bytes) { fputs("RIFF", f); put(f, 36 + bytes, 4); fputs("WAVEfmt ", f); put(f, 16, 4); put(f, 1, 2); put(f, 1, 2); put(f, 16000, 4); put(f, 32000, 4); put(f, 2, 2); put(f, 16, 2); fputs("data", f); put(f, bytes, 4); }

static float *load(const char *path, long *n) {
    FILE *f = fopen(path, "rb"); unsigned char h[12], c[8], t[16]; int ch = 0, ok = 0; float *x = NULL; *n = 0;
    if (!f) return NULL;
    if (fread(h, 1, 12, f) == 12 && !memcmp(h, "RIFF", 4) && !memcmp(h + 8, "WAVE", 4)) while (fread(c, 1, 8, f) == 8) {
        unsigned len = le(c + 4, 4);
        if (!memcmp(c, "fmt ", 4) && len >= 16) { if (fread(t, 1, 16, f) != 16) break; ch = (int)le(t + 2, 2); ok = ch > 0 && le(t + 4, 4) == 8000 && le(t + 14, 2) == 16; if (fseek(f, (long)(len - 16 + (len & 1)), SEEK_CUR)) break; }
        else if (!memcmp(c, "data", 4)) {
            if (!ok) break;
            size_t cap = 0; unsigned char b[2];
            for (unsigned long i = 0; i < len / 2 && fread(b, 1, 2, f) == 2; i++) if (i % (unsigned long)ch == 0) {
                if ((size_t)*n == cap) { cap = cap ? cap * 2 : 65536; float *y = realloc(x, cap * sizeof *x); if (!y) { free(x); fclose(f); return NULL; } x = y; }
                x[(*n)++] = (float)(short)le(b, 2) / 32768.0f;
            }
            break;
        } else if (fseek(f, (long)(len + (len & 1)), SEEK_CUR)) break;
    }
    fclose(f); return x;
}

int main(int c, char **a) {
    int say = c > 1 && !strcmp(a[1], "-v"); a += say; c -= say;
    if (c != 4) { fprintf(stderr, "usage: rade2_rx [-v] WEIGHTS IN.wav OUT.wav      IN: 8 kHz, 16 bit; -v: prints what it receives\n"); return 1; }
    rx2 *r = rx2_open(a[1]); if (!r) { fprintf(stderr, "cannot read the weights in %s\n", a[1]); return 1; }
    long n, done = 0, frames = 0; float *x = load(a[2], &n); if (!x) { fprintf(stderr, "%s: not a WAV file of 8 kHz, 16 bit\n", a[2]); rx2_close(r); return 1; }
    FILE *f = fopen(a[3], "wb"); if (!f) { fprintf(stderr, "cannot write %s\n", a[3]); free(x); rx2_close(r); return 1; }
    head(f, 0); clock_t t = clock(); int was = 0;
    for (long i = 0; i < n + 1000;) {
        float in[RX2_IN_MAX], out[RX2_OUT_MAX]; int k = rx2_nin(r);
        for (int j = 0; j < k; j++) in[j] = i + j < n ? x[i + j] : 0;
        i += k; int m = rx2_process(r, in, out);
        if (say && rx2_sync(r) != was) { was = !was; fprintf(stderr, "%8.2f s  %s", i / 8000.0, was ? "receiving" : "signal gone\n"); if (was) fprintf(stderr, ", %+.0f Hz\n", rx2_tuning(r)); }
        if (!m) continue;
        frames++; long at = 2 * rx2_start(r);
        if (at > done + 1280) for (; done < at; done++) put(f, 0, 2);
        for (int j = 0; j < m; j++, done++) { float v = out[j] * 32767.0f; put(f, (unsigned)(int)lrintf(v > 32767 ? 32767 : v < -32767 ? -32767 : v), 2); }
    }
    rewind(f); head(f, (unsigned)(done * 2));
    if (say) fprintf(stderr, "%ld frames of 40 ms, %.1f%% of one core\n", frames, 100.0 * (double)(clock() - t) / CLOCKS_PER_SEC / (n / 8000.0 + 1e-9));
    int bad = fclose(f); free(x); rx2_close(r); return bad != 0;
}
