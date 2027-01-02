# FACT — license, credits and porting permission

Copyright © 2026 Volker Junginger / ESC_CODE.

## Device software

FACT's ESC_CODE-owned device software is licensed under the GNU General Public
License, version 3 only (SPDX: GPL-3.0-only); see LICENSE. You may use, modify,
port and redistribute the software, commercially or non-commercially, under
that license. If you distribute a binary, comply with GPLv3's corresponding
source obligations, retain applicable notices and identify modified versions.
The software is provided without warranty under the GPLv3 terms.

## Ports and product names

ESC_CODE welcomes ports of FACT to other OP-1 firmware platforms. To the
extent of its own rights, ESC_CODE permits the continued use of the name FACT,
provided that ESC_CODE is credited as the original author and the port is
clearly identified as unofficial. This permission covers the FACT name, not
the ESC_CODE logo, and does not imply endorsement.

The pinned OPUS Plugin SDK has its own GPLv3 section 7 terms requiring
modified versions to be identified and distributed under a different name.
Where those terms apply, a different name must be used unless separate
permission has been obtained from the relevant rights holder. ESC_CODE's
name permission does not waive any applicable third-party terms. An
independent port not subject to those naming terms may retain FACT under
the permission above. See legal/OPUS-SDK-NOTICE.md.

## Music and recordings

You may release music and recordings you create using FACT, including
commercially. The software license does not apply to ordinary musical output
merely because FACT was used. You remain responsible for rights to any
third-party content you use.

## Manual and artwork

© 2026 ESC_CODE. All rights reserved for the manual, website artwork and
ESC_CODE logo, to the extent owned by ESC_CODE. Third-party materials retain
their own licenses. FACT's source code and source UI drawing logic remain
under GPLv3 as stated above.

## Credits and provenance

- Volker Junginger / ESC_CODE: FACT note-event engine, interface, integration,
  transport/control adaptations from ESC_CODE FLUKE, testing and documentation.
- LizardMan: OPUS and Plugin Kit (https://github.com/LizardMan245/opus).
- Free Software Foundation, Inc. (copyright 2005–2023) and Analog Devices
  (Blackfin contribution): linked GCC 13.3.0 libgcc division and remainder
  helpers; GPL-3.0-or-later with GCC Runtime Library Exception 3.1 for covered
  files. See legal/GCC-Blackfin-NOTICE.md and
  legal/GCC-Runtime-Exception-3.1.txt.
- Teenage Engineering: original OP-1 (https://teenage.engineering/guides/op-1).
- Elektron sequencers: musical inspiration for cycle-based note conditions;
  no Elektron firmware or code is incorporated.
- Iosevka: Belleve Invis and contributors, SIL Open Font License 1.1
  (https://github.com/be5invis/Iosevka). Used for host-rendered illustrations;
  font license: legal/Iosevka-OFL-1.1.md.

FACT uses existing ESC_CODE shared encoder acceleration and UI layout code.
The FACT engine is independent of FLUKE's Marbles-derived generative engine;
no Marbles generator or third-party DSP is incorporated in FACT. The device
stores note events, not PCM recordings. The screen images are desktop
renderings using illustrative note data; no stock firmware, extracted native
font or device recordings are included in these deliverables.

The pinned SDK, shared dependencies and source provenance are listed in
THIRD-PARTY.md. Keep all applicable notices with distributed source and binary
packages.
