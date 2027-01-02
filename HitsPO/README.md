# HITSPO 1.0.0

[Device page](https://volkerjunginger.github.io/OP-1/hits-engines.html#hitspo) · [Download ZIP](https://raw.githubusercontent.com/VolkerJunginger/OP-1/main/docs/downloads/HITSPO-1.0.0.zip) · [English manual](https://raw.githubusercontent.com/VolkerJunginger/OP-1/main/docs/manuals/HITSPO-1.0.0-Manual-EN.pdf) · [Changelog](https://github.com/VolkerJunginger/OP-1/blob/main/HitsPO/CHANGELOG.md)

Select HITSPO in Drum. Push Blue to change models. Push Green to set the choke group. For DRUMKIT, install `hitspo.opmod` alongside the host and select HITSPO in its browser. The PERC synthesis code and factory models come from OP1R by pcppcp. The included notices cover PERC and libpo. HITSPO contains no manufacturer firmware or factory audio.

## Installation

Use the original OP-1 with firmware 246 and OPUS Core 2.69 or newer in the 2.x series for the complete setup. Back up your sounds, kits and mods.

1. Remove older copies of the modules you plan to update. Remove the earlier DRUMRACK host before installing DRUMKIT. Eject the drive and restart the OP-1.
2. Enter Disk mode again with Shift + COM, then T3. Copy the desired `.opmod` files to `mods/`. Eject and restart again.
3. Enable the modules in OPUS. Check the names and versions in the Mod List. Keep the providers used by saved kits installed. Older DRUMRACK kits may need rebuilding.

## Release checks and source

The author tested the released modules on an original OP-1. Two Blackfin builds and the build from the extracted source archive matched the tested files byte for byte. No new CPU, memory or dropout figures are claimed.

[Corresponding source and build scripts](https://raw.githubusercontent.com/VolkerJunginger/OP-1/main/Drumkit/DRUMKIT-1.0.1-Collection-Source.zip) · [Project and credits](https://github.com/VolkerJunginger/OP-1/tree/main/HitsPO)

Created by Volker Junginger / ESC_CODE. See the notices in the ZIP for component credits and licensing.
