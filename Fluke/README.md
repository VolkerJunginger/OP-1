# FLUKE 2.8.0 · HITS 2.1.0 · FLUX 1.6.0 · GRIP 1.3.0

[Device page](https://volkerjunginger.github.io/OP-1/fluke.html) · [Download ZIP](https://raw.githubusercontent.com/VolkerJunginger/OP-1/main/docs/downloads/FLUKE-2.8.0-Devices.zip) · [English manual](https://raw.githubusercontent.com/VolkerJunginger/OP-1/main/docs/manuals/FLUKE-2.8.0-Manual-EN.pdf) · [Changelog](https://github.com/VolkerJunginger/OP-1/blob/main/Fluke/CHANGELOG.md)

Remove `hitsfluke.opmod` if present. Install HITS and FLUX together. Select HITS or DRUMKIT as the Drum engine, FLUKE as the sequencer, FLUX in the drum LFO slot and GRIP in Drum FX. The four standalone modules together require at least OPUS Core 2.57. Use 2.69 for DRUMKIT, SYNC and the new companion engines.

## Recording and LOCK

Press REC in Melody, or select a Drum lane in Edit and press REC. A running sequence records immediately; otherwise four metronome beats count in before playback starts. Play the keyboard and record quantized notes into the looping pattern. Length and Rate determine loop duration; Rate remains adjustable during recording. Press REC again to return to HOLD while playback continues. A slightly early note near the count-in downbeat is captured on step one.

Long-press Blue to toggle LOCK (shown immediately). LOCK retains generated or recorded notes for overdubbing and protects Drum lanes from global New. In Melody a new note replaces a note on the same step. Local modulation remains active. With LOCK off, New clears recorded material and generates a new pattern. Melody recordings without a global scale use None; a selected scale remaps notes, and global scale snaps incoming notes to the nearest valid pitch.

Melody triggers are red only during REC. The current playing step remains green. REC and Rate stay bright while other recording controls are dimmed.

## Load samples into HITS

Open the [HITS Sample Converter](https://volkerjunginger.github.io/OP-1/HITS-Sample-Converter.html) or the copy bundled in the ZIP. It converts up to six files to numbered mono 16-bit WAVs at 44.1 kHz, capped at two seconds per file. Use the converter’s HITS_NN_ names. Copy the extracted WAV files into `mods/samples/` in disk mode, then eject and restart. Choose a pad and push Blue to cycle past the synthesis models into its available sample slots.

Green sets the sample Resample mode. CLEAN preserves the source detail. HD, HIGH, MID and LOW progressively coarsen the sound with 8-bit quantization and effective rates of 12, 6, 3 and 1.5 kHz. Push Green to assign a choke group for synth and sample pads.

## Play with Ableton Live

With [SYNC 2.7.1](https://volkerjunginger.github.io/OP-1/sync.html) and Opus core 2.69 or newer, FLUKE can follow Link Start/Stop. Enable Drum Sends → 6 Outs in SYNC to stream the six FLUKE drum lanes with HITS or Drum Sampler to their own Link Audio channels. SYNC is a separate download.

## Installation

Use the original OP-1 with firmware 246 and OPUS Core 2.69 or newer in the 2.x series for the complete setup. Back up your sounds, kits and mods.

1. Remove older copies of the modules you plan to update. Remove the earlier DRUMRACK host before installing DRUMKIT. Eject the drive and restart the OP-1.
2. Enter Disk mode again with Shift + COM, then T3. Copy the desired `.opmod` files to `mods/`. Eject and restart again.
3. Enable the modules in OPUS. Check the names and versions in the Mod List. Keep the providers used by saved kits installed. Older DRUMRACK kits may need rebuilding.

## Release checks and source

The author tested the released modules on an original OP-1. Two Blackfin builds and the build from the extracted source archive matched the tested files byte for byte. No new CPU, memory or dropout figures are claimed.

[Corresponding source and build scripts](https://raw.githubusercontent.com/VolkerJunginger/OP-1/main/Drumkit/DRUMKIT-1.0.1-Collection-Source.zip) · [Project and credits](https://github.com/VolkerJunginger/OP-1/tree/main/Fluke)

Created by Volker Junginger / ESC_CODE. See the notices in the ZIP for component credits and licensing.
