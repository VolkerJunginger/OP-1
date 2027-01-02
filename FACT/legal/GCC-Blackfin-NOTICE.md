# GCC 13.3.0 — linked Blackfin runtime

The compiled FACT 1.0.0 module (and previously verified 0.1.17 and 0.1.18 modules) contains four signed/unsigned
32-bit division and remainder routines from Blackfin GCC 13.3.0 libgcc.a:
___divsi3, ___modsi3, ___udivsi3 and ___umodsi3. The exact upstream
libgcc/config/bfin/lib1funcs.S header at releases/gcc-13.3.0 is reproduced
below. No GCC source modifications are needed by FACT.

Source: https://github.com/gcc-mirror/gcc/blob/releases/gcc-13.3.0/libgcc/config/bfin/lib1funcs.S
Git blob: 9d159d83d68853aca116c436b34a7bea525d963f
GCC source release: https://ftp.gnu.org/gnu/gcc/gcc-13.3.0/
The GNU GPL v3 text is provided at ../LICENSE; the exact upstream
COPYING.RUNTIME text is in GCC-Runtime-Exception-3.1.txt
(blob e1b3c69c179dfaff5744ea4bf853e6b0d90c9ef9).
These permissions apply to covered GCC runtime files, not as a change
to the FACT software license.

## Original upstream header

```text
/* libgcc functions for Blackfin.
   Copyright (C) 2005-2023 Free Software Foundation, Inc.
   Contributed by Analog Devices.

This file is part of GCC.

GCC is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 3, or (at your option)
any later version.

GCC is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

Under Section 7 of GPL version 3, you are granted additional
permissions described in the GCC Runtime Library Exception, version
3.1, as published by the Free Software Foundation.

You should have received a copy of the GNU General Public License and
a copy of the GCC Runtime Library Exception along with this program;
see the files COPYING3 and COPYING.RUNTIME respectively.  If not, see
<http://www.gnu.org/licenses/>.  */
```
