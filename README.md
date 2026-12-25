![RADE2-RX: a received RADE V2 signal, and the speech this receiver makes of it](plots/hero.png)

# RADE2-RX

A new receiver for [RADE V2](https://github.com/drowe67/radae), the digital voice mode for HF radio. It works with every RADE V2 transmitter already on the air.

> **Work in progress.** The network is still in training. The numbers and plots are from an unfinished one and will change. The code and the weights are not here yet; they will follow, open source.

## Goals

1. **Leave the signal alone.** The transmitter, its encoder and its weights stay exactly as published. Only what happens after the antenna is new.
2. **Work on weaker signals, or sound better.** Every change has to gain one without losing the other.
3. **Do without FARGAN, if possible.** RADE V2's own receiver turns the signal into speech features, and the FARGAN vocoder turns those into sound. Here one network makes the speech directly from the received carriers.
4. **Plain C.** No Opus, no libraries, a few percent of one processor core.

## What is different

| | Published receiver | This receiver |
|---|---|---|
| From carriers to speech | decoder, speech features, FARGAN | one network, straight to the waveform |
| Weak signals | lets go at about -7 dB | holds on to about -10 dB |
| Tuning | within 31 Hz | within 150 Hz |
| Echoes | one window per symbol | two windows, early and late |
| Steady carriers in the band | none | automatic notch |
| Needs | Opus | nothing but the C math library |
| Delay | | about 100 ms more |

Signal to noise is in 3 kHz throughout.

## Measurements

Both receivers get the same audio, from RADE V2's published transmitter through a simulated HF channel. "Speech lost" is the part of the loud speech that comes out more than 15 dB too weak, or not at all. It says whether speech gets through, not how natural it sounds.

![Speech lost against signal to noise](plots/noise.png)
![Speech lost against signal to noise, with fading](plots/fading.png)
![Speech lost against the delay between two paths](plots/echo.png)

Echoes up to 4 ms cost almost nothing. Beyond 5 ms, longer than the prefix, neither receiver does well, and at 6 ms the published one loses less.

![Speech lost against tuning error](plots/tuning.png)

Where the published receiver shows 24 to 34%, it has locked on to the wrong carriers: sound comes out, but it is garbled.

![Speech lost against the strength of a steady carrier](plots/carrier.png)

The carrier starts three seconds into the transmission. One about as strong as the signal that falls exactly on one of RADE's own lines takes the notch several seconds to find.

### Words understood

A speech recognizer (Whisper small.en) writes down what comes out of each receiver. This is the share of words that differ from what it writes down from the original speech: 24 English sentences, by speakers the network never heard, through the same simulated channel for both. Other speech goes first, so both receivers have had time to lock.

| Signal | Published receiver | This receiver | Difference, ± standard error |
|---|---|---|---|
| 20 dB | 2.4% | 2.6% | 0.1 ± 0.7 |
| 0 dB | 8.9% | 6.9% | -2.0 ± 1.6 |
| -4 dB | 20.9% | 14.5% | -6.4 ± 2.3 |
| -6 dB | 34.3% | 26.9% | -7.3 ± 4.0 |
| -8 dB | 94.7% | 46.9% | -47.8 ± 5.1 |
| 3 dB, fading 1 Hz, paths 2 ms apart | 15.5% | 8.3% | -7.2 ± 3.4 |
| 0 dB, fading 1 Hz, paths 2 ms apart | 17.3% | 16.0% | -1.3 ± 1.9 |
| -3 dB, fading 1 Hz, paths 2 ms apart | 36.0% | 32.8% | -3.2 ± 3.6 |
| 12 dB, fading 1 Hz, paths 4 ms apart | 72.1% | 14.9% | -57.2 ± 4.1 |

On strong signals the two are level. The large gains are at -8 dB, where the published receiver mostly loses the signal, and with echoes 4 ms apart. A difference smaller than about twice its standard error may be chance. (Network at 30,000 of 40,000 training steps.)

The channel is simulated: tests with recordings from the air are still to come.

## How it works

```
8 kHz audio -> notch -> find signal, timing, tuning -> 14 carriers, two windows -> network -> 16 kHz speech
```

A RADE V2 symbol has a 4 ms prefix, a copy of its end. An echo spoils the start of the symbol, so the published receiver has to choose where to look. This one looks twice, early and late in the prefix, and gives the network both, with five measures of how good the signal is.

The network has 4.9 million weights. It looks back over 4 seconds with attention, and makes the voice from a pitch and its harmonics plus shaped noise, 100 times a second.

To hold on to weak signals, the receiver also averages the prefix over a longer time. The noise averages out and the signal stays.

## Credits and license

RADE is by David Rowe and others, and the C version this builds on is by Peter B Marks and others. Finding and following the signal, and the small network that tells the first symbol of a frame from the second, come from there, with changes; BSD 2-Clause. The notch, the new decoder and its weights are by Pieter Ibelings, N4IP; MIT. The weights file also holds RADE's small frame sync network, unchanged, under its own license.
