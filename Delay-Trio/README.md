# ESC Delay Trio 1.1.1

Three mono delay effects by **ESC_CODE** for the original Teenage Engineering OP-1, adapted from Tom Erbe’s SoundHack Delay Trio.

**Release · 1 January 2027**

Improved grey label contrast; controls and audio algorithms unchanged. Owner confirmed the equivalent contrast builds on the original OP-1; no new CPU measurements.

[Download the release ZIP](../docs/downloads/delay-trio.zip) · [Illustrated manual (PDF)](ESC-Delay-Trio-Manual-EN.pdf) · [Device page](https://volkerjunginger.github.io/OP-1/delay-trio.html) · [Changelog](CHANGELOG.md)

| Device | Version | Sound and controls |
|---|---|---|
| Bubbler | 1.6.7 | Granular echoes, sparse fragments and dense clouds with varied grain timing, pitch and direction |
| Delayed | 1.1.6 | Tempo-synced repeats, resonant feedback, six LFO shapes and Freeze |
| Pitch Delay | 1.1.5 | Tempo-synced echoes with pitch and octave shifts that accumulate through feedback |

[Corresponding build sources](Delay-Trio-1.1.1-Source.zip) · [Verification](VERIFICATION.json)

## Installation

Requires the original OP-1 with firmware **246** and **Opus Core 2.31 or newer**.

1. Back up your sounds. Remove older copies of the three devices from the OP-1’s `mods` folder, eject and restart.
2. Enter disk mode again. Copy the three `.opmod` files from the ZIP into `mods`, eject and restart.
3. Select an effect in the Synth or Drum effect list. For FX 2, use the additional instrument slot provided by your Opus setup.

The effects process mono wet audio and offer up to one second of base delay time. FX 2 availability depends on the audio buffer Opus can allocate for the selected setup. In the master slot, audio passes through dry and the display shows “instrument only.” When upgrading from a hosted-format build, select the effect afresh and save the sound again.

## Bubbler 1.6.7

![Bubbler main screen](Screenshots/Bubbler.png)
![Bubbler Shift screen](Screenshots/Bubbler-Shift.png)

| Encoder | Turn | Push to alternate | Shift + turn | Shift + push to alternate |
|---|---|---|---|---|
| Blue | Time | Time Var | Size | Size Var |
| Green | Feedback | | Pitch | Pitch Var |
| White | Density | Start Var | Filter Freq | |
| Orange | Reverse | Mix | Filter Reso | |

Time Var spreads the positions grains read from. Start Var loosens when they enter. Use Pitch for fixed intervals or Key mode, and Pitch Var to add random octaves. Push an encoder again to return to the primary control on that layer.

## Delayed 1.1.6

![Delayed in Sync mode](Screenshots/Delayed.png)

| Layer | Blue | Green | White | Orange |
|---|---|---|---|---|
| Main | Time · push for MS / SYNC | Feedback | Filter Freq · push for Reso | Mix · push for Freeze |
| Shift | LFO Freq | LFO Depth | LFO Shape | LFO Phase |

Six LFO shapes move the delay read position for chorus, flanging and pitch sweeps. Smooth LFO in Opus settings softens abrupt transitions. Freeze repeats a captured loop until you release it.

## Pitch Delay 1.1.5

![Pitch Delay in Sync mode](Screenshots/Pitch-Delay.png)

| Blue | Green | White | Orange |
|---|---|---|---|
| Time · push for MS / SYNC | Feedback | Pitchshift · push for Octave | Mix · push for Loop Depth |

Two crossfading read heads shift the repeats. Loop Depth sets the pitch-shifting window as a share of Time. Increase Feedback to send the shifted signal through again.

### Tempo sync

Delayed and Pitch Delay start in MS. Push Blue to switch to SYNC, then turn Blue to select a straight, dotted (`d`) or triplet (`t`) division. Each sound remembers both settings. A quarter note is 500 ms at 120 BPM. **MAX** appears when the chosen division exceeds the one-second limit.

## Source and credits

[Source](Source) · [Build and verification](Building.md) · [Credits and licences](Credits.md) · [Checksums](SHA256SUMS)

Original algorithms by Tom Erbe / SoundHack. OP-1 adaptations by ESC_CODE, built with the Opus framework by LizardMan245 and contributors.
