# Build and verification

Delay Trio 1.1.0 contains Bubbler 1.6.6, Delayed 1.1.5 and Pitch Delay 1.1.4.

Use the Opus plugin kit pinned in [SDK-BASELINE.json](SDK-BASELINE.json), commit `e47b95fce500c470447eae1ca31a638c67b6dea4` (Core 2.33 baseline). The modules declare Core 2.31 as their minimum. Select the Blackfin toolchain via `OP1_BFIN_TOOLCHAIN`.

Build each `Source/DEVICE/plugin` with `python3 /path/to/plugin-kit/plugin_tool.py build Source/DEVICE/plugin --out DEVICE.opmod`. Use `show` to inspect the module and `svg` to validate its screen assets.

Run `python3 Source/test.py /path/to/plugin-kit` to exercise the native effect adapters and DSP with AddressSanitizer and UndefinedBehaviorSanitizer. The host checks cover instance isolation, FX 2 routing contracts, timing mode recall, input ownership and delay/filter behavior.

The Blackfin, SVG and host checks passed. Hardware checks for these exact binaries, including FX 2 buffer allocation and CPU load, remain open.
