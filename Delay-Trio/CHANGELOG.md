# Delay Trio changelog

## 1.1.1 — 2027-01-01

Bubbler 1.6.7 | Delayed 1.1.6 | Pitch Delay 1.1.5

- Improved active and inactive grey label contrast (#E2E2EB / #767684).
- No change to DSP, controls, IDs or SDK baselines.
- Reproducible Blackfin builds and selected host tests passed; the owner confirmed the equivalent pre-version builds on OP-1. New CPU measurements waived for this UI-only release.

## 1.1.0 · 2026-12-08

| Device | Version |
|---|---|
| Bubbler | 1.6.6 |
| Delayed | 1.1.5 |
| Pitch Delay | 1.1.4 |

- Bubbler now has Main and Shift layers. Push White for Start Var on Main. Blue and Orange switch to Time Var and Mix. On Shift, Blue and Green switch to Size Var and Pitch Var. Filter frequency and resonance have separate encoders.
- Bubbler’s cubic grain renderer uses a faster path for spans inside the delay buffer. The wrapped path still handles boundary crossings. The release includes the regular build.
- Delayed and Pitch Delay now switch between milliseconds and Opus tempo sync with a Blue push. Straight, dotted and triplet divisions are available, and sounds retain both time settings.
- Both delays use smaller audio rings to improve FX 2 allocation. Delayed reads the captured loop directly in Freeze. Pitch Delay reuses its window width once Time and Loop Depth settle.
- The screens use smaller primary values when a push alternative is shown, with aligned value rows. Delayed’s LFO Freq uses the full-size value.
- Updated the illustrated English manual, device page and screenshots. The download includes the PDF and a dedicated `Licenses/` directory.

## 1.0.2

Bubbler 1.5.2, Delayed 1.0.1 and Pitch Delay 1.0.1. Added continuous encoder acceleration and restored Bubbler’s Shift + Left/Right navigation.

See the [earlier GitHub releases](https://github.com/VolkerJunginger/OP-1/releases) for previous packages.
