<p align="center"><img src="plots/banner.png" alt="RADE2-RX: an experimental receiver for RADE V2, digital voice for HF radio, by N4IP. 14 carriers in, one voice out."></p>

<p align="center">by Pieter Ibelings, N4IP</p>

[RADE V2](https://github.com/drowe67/radae) sends your voice over HF radio with a neural network, in less than 1 kHz. It's a clever signal by David Rowe and the FreeDV team, and people are already using it.

**RADE2-RX is an experimental receiver for that same signal.** Nobody has to change anything at the transmitting end. If someone is on the air with RADE V2, this receives them.

> [!NOTE]
> **Ready to use.** The receiver is totally usable as it is, and I listen to real stations with it. The neural network is finished and will probably stay as it is. The part that finds and follows the signal may still get tweaks when I find something that helps.

## The scores

Both receivers got exactly the same audio. The published receiver is RADE's own, the version of 17 December 2026, the newest there is as I write this. The leader of each row is in bold.

| | Published receiver | This receiver |
|---|---|---|
| Words wrong, strong signal (20 dB) | 2.5% | 2.4% |
| Words wrong at -6 dB | 33% | **24%** |
| Words wrong at -8 dB | 93% | **44%** |
| Words wrong, echoes 4 ms apart | 70% | **8%** |
| Speech lost at -8 dB | 67% | **4%** |
| Speech lost at -10 dB | 100% | **7%** |
| Speech lost at -10 dB with fading | 95% | **15%** |
| Speech lost, a whistle as strong as the signal | 77% | **1%** |
| Off tune: still fine at | 30 Hz | **150 Hz** |
| Blind listening, 45 pieces off the air: more natural | 6 | **37** |
| Blind listening: easier to understand | 8 | **36** |
| PESQ, strong signal (20 dB) | **2.07** | 1.87 |
| PESQ at -8 dB | 1.13 | **1.25** |
| Delay, transmitter included | **80 ms** | 166 ms |
| False sounds on recorded noise, per minute | **0.1 s** | 1.1 s |
| Size, weights in the voice networks | **2.2 million** | 4.9 million |
| Processor, one core of an Apple M5 Max | **1.5%** | 2.4% |

So it's a trade. This receiver keeps going on weak signals, echoes, whistles and stations that are off tune. RADE's own has less delay, is smaller, and is fooled by noise less often.

PESQ is a computer's opinion of sound quality. On strong signals it prefers the published receiver, and in blind tests I preferred this one. Both are in the table, so you can make up your own mind.

## What's different?

- **The voice sounds more natural.** Digital voice often has what I call "digital stringiness": a thin, metallic edge on every word. To my ears it's mostly gone here, and to me that is the biggest difference of all. In 45 blind comparisons off the air, I found this receiver more natural 37 times and the published one 6 times.
- **It hangs on to weak signals.** The published receiver lets go at about -7 dB. This one finds a signal at -12 dB, usually within a few seconds, and holds on to it. How much you can understand down there is another matter: at -8 dB a bit more than half the words get through, at -10 dB about one in four.
- **It copes with echoes.** HF signals often arrive twice, a few thousandths of a second apart. When two paths take turns being the stronger one, it hops from one to the other and keeps going.
- **You don't have to tune exactly.** Up to 150 Hz off is fine.
- **It removes whistles.** A steady carrier on top of the signal is found and taken out.
- **It minds the neighbors.** A strong SSB station right beside the signal does less harm.
- **It passes on the callsign.** FreeDV stations send theirs along with the voice, and programs can read it here just as from the published receiver.
- **It makes the voice itself.** One small neural network goes straight from radio signal to sound.

## And on the air?

I recorded real RADE V2 signals and compared the two receivers in blind tests, not knowing which was which. This is every test so far, also the ones that were close:

| | This receiver | Published receiver | Can't tell |
|---|---|---|---|
| Off the air, 45 pieces: more natural | **37** | 6 | 2 |
| Off the air: easier to understand | **36** | 8 | 1 |
| Simulated signals, 16 pieces: more natural | **15** | 1 | 0 |
| Simulated signals: easier to understand | **15** | 1 | 0 |

That's one listener, and I made it, so take it for what it is. The receiver changed along the way, some pieces came back in a later test, and with one I already knew that the published receiver had got little of it. The closest results were on weak, fading 20 meter signals, where some pieces were hard to follow on either receiver.

Holding on to a signal isn't the same as understanding it. In one recording of a very weak station, this receiver had a lock for 209 seconds in all, and the published one for 113. But of the weak station itself, only about 14 seconds were good enough to follow.

## What does the signal look like?

![Three pictures of the same two seconds: the 14 carriers as sent, as received, and the voice that comes out](plots/signal.png)

RADE V2 is 14 tones side by side, and each one changes 50 times a second. How strong each tone is, and its phase, carry the voice. There are no ones and zeros in it, so a bad signal sounds rough before it is gone.

On the way, the ionosphere does what it likes with it. Some tones fade, echoes arrive late, and noise covers the rest. The receiver has to work out what was said from what is left.

## How does it work?

```mermaid
flowchart LR
    A([Radio]) --> B[Take out<br>whistles] --> C[Find the signal<br>and tune to it] --> D[Read the<br>14 carriers, twice] --> E[Neural<br>network] --> F([Voice])
    style A fill:#fad65a,stroke:#0a1a26,color:#0a1a26
    style F fill:#fad65a,stroke:#0a1a26,color:#0a1a26
    style E fill:#0e5160,stroke:#0a1a26,color:#ffffff
    style B fill:#d9f2ee,stroke:#0a1a26,color:#0a1a26
    style C fill:#d9f2ee,stroke:#0a1a26,color:#0a1a26
    style D fill:#d9f2ee,stroke:#0a1a26,color:#0a1a26
```

- **It looks longer before giving up.** Average over two seconds instead of half a second, and a weak signal still stands out of the noise.
- **It knows that speech changes slowly.** Each piece of the signal looks a lot like the one before it, and noise doesn't. That gives away signals too weak to find any other way.
- **It reads every symbol twice,** a little early and a little late. An echo usually spoils only one of the two, and the network learns which one to trust.
- **It remembers.** The network looks back over the last four seconds, which helps it through short fades.
- **It builds a voice like a voice:** a pitch with its overtones, plus breath.

The published receiver does the last part in two steps: one network recovers a description of the speech, and a second one, called FARGAN, turns that into sound. Here a single network does it all.

It's light on the processor: about 2.4% of one core on an Apple M5 Max, and roughly 10 to 15% on GitHub's ordinary Linux and Windows computers. It needs no other software. The price is delay: the voice comes out 86 ms later than from the published receiver.

## Why I made this

Partly to learn how neural networks are trained, and partly to give my Macs something useful to do while I sleep. The voice you hear was trained overnight on a Mac on my desk.

RADE V2 made that possible: it's open, it's on the air every day, and there is always a real station to try the next version on.

## The goals

1. **Leave the signal alone.** Every RADE V2 transmitter must keep working, unchanged.
2. **Weaker signals or better sound.** Every change has to improve one without hurting the other.
3. **One network from signal to voice,** without FARGAN.
4. **Plain C, no dependencies,** so it is easy to build into other programs.

## The measurements

The audio for these comes from RADE V2's own transmitter over a simulated HF channel.

"Speech lost" is speech that doesn't come out, or comes out far too quiet. Lower is better.

![Speech lost on weak signals](plots/noise.png)
![Speech lost on weak signals with fading](plots/fading.png)
![Speech lost with echoes](plots/echo.png)

Echoes up to 4 ms cost almost nothing. At 6 ms it loses about 4% of the speech, against 16% for the published receiver.

![Speech lost when off tune](plots/tuning.png)

Where the published receiver shows 24 to 34%, it has locked on in the wrong place: sound comes out, but it is garbled.

![Speech lost with a steady carrier in the band](plots/carrier.png)

<details>
<summary><b>How many words get through?</b> The full table</summary>

<br>

A speech recognizer (Whisper small.en) writes down what comes out of each receiver, and that is compared with what it writes down from the original: 48 English sentences, by speakers the network never heard. This is the share of words it gets wrong, so lower is better.

| Signal | Published receiver | This receiver | Difference, ± standard error |
|---|---|---|---|
| 20 dB | 2.5% | 2.4% | -0.1 ± 0.6 |
| 0 dB | 7.2% | 6.2% | -1.1 ± 1.2 |
| -4 dB | 17.6% | 16.9% | -0.7 ± 2.4 |
| -6 dB | 33.0% | 24.1% | -8.9 ± 2.7 |
| -8 dB | 93.3% | 43.9% | -49.5 ± 3.1 |
| -10 dB | 99.8% | 75.7% | -24.0 ± 3.2 |
| 3 dB, fading | 12.8% | 10.4% | -2.5 ± 1.5 |
| 0 dB, fading | 15.9% | 17.2% | 1.3 ± 1.9 |
| -3 dB, fading | 32.4% | 27.9% | -4.5 ± 1.8 |
| 12 dB, echoes 4 ms apart | 70.2% | 7.8% | -62.4 ± 3.0 |

A difference smaller than about twice its error may be chance. Fading is 1 Hz, with two paths 2 ms apart.

</details>

<details>
<summary><b>The small print</b></summary>

<br>

- Signal to noise is in 3 kHz. In the simulated tests it is set when the noise is added, not read from a receiver's meter.
- The SNR a receiver shows (`rx2_snr` here) is RADE's own estimate, and only a rough guide. It reads up to 4 dB high on steady signals, most between 0 and 10 dB, and too low when there are strong echoes: 8 dB for a 20 dB signal with fading and echoes 2 ms apart. The published receiver shows the same number; this one uses its estimate unchanged. Nothing in the receiver depends on it.
- "Speech lost" counts loud speech that comes out more than 15 dB too quiet, or not at all. It doesn't say how natural it sounds.
- When a very weak signal disappears for a few seconds, it can babble instead of going quiet. Being worked on.
- It listens for weaker signals, so noise and other signals fool it more easily: 1.1 seconds of false sound a minute, against 0.1. That is on 9 minutes of noise recorded off the air, played at 13 different frequencies. Most of it comes from one strange transmitter; without that one the two are about equal (0.08 and 0.07).
- PESQ (wide band) is the average of 24 voices the network never heard. At 0 dB it is 1.68 for the published receiver and 1.64 for this one. Below about -4 dB, and with echoes 4 ms apart (1.17 against 1.51), this one is ahead.
- Delay is counted from the voice going into the transmitter to the voice handed out by the receiver, with nothing in between.
- The published receiver's size is its decoder and FARGAN together.
- A carrier about as strong as the signal, exactly on one of RADE V2's own lines, takes several seconds to find.
- The network has 4.9 million weights.

</details>

<!--code-->
## Build and run

```sh
sh build.sh
build/rade2_rx -v voice.bin received.wav speech.wav
```

`received.wav` is the radio's audio: 8 kHz, 16 bit. To use it in a program, see [c/rx2.h](c/rx2.h): a handful of functions.

To check that it works on your computer, there is a short test signal, made from a computer's buzz instead of a voice:

```sh
build/rade2_rx voice.bin test/received.wav out.wav
python3 test/check.py out.wav test/expected.wav
```

<!--/code-->
## Thanks, and licenses

This stands on the work of David Rowe, who created RADE with others, and of Peter B Marks and others, who made the C version. Finding and following the signal comes from their code, with changes. So do two of their small networks, unchanged: the one that keeps the symbols in step, and the one that reads the callsign.

The new decoder, its weights and the whistle remover are mine. Everything here, theirs and mine, has the same license: BSD 2-Clause. Use it as you like, and keep our names with it.

The network learned from three open speech collections, all [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/): [LibriSpeech](https://www.openslr.org/12) (V. Panayotov and others, 2015), the [CSTR VCTK Corpus](https://datashare.ed.ac.uk/handle/10283/3443) (J. Yamagishi and others, 2019) and [FLEURS](https://huggingface.co/datasets/google/fleurs) (A. Conneau and others, 2022). For training, the recordings were converted to 16 kHz and changed to sound like real stations: other microphones, rooms, speech processors and noise.

The receiver around it was tested and tuned on more than ten hours of real HF: about four hours of recordings on 20, 40 and 60 meters, and a whole night on 40 meters to see what noise and other signals do to it. Those recordings are not in here, and the network did not learn from them.
