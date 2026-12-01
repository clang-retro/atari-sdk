# Completeness

The SDK has 100% of the Atari TOS C API. This page tells how we measure
this number and gives the result for each area.

## Reference

The reference is the C API of Atari TOS 4.04, the last TOS from Atari.
It has these areas:

- GEMDOS (`trap #1`), BIOS (`trap #13`) and XBIOS (`trap #14`). The XBIOS
  includes the TT and Falcon video calls and the Falcon DSP and sound
  calls.
- Line-A (the `$Axxx` opcodes).
- The GEM AES 4.1 of MultiTOS.
- The GEM VDI, with the GDOS, metafile and printer escapes.

Each function of the reference has one entry, with its usual C name. The
public descriptions of TOS (for example the Atari Compendium) give these
names. The reference does not include MiNT, MagiC, NVDI or SpeedoGDOS
extensions. It does not include the C library, because picolibc supplies
the ISO C functions.

## Method

1. `tools/completeness.py` has the list of reference functions for each
   area.
2. For each function, the script finds a macro, a prototype or an
   inline function in the SDK header for that area. For the AES and the
   VDI, the script also finds the function definition in `gem/aes.c` or
   `gem/vdi.c`.
3. A function is present only if all of these items are found.
4. The completeness is the number of present functions divided by the
   number of reference functions, over all areas. The script rounds the
   result down to a whole percent. Each function has the same weight.

Use these commands to get the result:

    python3 tools/completeness.py
    python3 tools/completeness.py --markdown

The CI runs `python3 tools/completeness.py --check`. This command
fails if the number in `README.md` is not the same as the result. When
you add a function, run the script and change `README.md` and this page.

## Result

| Area | Present | Reference | Percent |
|------|--------:|----------:|--------:|
| GEMDOS | 54 | 54 | 100% |
| BIOS | 12 | 12 | 100% |
| XBIOS | 106 | 106 | 100% |
| Line-A | 16 | 16 | 100% |
| AES | 78 | 78 | 100% |
| VDI | 112 | 112 | 100% |
| **All** | **378** | **378** | **100%** |

## Notes

- 100% tells that the SDK declares each reference function with the
  usual C name and arguments. It does not tell that each function was
  tested on each machine.
- The DSP and sound calls operate only on the Falcon. The TT and Falcon
  calls operate only on these machines. Examine the `_MCH` and `_SND`
  cookies before you use them.
- Atari told developers not to use Line-A on the TT and the Falcon. Use
  the VDI on these machines.
- If you add a function to the reference, add it to the table in
  `tools/completeness.py` and then add it to the SDK.
