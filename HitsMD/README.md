# HITSMD 1.1

A 33-model drum synthesizer for the original OP-1, created by Volker Junginger / ESC_CODE. 24 pads, up to six simultaneous voices, model-specific parameters, choke groups and SRR. Requires firmware 246 and OPUS Core 2.69 or newer.

[Device page](https://volkerjunginger.github.io/OP-1/hitsmd.html) · [Installation ZIP](../docs/downloads/HITSMD-1.1.zip) · [English manual (PDF)](../docs/manuals/HITSMD-1.1-Manual-EN.pdf) · [Changelog](CHANGELOG.md)

## Install

Back up existing mods. Remove older HITSMD builds, eject and restart. Extract the ZIP, copy hitsmd.opmod into mods, eject and restart. Select HITSMD from the Drum engine list. HITSMD is an alternative to HITS, not a required update to the FLUKE pack.

The FLUKE mini-keyboard shows lane activity and selection; Orange push toggles Drum Hold when FLUKE is active. Companion integration is implemented for FLUX, GRIP and SYNC; DRUMRACK integration with the current binary was confirmed on the OP-1 by the owner on 28 December 2026. See the manual for controls.

## Credits

The drum synthesis models are adapted from [MNMD](https://github.com/mmockett/OP-XY-MNMD); the [open-xy](https://github.com/etcetc000/open-xy) SDK headers are used in the port. Both upstream projects provide MIT licenses, included in the ZIP and source. Thanks to LizardMan for OPUS. HITSMD is an independent implementation and is not affiliated with Elektron or Teenage Engineering.

## Verification

Local host, native integration and repeat Blackfin builds passed. The owner confirmed HITSMD 1.1 and DRUMRACK integration on the OP-1 on 28 December 2026; no CPU measurement is claimed.

[Corresponding source](Source/HITSMD-1.1-Source.zip) · [Verification](Verification-1.1.json)
