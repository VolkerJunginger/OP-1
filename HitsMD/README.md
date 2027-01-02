# HITSMD 1.2.0

[Device page](https://volkerjunginger.github.io/OP-1/hitsmd.html) · [Download ZIP](https://raw.githubusercontent.com/VolkerJunginger/OP-1/main/docs/downloads/HITSMD-1.2.0.zip) · [English manual](https://raw.githubusercontent.com/VolkerJunginger/OP-1/main/docs/manuals/HITSMD-1.2.0-Manual-EN.pdf) · [Changelog](https://github.com/VolkerJunginger/OP-1/blob/main/HitsMD/CHANGELOG.md)

Select HITSMD in Drum or choose a machine on an empty DRUMKIT pad. Push Blue in standalone mode to cycle machines. Hold Shift and play a key to select a pad silently. See the machine tables in the manual for the additional orange control.

Models are adapted from [MNMD](https://github.com/mmockett/OP-XY-MNMD) with headers from [open-xy](https://github.com/etcetc000/open-xy). Both projects retain their MIT notices. This independent project is unaffiliated with Elektron and Teenage Engineering.

## Installation

Use the original OP-1 with firmware 246 and OPUS Core 2.69 or newer in the 2.x series for the complete setup. Back up your sounds, kits and mods.

1. Remove older copies of the modules you plan to update. Remove the earlier DRUMRACK host before installing DRUMKIT. Eject the drive and restart the OP-1.
2. Enter Disk mode again with Shift + COM, then T3. Copy the desired `.opmod` files to `mods/`. Eject and restart again.
3. Enable the modules in OPUS. Check the names and versions in the Mod List. Keep the providers used by saved kits installed. Older DRUMRACK kits may need rebuilding.

## Release checks and source

The author tested the released modules on an original OP-1. Two Blackfin builds and the build from the extracted source archive matched the tested files byte for byte. No new CPU, memory or dropout figures are claimed.

[Corresponding source and build scripts](https://raw.githubusercontent.com/VolkerJunginger/OP-1/main/Drumkit/DRUMKIT-1.0.1-Collection-Source.zip) · [Project and credits](https://github.com/VolkerJunginger/OP-1/tree/main/HitsMD)

Created by Volker Junginger / ESC_CODE. See the notices in the ZIP for component credits and licensing.
