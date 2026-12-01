# atari-sdk

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)
[![target: Atari TOS](https://clang-retro.github.io/assets/brand/badges/atari.svg)](https://clang-retro.github.io/atari-sdk/)

The Atari SDK lets you make programs for the Atari ST, STe, TT and Falcon
with clang from [clang-retro/llvm](https://github.com/clang-retro/llvm).
The programs operate on TOS 1.0 to 4.x, on EmuTOS and on all 68k CPUs.
The SDK has a C library, all of the GEMDOS, BIOS and XBIOS calls, the
Line-A calls, and the GEM AES and VDI. We wrote all of its files, so you
can redistribute them.

Completeness: 100% of the Atari TOS API ([how we measure](docs/completeness.md)).

## Quick start

The sysroot is in the clang-retro toolchain package. Compile a program
with this command:

    clang --target=m68k-atari-tos -O2 hello.c -o hello.tos

## Documentation

- [Using the SDK](docs/using.md)
- [Running programs](docs/running.md)
- [Building the sysroot](docs/building.md)
- [Not there yet](docs/status.md)
- [Completeness](docs/completeness.md)
- [Documentation site](https://clang-retro.github.io/atari-sdk/)

## License

The SDK is under the Apache License v2.0 with LLVM Exceptions, the
license of the LLVM Project.
Refer to [LICENSE](LICENSE) and [docs/license.md](docs/license.md).
