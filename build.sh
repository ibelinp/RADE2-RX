#!/bin/sh
# Builds build/rade2_rx, our receiver: plain C, nothing but libm.
set -e
cd "$(dirname "$0")"; mkdir -p build/o; CC="${CC:-cc}"
W="-O2 -std=c11 -Wall -Wextra -DRADE_NO_OPUS -Irx/src -Ic"; S="c/rx2.c c/voice.c c/text.c rx/src/rade_rx_v2.c rx/src/rade_v2_ofdm.c rx/src/rade_dsp.c rx/src/rade_bpf.c"
$CC $W -o build/rade2_rx c/rade2_rx.c $S -lm; $CC $W -o build/voice_test c/voice_test.c c/voice.c c/text.c -lm; $CC -O2 -Wall -o build/notch c/notch.c -lm; echo built rade2_rx
