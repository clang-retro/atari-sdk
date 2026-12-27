# atari-sdk

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)
[![target: Atari TOS](https://clang-retro.github.io/assets/brand/badges/atari.svg)](https://clang-retro.github.io/atari-sdk/)

The Atari SDK lets you make programs for the Atari ST, STe, TT and Falcon
with clang from [clang-retro/llvm](https://github.com/clang-retro/llvm).
The programs operate on TOS 1.0 to 4.x, on EmuTOS and on all 68k CPUs.
The SDK has a C library, the C++ library, all of the TOS system calls,
and the GEM AES and VDI. We wrote all of its files, so you can
redistribute them.

Completeness: 100% of the Atari TOS API ([how we measure it](docs/completeness.md))

## Get started

- [Install the compiler and the SDK](docs/install.md). One command
  installs them on Linux. A Docker image is also available.
- [Start a CMake project](docs/cmake.md).
- [Build the sysroot yourself](docs/building.md).

## Documentation

- [Using the SDK](docs/using.md)
- [C++](docs/cxx.md)
- [Running programs](docs/running.md)
- [Completeness](docs/completeness.md)
- [Not done yet](docs/status.md)
- [Documentation site](https://clang-retro.github.io/atari-sdk/)

## License

The SDK is under the Apache License v2.0 with LLVM Exceptions, the
license of the LLVM Project. Refer to [LICENSE](LICENSE) and [docs/license.md](docs/license.md).
