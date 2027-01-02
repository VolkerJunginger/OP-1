# DRUMKIT 1.0.1

[All ten devices and six manuals](https://raw.githubusercontent.com/VolkerJunginger/OP-1/main/docs/downloads/DRUMKIT-1.0.1-Collection.zip) · [Device page](https://volkerjunginger.github.io/OP-1/drumkit.html) · [Download ZIP](https://raw.githubusercontent.com/VolkerJunginger/OP-1/main/docs/downloads/DRUMKIT-1.0.1.zip) · [English manual](https://raw.githubusercontent.com/VolkerJunginger/OP-1/main/docs/manuals/DRUMKIT-1.0.1-Manual-EN.pdf) · [Changelog](https://github.com/VolkerJunginger/OP-1/blob/main/Drumkit/CHANGELOG.md)

Install at least one of the four HITS providers alongside `drumkit.opmod`. The collection contains all ten devices. The host-only ZIP requires a separately installed provider.

Select DRUMKIT in Drum and open T1. Hold Shift and press a key. On an occupied pad press T1 again to browse. Choose HITSFM with Blue and Kick with Green. Confirm with T1, Blue or Green. Press Drum to cancel. Choose none to clear only the sound. Hold Cut and press the edited key to delete the sound and its active FLUKE lane.

For samples, put your own WAV files in `mods/samples/`, select HITS and Sampler, then push Blue in the editor. FLUKE, FLUX, GRIP, SYNC and FX RACK are optional. Remove old copies of SYNC before installing the lowercase `sync.opmod`.

## Installation

Use the original OP-1 with firmware 246 and OPUS Core 2.69 or newer in the 2.x series for the complete setup. Back up your sounds, kits and mods.

1. Remove older copies of the modules you plan to update. Remove the earlier DRUMRACK host before installing DRUMKIT. Eject the drive and restart the OP-1.
2. Enter Disk mode again with Shift + COM, then T3. Copy the desired `.opmod` files to `mods/`. Eject and restart again.
3. Enable the modules in OPUS. Check the names and versions in the Mod List. Keep the providers used by saved kits installed. Older DRUMRACK kits may need rebuilding.

## Release checks and source

The author tested the released modules on an original OP-1. Two Blackfin builds and rebuilds from the corresponding source archives matched the tested files byte for byte. No new CPU, memory or dropout figures are claimed.

[DRUMKIT, HITS, FLUKE, FLUX, GRIP and SYNC sources](https://raw.githubusercontent.com/VolkerJunginger/OP-1/main/Drumkit/DRUMKIT-1.0.1-Collection-Source.zip) · [FX RACK source](https://raw.githubusercontent.com/VolkerJunginger/OP-1/main/SYNC/FXRACK-1.5.2-Source.zip) · [Project and credits](https://github.com/VolkerJunginger/OP-1/tree/main/Drumkit)

Created by Volker Junginger / ESC_CODE. See the notices in the ZIP for component credits and licensing.
