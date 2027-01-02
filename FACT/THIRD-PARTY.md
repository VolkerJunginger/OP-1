# FACT source provenance

| Component | Origin and license |
| --- | --- |
| fact.c, engine.h, tests and screen.svg | Original ESC_CODE FACT note-event sequencer, GPL-3.0-only; transport and interaction conventions adapted from ESC_CODE FLUKE. |
| encoder_speed.h | ESC_CODE shared encoder acceleration at development/devices/fluke-suite/grip-release/Hits/encoder_speed.h; included by FACT. |
| encoder_grid.h, label_text.h and label_colors.h | ESC_CODE shared UI grid at development/shared/op1-ui/encoder_grid.h; included by FACT. |
| opus_plugin.h, op1fw.h and build SDK | LizardMan OPUS Plugin Kit, pinned commit e265bcacaefd797ce8ca11b8d220e8b6e0971adb; GPL-3.0 with additional §7(c), (e) terms (legal/OPUS-SDK-NOTICE.md). |
| Blackfin GCC 13.3.0 libgcc | Free Software Foundation, Inc. (2005–2023); contributed by Analog Devices. Signed/unsigned 32-bit divide and remainder routines from libgcc/config/bfin/lib1funcs.S; GPL-3.0-or-later WITH GCC-exception-3.1 for covered GCC files. Exact upstream header and exception: legal/GCC-Blackfin-NOTICE.md and legal/GCC-Runtime-Exception-3.1.txt. |
| Iosevka | Belleve Invis and contributors, SIL OFL 1.1. Host previews only; see legal/Iosevka-OFL-1.1.md. |
| Cycle conditions | Conceptual musical inspiration from Elektron sequencers, no copied Elektron implementation. |

No Marbles-derived FLUKE generative engine, other third-party DSP, stock firmware,
extracted stock font, or PCM audio is included in FACT. Credits do not imply
affiliation with LizardMan, Teenage Engineering or Elektron.

For a reproducible release, provide corresponding source including the
applicable shared headers and pinned build inputs, relevant notices, and
build instructions; retain upstream licenses and their terms.

The GCC Runtime Library Exception does not replace FACT’s GPLv3 obligations or the OPUS SDK terms. Retain the GCC runtime notices and exact upstream source reference.
