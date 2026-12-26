/* Copyright (c) 2026 Pieter Ibelings, N4IP. SPDX-License-Identifier: BSD-2-Clause */
/* Decoder alone: frames of VO_NIN floats from stdin, float samples to stdout, no random phases. */
#include "voice.h"
#include <stdio.h>
#include <time.h>
int main(int c, char **a) {
    voice *v = c > 1 ? voice_open(a[1]) : NULL; float in[VO_NIN], out[VO_OUT]; int n = 0;
    if (!v) { fprintf(stderr, "no weights\n"); return 1; }
    voice_noise(v, 0); clock_t t = clock();
    while (fread(in, sizeof(float), VO_NIN, stdin) == VO_NIN) { voice_frame(v, in, out); fwrite(out, sizeof(float), VO_OUT, stdout); n++; }
    fprintf(stderr, "%.4f\n", (double)(clock() - t) / CLOCKS_PER_SEC / (n * 0.04)); voice_close(v); return 0;
}
