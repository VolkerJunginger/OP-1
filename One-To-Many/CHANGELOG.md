# One to Many — Changelog

## 1.0.2 — 2027-01-01

TRACE 1.0.10 | TILT 1.0.3 | TWIST 1.0.3 | TANGLE 1.0.2

- Improved active and inactive grey label contrast (#E2E2EB / #767684).
- No change to DSP, controls, IDs or SDK baselines.
- Reproducible Blackfin builds and selected host tests passed; the owner confirmed the equivalent pre-version builds on OP-1. New CPU measurements waived for this UI-only release.

## 1.0.1 — 2026-12-27 (Release)

| Device | Version |
| --- | --- |
| TRACE | 1.0.9 |
| TILT | 1.0.2 |
| TWIST | 1.0.2 |
| TANGLE | 1.0.1 |

### TRACE 1.0.7–1.0.9
- Restored Shift overlay text alignment to match TILT and TWIST.
- Skip empty modulation routes and avoid unnecessary scaling for unavailable destinations, retaining zero-delta moves and independent FX routing.
- Clear stale routing availability indications when the device is disabled.
- Existing input, Pulse and Link Audio routing and envelope behavior remain unchanged.

### TILT 1.0.2
- Avoid tempo division when not synced, skip settled rotation smoothing and use exact neutral pitch-ratio shortcuts.
- Skip empty modulation routes while retaining native routing semantics.

### TWIST 1.0.2
- Optimize the neutral Random/Fold path and reuse equal periodic waveforms.
- Skip empty modulation routes without changing active modulation arithmetic.

### TANGLE 1.0.1
- Specialize held constant-pitch unison; fuse the final lane for short carriers and settled Random endpoints.
- Remove unreachable legacy sample-domain Fold work and idle Fold-cache scans.
- Reduce the constant fast-memory lease by 2,052 bytes; guarantee alignment and release the live lease pointer at the block boundary.
- Preserve four voices, Fold-before-Random, waveforms, parameter records and gain.

### Verification
- Audited four current modules: host suites, static analysis, reproducible Blackfin double builds and exact comparison tests passed. TANGLE: 16,000 blocks of PCM and full voice state identical to 1.0.0.
- The owner confirmed that the four devices deliver the desired results on the original OP-1 on 2026-12-27. No measured hardware CPU percentage is claimed.
- No changes to the control assignments or sound record formats; the existing English manual remains applicable.

## 1.0 — Previous release (2026-12)
TRACE 1.0.6 uses the OPUS input callback for microphone and FM radio from the first valid block, including parallel microphone following with SYNC routing Link Audio to Tape/Sampler. TILT 1.0.1, TWIST 1.0.1 and TANGLE 1.0.0 complete the suite. Internal modulation depth scales to available travel in each direction; TRACE delay uses available upward travel only.
