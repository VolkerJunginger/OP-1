# FLUKE, HITS, FLUX and GRIP

Four Opus plugins for the **original Teenage Engineering OP-1**, firmware **246**. The full suite requires **Opus core 2.57 or newer**.

[Device page](https://volkerjunginger.github.io/OP-1/fluke.html) · [Download all four](../docs/downloads/op1-devices.zip) · [English manual (PDF)](../docs/manuals/FLUKE-2.7-Manual-EN.pdf) · [HITS Sample Converter](https://volkerjunginger.github.io/OP-1/HITS-Sample-Converter.html) · [Changelog](CHANGELOG.md) · [Build from source](Source/README.md)

| Device | Version | What it does |
| --- | --- | --- |
| FLUKE | 2.7.1 | Generative melody and six-lane drum sequencer with Ableton Link transport integration via SYNC |
| HITS | 2.0.0 | 24 drum pads, 17 synthesis models and up to six user sample slots |
| FLUX | 1.5 | Two independent free-running LFOs per HITS pad with millisecond and tempo-synced rates |
| GRIP | 1.2.7 | Compressor for synth, drum and master FX with optional HITS kick sidechain on Drum |

## Install

1. Back up your plugins and sounds. Delete the older copies of the devices you are updating from the OP-1’s `mods` folder, including `hitsfluke.opmod` if present. Eject and restart.
2. Extract the ZIP, copy the selected `.opmod` files to `mods`, eject, and restart again. Keep HITS and FLUX on matching releases.
3. Choose FLUKE from the Synth or Drum sequencer list. In Drum mode, choose HITS with Shift + T1 and FLUX with Shift + T4. Choose GRIP in a synth, drum or master FX slot.

## Recording and LOCK

Press REC in Melody, or select a Drum lane in Edit and press REC. A running sequence records immediately; otherwise four metronome beats count in before playback starts. Play the keyboard and record quantized notes into the looping pattern. Length and Rate determine loop duration; Rate remains adjustable during recording. Press REC again to return to HOLD while playback continues. A slightly early note near the count-in downbeat is captured on step one.

Long-press Blue to toggle LOCK (shown immediately). LOCK retains generated or recorded notes for overdubbing and protects Drum lanes from global New. In Melody a new note replaces a note on the same step. Local modulation remains active. With LOCK off, New clears recorded material and generates a new pattern. Melody recordings without a global scale use None; a selected scale remaps notes, and global scale snaps incoming notes to the nearest valid pitch.

Melody triggers are red only during REC. The current playing step remains green. REC and Rate stay bright while other recording controls are dimmed.

## Load samples into HITS

Open the [HITS Sample Converter](https://volkerjunginger.github.io/OP-1/HITS-Sample-Converter.html) or the copy bundled in the ZIP. It converts up to six files to numbered mono 16-bit WAVs at 44.1 kHz, capped at two seconds per file. Use the converter’s HITS_NN_ names. Copy the extracted WAV files into `mods/samples/` in disk mode, then eject and restart. Choose a pad and push Blue to cycle past the synthesis models into its available sample slots.

Green sets the sample Resample mode. CLEAN preserves the source detail. HD, HIGH, MID and LOW progressively coarsen the sound with 8-bit quantization and effective rates of 12, 6, 3 and 1.5 kHz. Push Green to assign a choke group for synth and sample pads.

## Play with Ableton Live

With [SYNC 2.6](https://volkerjunginger.github.io/OP-1/sync.html) and Opus core 2.69 or newer, FLUKE can follow Link Start/Stop. Enable Drum Sends → 6 Outs in SYNC to stream the six FLUKE drum lanes with HITS or Drum Sampler to their own Link Audio channels. SYNC is a separate download.

## Credits and verification

Created and adapted for Opus by Volker Junginger / ESC_CODE. FLUKE and HITS draw on Mutable Instruments’ Marbles, Grids and Braids. See the [credits on the device page](https://volkerjunginger.github.io/OP-1/fluke.html#credits) and [source notices](Source/README.md).

The listed binaries passed their recorded local build and host checks. HITS 2.0.0 and HITSMD 1.1 with DRUMRACK integration were confirmed on the OP-1 by the owner on 28 December 2026. Other exact-binary and CPU checks are not claimed. Screen images are desktop previews.

[Explore HITSMD](https://volkerjunginger.github.io/OP-1/hitsmd.html), a separate 33-model drum engine requiring OPUS Core 2.69.

[Original FLUKE 1.0.0 release](https://github.com/VolkerJunginger/OP-1/releases/tag/fluke-v1.0.0)

## Modern design and memory

- Eight independent permanent slots in Melody and Drum; Lift + 1–8 saves, Drop + 1–8 recalls.
- Modern is the default look. Push state indicators and parameter focus are consistent; unused Shift push actions are hidden. FLUKE no longer has a HITS Overlay option.
- HITS: shared mods/samples folder, numbered HITS_NN_ filenames, 0 dBFS peak normalization, Modern sample waveform with Start/Attack focus and Length/envelope display.
- HITS and FLUX share pad visibility, selection and modulation conventions. GRIP Input uses a two-value focus control; white push toggles Kick SC.
- DRUMRACK hosting integration; FLUKE 2.7.1 supports deleting a hosted engine and its selected FLUKE lane together with Cut + key.
- Updated English manual and converter.

[Corresponding source snapshots](Source/FLUKE-2.7.1-Suite-Source.zip) · [Verification](Verification-2026-12-28.json)
