# SYNC 2.7.1 · FX RACK 1.5.2

[Device page](https://volkerjunginger.github.io/OP-1/sync.html) · [Download ZIP](https://raw.githubusercontent.com/VolkerJunginger/OP-1/main/docs/downloads/SYNC-2.7.1-FXRACK-1.5.2.zip) · [English manual](https://raw.githubusercontent.com/VolkerJunginger/OP-1/main/docs/manuals/SYNC-2.7.1-FXRACK-1.5.2-Manual-EN.pdf) · [Changelog](https://github.com/VolkerJunginger/OP-1/blob/main/SYNC/CHANGELOG.md)

Remove the old SYNC module, including any copy named `SYNC.opmod`. Install `sync.opmod` for clock and audio routing and `fxrack.opmod` for the effects rack. You can install either device on its own. Open SYNC from the OPUS Mods menu and select FX RACK as a Synth engine.

## Link Audio and FLUKE
- Enable **Link Audio** separately from the clock source in the OPUS Mods
  menu. SYNC can transmit up to 12 audio channels. Choose Synth or Drum
  before or after their effects, Tape, Master or live inputs as needed.
  Instrument sends follow the active Synth, Drum or FX RACK.
- **6 Outs** exposes **Drum 1–6** as individual mono channels in Live.
  With a compatible FLUKE selected in Drum mode, the lanes map to outputs
  1–6 with compatible HITS, HITSMD, HITSFM, HITSPO, DRUMKIT or Drum Sampler. With another sequencer, SYNC learns the
  first six distinct pads played. Press **Shift + Drum** to clear that map.
- Enable **Follow Start / Stop** in SYNC and **Link Start/Stop** in a
  compatible FLUKE, such as FLUKE 2.8.0. Start Live to start Tape and FLUKE
  on the first eligible Link downbeat. Live Stop releases FLUKE’s Hold
  and active notes. Play and Stop on the OP-1 control the local player.
- Receive a selected Live stream in **Tape/Sampler**, **FX RACK**,
  **TRACE**, or **FX RACK and TRACE together**. Use **LINK SOURCE**
  to select the stream.

## FX RACK inputs, effects and recording

Select FX RACK as a Synth engine. Turn Blue on T1 to choose mic, line,
radio, USB, Link Audio or an individual Tape track. The three Tape
tracks other than the recording track are selectable. The Tape tap is
pre-fader. If you select the current source for recording, FX RACK
mutes it and displays **CHOOSE TAPE**.

T3 controls the native Synth FX. T2 opens the additional FX RACK
insert. Press Orange on T1 to record up to four minutes of the
processed mono output. The 16-bit, 44.1 kHz WAV files appear in
`mods/samples/` in Disk mode. FX RACK skips occupied names and pending imports. Earlier recordings stay in `mods/records/`. The same signal appears in Live as
**FXRACK Out** when the Link Audio send is active.

## Installation

Use the original OP-1 with firmware 246 and OPUS Core 2.69 or newer in the 2.x series for the complete setup. Back up your sounds, kits and mods.

1. Remove older copies of the modules you plan to update. Eject the drive and restart the OP-1.
2. Enter Disk mode again with Shift + COM, then T3. Copy the desired `.opmod` files to `mods/`. Eject and restart again.
3. Enable the modules in OPUS. Check the names and versions in the Mod List.

## Release checks and source

The author tested the released modules on an original OP-1. Two Blackfin builds and rebuilds from the corresponding source archives matched the tested files byte for byte. No new CPU, memory or dropout figures are claimed.

[DRUMKIT, HITS, FLUKE, FLUX, GRIP and SYNC sources](https://raw.githubusercontent.com/VolkerJunginger/OP-1/main/Drumkit/DRUMKIT-1.0.1-Collection-Source.zip) · [FX RACK source](https://raw.githubusercontent.com/VolkerJunginger/OP-1/main/SYNC/FXRACK-1.5.2-Source.zip) · [Project and credits](https://github.com/VolkerJunginger/OP-1/tree/main/SYNC)

Created by Volker Junginger / ESC_CODE. See the notices in the ZIP for component credits and licensing.
