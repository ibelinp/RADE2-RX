/* Copyright (c) 2026 Pieter Ibelings, N4IP. SPDX-License-Identifier: BSD-2-Clause */
/* The notch as a filter: 8 kHz float samples from stdin to stdout. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#include "notch.inc"
int main(void) { static notch_t q; float x; while (fread(&x, 4, 1, stdin) == 1) { x = notch(&q, x); fwrite(&x, 4, 1, stdout); } return 0; }
