<p align="center"><img src="plots/banner.png" alt="RADE2-RX: a new receiver for RADE V2, digital voice for HF radio. 14 carriers in, one voice out."></p>

<p align="center">by Pieter Ibelings, N4IP</p>

[RADE V2](https://github.com/drowe67/radae) sends your voice over HF radio with a neural network, in less than 1 kHz. It's a clever signal, and people are already using it.

**RADE2-RX listens to that same signal, and gets more out of it.** Nobody has to change anything at the transmitting end. If someone is on the air with RADE V2, this receives them.

> [!NOTE]
> **Work in progress.** These are the results of the first finished version of the network. A longer training is under way, so the numbers may still change. The receiver, in plain C, and its trained weights will be published here when it is ready.

## What does it do better?

- **It hangs on to weak signals.** The published receiver lets go at about -7 dB. This one holds on to about -10 dB.
- **It copes with echoes.** HF signals often arrive twice, a few thousandths of a second apart. With echoes 4 ms apart, a speech recognizer gets 72% of the words wrong with the published receiver, and 17% with this one. When two paths take turns being the stronger one, it hops from one to the other and keeps going.
- **You don't have to tune exactly.** Up to 150 Hz off is fine. The published receiver needs you within about 30 Hz.
- **It removes whistles.** A steady carrier on top of the signal is found and taken out.
- **It passes on the callsign.** FreeDV stations send theirs along with the voice, and programs can read it here just as from the published receiver.
- **It makes the voice itself.** One small neural network goes straight from radio signal to sound.

On a strong, clean signal the two are equally easy to understand.

## And on the air?

I recorded real RADE V2 signals off the air and compared the two receivers in blind tests, not knowing which was which:

| | This receiver | Published receiver |
|---|---|---|
| Simulated signals, strong to very weak: more natural | **8** | 0 |
| Simulated signals: easier to understand | **8** | 0 |
| 60 meters, strong signal: more natural | **8** | 0 |
| 60 meters: easier to understand | **8** | 0 |
| 20 meters, weak and fading: more natural | **5** | 2 |
| 20 meters: easier to understand | **5** | 2 |

On those weak 20 meter signals some pieces were hard to follow on either receiver. An earlier version of this one won there by only 4 to 3 on understanding. The recordings showed why, and that is fixed.

On the weakest recording, this receiver held the signal for 136 of 151 seconds, and the published one for 95.

That's one listener, and I made it, so take it for what it is.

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
- **It reads every symbol twice,** a little early and a little late. An echo usually spoils only one of the two, and the network learns which one to trust.
- **It remembers.** The network looks back over the last four seconds, which helps it through short fades.
- **It builds a voice like a voice:** a pitch with its overtones, plus breath.

The published receiver does the last part in two steps: one network recovers a description of the speech, and a second one, called FARGAN, turns that into sound. Here a single network does it all.

It takes about 3% of one processor core on an Apple M5 Max, and needs no other software. The price is delay: the voice comes out about a tenth of a second later.

## The goals

1. **Leave the signal alone.** Every RADE V2 transmitter must keep working, unchanged.
2. **Weaker signals or better sound.** Every change has to improve one without hurting the other.
3. **One network from signal to voice,** without FARGAN.
4. **Plain C, no dependencies,** so it is easy to build into other programs.

## The measurements

Both receivers got exactly the same audio, from RADE V2's own transmitter over a simulated HF channel.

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

A speech recognizer (Whisper small.en) writes down what comes out of each receiver, and that is compared with what it writes down from the original: 24 English sentences, by speakers the network never heard. This is the share of words it gets wrong, so lower is better.

| Signal | Published receiver | This receiver | Difference, ± standard error |
|---|---|---|---|
| 20 dB | 2.4% | 3.0% | 0.6 ± 0.8 |
| 0 dB | 8.9% | 7.8% | -1.1 ± 2.1 |
| -4 dB | 20.9% | 15.6% | -5.2 ± 2.6 |
| -6 dB | 34.3% | 29.2% | -5.1 ± 2.4 |
| -8 dB | 94.7% | 53.1% | -41.6 ± 5.5 |
| 3 dB, fading | 15.5% | 11.8% | -3.7 ± 2.5 |
| 0 dB, fading | 17.3% | 15.4% | -1.9 ± 3.6 |
| -3 dB, fading | 36.0% | 33.9% | -2.1 ± 3.6 |
| 12 dB, echoes 4 ms apart | 72.1% | 16.8% | -55.3 ± 5.0 |

A difference smaller than about twice its error may be chance. Fading is 1 Hz, with two paths 2 ms apart. Measured just before the receiver learned to hop between paths.

</details>

<details>
<summary><b>The small print</b></summary>

<br>

- Signal to noise is measured in 3 kHz.
- "Speech lost" counts loud speech that comes out more than 15 dB too quiet, or not at all. It doesn't say how natural it sounds.
- When a very weak signal disappears for a few seconds, it can babble instead of going quiet. Being worked on.
- A carrier about as strong as the signal, exactly on one of RADE V2's own lines, takes several seconds to find.
- The network has 4.9 million weights.

</details>

## Thanks, and licenses

This stands on the work of David Rowe, who created RADE with others, and of Peter B Marks and others, who made the C version. Finding and following the signal comes from their code, with changes. So do two of their small networks, unchanged: the one that keeps the symbols in step, and the one that reads the callsign.

The new decoder, its weights and the whistle remover are mine. Everything here, theirs and mine, has the same license: BSD 2-Clause. Use it as you like, and keep our names with it.
