# HITSFM 1.0.0

[Device page](https://volkerjunginger.github.io/OP-1/hits-engines.html#hitsfm) · [Download ZIP](https://raw.githubusercontent.com/VolkerJunginger/OP-1/main/docs/downloads/HITSFM-1.0.0.zip) · [English manual](https://raw.githubusercontent.com/VolkerJunginger/OP-1/main/docs/manuals/HITSFM-1.0.0-Manual-EN.pdf) · [Changelog](https://github.com/VolkerJunginger/OP-1/blob/main/HitsFM/CHANGELOG.md)

Select HITSFM in Drum or load a preset from the DRUMKIT browser. Press White to select an operator and turn White to set its level. Turn Orange for decay. Shift + Green adjusts the level of the entire pad. For separate tracks, enable Link Audio in SYNC and select 6 Outs.

Original FM engine by Volker Junginger / ESC_CODE. See the accompanying notices for the OPUS SDK, shared interfaces and permissions for unofficial ports.

## Installation

Use the original OP-1 with firmware 246 and OPUS Core 2.69 or newer in the 2.x series for the complete setup. Back up your sounds, kits and mods.

1. Remove older copies of the modules you plan to update. Remove the earlier DRUMRACK host before installing DRUMKIT. Eject the drive and restart the OP-1.
2. Enter Disk mode again with Shift + COM, then T3. Copy the desired `.opmod` files to `mods/`. Eject and restart again.
3. Enable the modules in OPUS. Check the names and versions in the Mod List. Keep the providers used by saved kits installed. Older DRUMRACK kits may need rebuilding.

## Release checks and source

The author tested the released modules on an original OP-1. Two Blackfin builds and the build from the extracted source archive matched the tested files byte for byte. No new CPU, memory or dropout figures are claimed.

[Corresponding source and build scripts](https://raw.githubusercontent.com/VolkerJunginger/OP-1/main/Drumkit/DRUMKIT-1.0.1-Collection-Source.zip) · [Project and credits](https://github.com/VolkerJunginger/OP-1/tree/main/HitsFM)

Created by Volker Junginger / ESC_CODE. See the notices in the ZIP for component credits and licensing.
