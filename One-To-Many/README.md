# one to many 1.0.1

**Release — 2026-12-27.** TRACE, TILT and TWIST are modulators. TANGLE is an instrument. TRACE can receive Link Audio when SYNC is installed and Link Audio receive is enabled.

[Download devices and manual (ZIP)](One-To-Many-1.0.1.zip) · [English manual (PDF)](One-To-Many-1.0-Manual-EN.pdf) · [Changelog](CHANGELOG.md) · [Device page and credits](https://volkerjunginger.github.io/OP-1/one-to-many.html)

| Device | Version | Function |
| --- | --- | --- |
| TRACE | 1.0.9 | Five envelope followers derived from live audio. |
| TILT | 1.0.2 | Five LFOs with shared rate spread and phase rotation. |
| TWIST | 1.0.2 | Five LFOs with smooth random morphing and wavefolding. |
| TANGLE | 1.0.1 | Four-oscillator polyphonic instrument with tilt, rotation, random morphing and fold. |

This patch release improves CPU paths and fixes TRACE's Shift overlay alignment and stale routing status. The devices' desired behavior has been confirmed on the original OP-1. Hardware CPU figures are not measured; see the changelog and verification record.

## Installation

Use the original Teenage Engineering OP-1 with firmware 246 and OPUS. TRACE requires OPUS Core 2.69 or newer; TILT, TWIST and TANGLE require Core 2.31 or newer. Delete older copies from the mods folder and restart the OP-1. Reconnect in disk mode, copy the .opmod files into the mods folder, eject and restart. Enable the devices in OPUS.

TRACE uses the OPUS input callback for microphone and FM radio from the first valid block. With SYNC 2.0.10 or newer routing Link Audio to Tape/Sampler, choose MIC on TRACE's ENV page to follow the built-in microphone while Tape/Sampler receives audio from Live.

## Credits and source

Developed by Volker Junginger / ESC_CODE. Thanks to LizardMan and the OPUS contributors. See the [full credits and licenses](https://volkerjunginger.github.io/OP-1/one-to-many.html#credits). The English 1.0 manual remains applicable.

[Corresponding build sources](One-To-Many-1.0.1-Source.zip) · [SHA256SUMS](SHA256SUMS) · [Verification](VERIFICATION.json)
