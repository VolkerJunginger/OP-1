# FLUKE 2.8.0 · HITS 2.1.0 · FLUX 1.6.0 · GRIP 1.3.0 — 2027-01-02

- FLUKE 2.8.0 follows the selected DRUMKIT pad. Return with T1 to edit a loaded sound or browse for an empty pad. Hold Cut and press the selected key to remove its sound and active lane together.
- HITS 2.1.0 shares six simultaneous voices across 24 pads and supplies synthesized drums and a sample engine to DRUMKIT. The sample editor shows Start, Attack, the waveform and the playback range.
- FLUX 1.6.0 follows HITS, HITSMD, HITSPO, HITSFM and DRUMKIT targets. Two independent LFOs per pad can drive up to twelve modulations on six sounding pads.
- GRIP 1.3.0 can use the kit’s kick signal for sidechain compression. Check Kick SC with White in the Drum FX slot.
- Updated control contrast and active indicators. Use the four files from the same package.

---

# FLUKE 2.7.1 · HITS 2.0.0 · FLUX 1.5 · GRIP 1.2.7 — 2026-12-28

- Eight independent permanent slots in Melody and Drum; Lift + 1–8 saves, Drop + 1–8 recalls.
- Modern is the default look. Push state indicators and parameter focus are consistent; unused Shift push actions are hidden. FLUKE no longer has a HITS Overlay option.
- HITS: shared mods/samples folder, numbered HITS_NN_ filenames, 0 dBFS peak normalization, Modern sample waveform with Start/Attack focus and Length/envelope display.
- HITS and FLUX share pad visibility, selection and modulation conventions. GRIP Input uses a two-value focus control; white push toggles Kick SC.
- DRUMRACK hosting integration; FLUKE 2.7.1 supports deleting a hosted engine and its selected FLUKE lane together with Cut + key.
- Updated English manual and converter.

---

# Changelog

## 2.6.9 — 2026-12-24

- Record live loops in Melody or in a selected Drum lane (Edit). REC starts immediately on a running sequencer; otherwise four metronome count-in beats start playback. Recording loops until REC is pressed again; playback continues in HOLD.
- Length and Rate define the loop duration; Rate remains adjustable during REC and selects the quantization grid. Early notes near the first downbeat are captured on step one.
- LONG Blue push toggles LOCK immediately. Existing generated or recorded notes are retained for overdub; a new melody note replaces the previous note on the same step. Global Drum New skips locked lanes; local lane modulation remains available.
- Recorded notes respond to the lane parameters. Without a global key, Melody recordings use Scale None; choosing a scale remaps notes. Global scale maps incoming notes to the nearest valid pitch.
- Red Melody triggers appear only during recording; normal HOLD display is unchanged. Other recording controls dim except REC and Rate. The count-in has a black overlay with a red number.
- HITS 1.5.3, FLUX 1.2.4 and GRIP 1.1.2 are unchanged. HITSMD is available separately.

Host regression and UI checks plus reproducible Blackfin builds passed. Physical acceptance of this exact binary is pending.

## FLUKE 2.5.3 · HITS 1.5.3 · FLUX 1.2.4 · GRIP 1.1.2 — 2026-12-19

### FLUKE 2.5.3
- Discover and select compatible drum companions, with explicit event ownership.
- Prevent duplicate Split presses from rearming an already-consumed jump; preserve edited-lane note deletion and paired releases.

### HITS 1.5.3
- Apply modulation relative to the stored parameter, using available travel in each direction (pitch retains its span).
- Make native Hold idempotent on repeated key-down and release the owned press even when the page, modifiers or FLUKE activity change.

### FLUX 1.2.4
- Learn parameter targets and labels from the selected compatible drum engine; avoid unsupported or misleading display glyphs.
- Scale modulation relative to the base parameter, preserving existing preset target IDs.
- Consume each accepted Hold release exactly once, including when a companion is disabled.

### GRIP 1.1.2
- Discover the active compatible drum provider; restrict kick sidechain controls to the drum FX slot.
- Fix Hold release ownership across page or provider changes; avoid redundant discovery reads.
- Compressor DSP is unchanged.

The 19 December 2026 release passed local Blackfin builds and host regression tests. Physical OP-1 acceptance of these exact patch builds is pending. The existing English manual is supplemented by the changelog.

## FLUKE 2.5.0 · HITS 1.5.0 · FLUX 1.2.0 · GRIP 1.1.0

### FLUKE 2.5.0

- Follow Ableton Link Start/Stop with SYNC. Use FLUKE’s six drum lanes as distinct Link Audio sends in SYNC’s 6 Outs mode with HITS or Drum Sampler.
- Preserve the transport phase when duplicate clock ticks arrive. Keep note release handling tied to the Melody or Drum callback that owns the note.

### HITS 1.5.0

- Mix synthesized drums and up to six numbered WAV slots across the 24 pads. Load user samples from `mods/hits/`.
- Shape sample tails with Length and share choke groups between synthesis and sample pads. Green press selects the choke group.
- Use Drive before resampling. Choose CLEAN or four 8-bit settings from HD at 12 kHz through HIGH at 6 kHz, MID at 3 kHz and LOW at 1.5 kHz.
- Ignore the reserved pad-data bit when reading the synth Decimate setting.

### FLUX 1.2.0

- Run two independent free-running LFOs per HITS pad. Push Green to switch between millisecond and tempo-synced rates.
- Restrict pad modulation to the active HITS drum engine and handle native page artwork setup failures.

### GRIP 1.1.0

- Keep the HITS kick detector on Drum FX. Synth and Master use the incoming audio signal for detection.
- White push toggles Kick SC on Drum FX with HITS selected. Orange push toggles FLUKE Hold on Drum and Master when the companion devices are active.

### Downloads

- Added the revised English manual and the standalone HITS Sample Converter to the suite ZIP. The converter also runs from the device page.

### Previous published versions

FLUKE 2.0.4, HITS 1.0.4, FLUX 1.0.5 and GRIP 1.0.4 introduced accelerated encoder adjustments. FLUX 1.0.5 added its missing-HITS message on the Synth page. GRIP 1.0.4 hid Kick SC and Hold on Synth FX.
