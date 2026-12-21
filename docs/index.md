---
hide:
  - navigation
---

# Atari SDK

<!-- include README.md "" -->

```sh
clang --target=m68k-atari-tos -O2 hello.c -o hello.tos
clang --target=m68k-atari-tos -O2 gemhello.c -o gemhello.prg
```

## Contents of the SDK

The SDK has these parts:

- The C library. This is [picolibc](https://github.com/clang-retro/picolibc)
  with a TOS layer (startup code, `malloc`, files, directories and time).
  The compiler-rt builtins are also in the sysroot. All of these are
  68000 code.
- `<osbind.h>`. This header has all of the GEMDOS, BIOS and XBIOS calls,
  with the TT and Falcon video calls.
- `<aes.h>`, `<vdi.h>` and `<gem.h>`. These headers give the GEM AES and
  VDI as functions in `libgem.a`. The names and the arguments are the
  same as in gemlib.
- `<natfeats.h>`. Native Features let a program print to the host when it
  operates in Hatari or ARAnyM.
- Examples, and scripts that run programs on EmuTOS in Hatari.

We wrote all of the files for this project from the public descriptions
of the TOS calls. They are under the Apache License v2.0 with LLVM Exceptions (refer to
[License](license.md)),
thus you can redistribute all of the SDK. The SDK does not use files from
Atari TOS, its ROMs or its development kits. The tests operate on
[EmuTOS](https://emutos.sourceforge.io), the free (GPL) TOS replacement.
Thus the tests do not need an Atari ROM.

<div class="grid cards" markdown>

-   :material-rocket-launch: **Write programs**

    ---

    [C programs, the ABI and OS calls](using.md): the startup code, memory, files and `<osbind.h>`.

-   :material-window-maximize: **GEM**

    ---

    Windows, menus, dialogs and VDI graphics with [`<gem.h>`](using.md#gem).

-   :material-play-circle: **Run programs**

    ---

    [On EmuTOS in Hatari](running.md), headless, on an emulated ST, STe, TT or Falcon.

-   :material-download: **Get it**

    ---

    The sysroot ships in the [clang-retro toolchain package](https://clang-retro.github.io/toolchain/toolchain/), or [build it yourself](building.md).

</div>

<figure markdown>
![gemhello, a GEM program, on an emulated Atari ST with EmuTOS.](images/gemhello-st.png){ width="720" }
<figcaption>gemhello, a GEM program, on an emulated Atari ST with EmuTOS.</figcaption>
</figure>
