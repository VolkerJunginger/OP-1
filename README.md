# OP-1

Tools and plugins for the **original Teenage Engineering OP-1**.

[**ESC_CODE device pages**](https://volkerjunginger.github.io/OP-1/)

## DRUMKIT 1.0.1

Mix HITS, HITSMD, HITSPO and HITSFM on 24 keys. The complete download includes all ten devices, six illustrated manuals and the HITS Sample Converter. For a smaller setup, install DRUMKIT with at least one HITS instrument.

[**Download the complete set**](docs/downloads/DRUMKIT-1.0.1-Collection.zip) · [Watch the demo and explore the kit](https://volkerjunginger.github.io/OP-1/drumkit.html) · [Host only](Drumkit/DRUMKIT-1.0.1.zip) · [Manual](docs/manuals/DRUMKIT-1.0.1-Manual-EN.pdf) · [Changelog](Drumkit/CHANGELOG.md)

[Build sources for the nine drum and sync devices](Drumkit/DRUMKIT-1.0.1-Collection-Source.zip) · [FX RACK source](SYNC/FXRACK-1.5.2-Source.zip)

## FACT 1.2.1

Record polyphonic phrases, edit multiple notes across bars and play stored chords with six arpeggio patterns. FACT runs on the original OP-1 with OPUS Core 2.57 or newer within Core 2.

Version 1.2.1 fixes the Follow switch. Hold Shift and press Blue in Performance to follow the playing bar or keep the current bar in view.

[Device page](https://volkerjunginger.github.io/OP-1/fact.html) · [Download FACT and manual](FACT/FACT-1.2.1.zip) · [Manual PDF](FACT/FACT-1.2.1-Manual-EN.pdf) · [Source ZIP](FACT/FACT-1.2.1-Source.zip) · [Changelog](FACT/CHANGELOG.md)

## SYNC 2.7.1 and FX RACK 1.5.2

Route six FLUKE lanes or six individual drum pads to Live over Link Audio. Process inputs or Tape in FX RACK and save recordings in `mods/samples/`. Remove old copies of SYNC before installing `sync.opmod`.

[Device page](https://volkerjunginger.github.io/OP-1/sync.html) · [Download ZIP](docs/downloads/SYNC-2.7.1-FXRACK-1.5.2.zip) · [English manual](docs/manuals/SYNC-2.7.1-FXRACK-1.5.2-Manual-EN.pdf) · [Changelog](SYNC/CHANGELOG.md)

## one to many 1.0.2

TRACE 1.0.10 follows audio envelopes and can use the built-in microphone while SYNC routes Link Audio to Tape/Sampler. TILT 1.0.3 and TWIST 1.0.3 generate related modulation signals. TANGLE 1.0.2 is a four-oscillator polyphonic synth. This release improves grey label contrast.

[Device page](https://volkerjunginger.github.io/OP-1/one-to-many.html) · [Download all four devices + manual](One-To-Many/One-To-Many-1.0.2.zip) · [Manual PDF](One-To-Many/One-To-Many-1.0-Manual-EN.pdf) · [Changelog](One-To-Many/CHANGELOG.md) · [Installation and credits](One-To-Many)

## FLUKE, HITS, FLUX and GRIP

**FLUKE 2.8.0** sequences melodies and six drum lanes. **HITS 2.1.0** supplies synthesis and samples. **FLUX 1.6.0** modulates up to twelve parameters across six sounding pads. **GRIP 1.3.0** adds kick sidechain compression. All four integrate with DRUMKIT.

[Device page](https://volkerjunginger.github.io/OP-1/fluke.html) · [Download ZIP](docs/downloads/FLUKE-2.8.0-Devices.zip) · [English manual](docs/manuals/FLUKE-2.8.0-Manual-EN.pdf) · [Changelog](Fluke/CHANGELOG.md) · [HITS Sample Converter](https://volkerjunginger.github.io/OP-1/HITS-Sample-Converter.html)

## HITS Engines

Play each instrument on its own or select it per pad in DRUMKIT.

- **HITSMD 1.2.0** · [Device page](https://volkerjunginger.github.io/OP-1/hits-engines.html#hitsmd) · [Download ZIP](docs/downloads/HITSMD-1.2.0.zip) · [English manual](docs/manuals/HITSMD-1.2.0-Manual-EN.pdf) · [Changelog](HitsMD/CHANGELOG.md)
- **HITSPO 1.0.0** · [Device page](https://volkerjunginger.github.io/OP-1/hits-engines.html#hitspo) · [Download ZIP](docs/downloads/HITSPO-1.0.0.zip) · [English manual](docs/manuals/HITSPO-1.0.0-Manual-EN.pdf) · [Changelog](HitsPO/CHANGELOG.md)
- **HITSFM 1.0.0** · [Device page](https://volkerjunginger.github.io/OP-1/hits-engines.html#hitsfm) · [Download ZIP](docs/downloads/HITSFM-1.0.0.zip) · [English manual](docs/manuals/HITSFM-1.0.0-Manual-EN.pdf) · [Changelog](HitsFM/CHANGELOG.md)

## ESC Delay Trio 1.1.0

Three SoundHack delay ports by **ESC_CODE**, based on **Tom Erbe’s +bubbler, +delay and +pitchdelay**, built with the **Opus framework**.

| Device | Version | What it does |
|---|---|---|
| [Bubbler](Delay-Trio#bubbler-167) | 1.6.7 | Granular delay with density, timing variation, pitch and reverse grains |
| [Delayed](Delay-Trio#delayed-116) | 1.1.6 | Tempo-sync delay with resonant filter, Freeze and Smooth LFO |
| [Pitch Delay](Delay-Trio#pitch-delay-115) | 1.1.5 | Tempo-sync pitch-shifting delay with octave and loop-depth controls |

[Device page](https://volkerjunginger.github.io/OP-1/delay-trio.html) · [Release ZIP](docs/downloads/delay-trio.zip) · [Manual PDF](Delay-Trio/ESC-Delay-Trio-Manual-EN.pdf) · [Changelog](Delay-Trio/CHANGELOG.md) · [Installation, controls and source](Delay-Trio)

![Bubbler](Delay-Trio/Screenshots/Bubbler.png)
![Delayed](Delay-Trio/Screenshots/Delayed.png)
![Pitch Delay](Delay-Trio/Screenshots/Pitch-Delay.png)

Requires **original OP-1 firmware 246 and Opus core 2.31+**.
Credit to [Tom Erbe / SoundHack](https://www.soundhack.com/) for the original algorithms, [LizardMan245 and the Opus contributors](https://github.com/LizardMan245/opus) for the framework, and [SquareWave Studio](https://squarewave-studio.github.io/op1-design-kit/) for design guidance. [Full credits and licences](Delay-Trio/Credits.md).

## Midi-Reverb 1.0.1

A mono ROM-based reverb and effects device by **ESC_CODE**, for the original OP-1 with **Opus core 2.31+**.Feedback, Cutoff, Mix and Program; Orange press changes ROM. Includes Original and approximate Low CPU engines and an optional Output-Filter. Master audio passes through.

[**Download Midi-Reverb**](https://raw.githubusercontent.com/VolkerJunginger/OP-1/main/Midi-Reverb/midireverb.opmod) · [**Installation, ROM requirements, controls and source**](Midi-Reverb) · [**Complete package**](Midi-Reverb/Midi-Reverb-1.0.1.zip)

![Midi-Reverb, ROM bank I](Midi-Reverb/Screenshots/ROM-bank-I.png)

**ROM dumps are required and are not included.** Supply your own compatible dumps and rename them as described in the device README. Credit to [Opus](https://github.com/LizardMan245/opus), [Eric Brombaugh and Paul Schreiber's reverse-engineering work](https://github.com/emeb/MIDIVerb_RE), and [thement's emulator](https://github.com/thement/midiverb_emulator). This independent project is not affiliated with or endorsed by Alesis.

The native build and desktop tests passed.
## Other devices

## Pulse Sync 1.1.9

A background plugin by **ESC_CODE** that synchronizes the original OP-1 to an external pulse clock through its audio input. Supports **24/48/96 PPQ** and **1/4, 1/8, 1/16 or 1/32 note clocks**, converted to the OP-1’s 24 PPQ MIDI clock. Includes adjustable pulse detection, silent clock monitoring, optional AutoStart/Stop and USB/Pulse clock priority.

[**Download Pulse Sync**](https://raw.githubusercontent.com/VolkerJunginger/OP-1/main/Pulse-Sync/pulsesync.opmod) · [**Manual, settings and source**](Pulse-Sync) · [**Changelog**](Pulse-Sync/CHANGELOG.md) · [**Complete package**](Pulse-Sync/downloads/Pulse-Sync-1.1.9.zip)

Requires **original OP-1 firmware #246 and Opus core 2.58+**. Select L+R (default), L or R to mute the same channels used for clock. Build and host tests passed. Hardware verification is pending.
