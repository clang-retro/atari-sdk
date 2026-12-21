# atari-sdk

[![built with clang-retro](https://clang-retro.github.io/assets/brand/badges/built-with.svg)](https://clang-retro.github.io/)
[![target: Atari TOS](https://clang-retro.github.io/assets/brand/badges/atari.svg)](https://clang-retro.github.io/atari-sdk/)

The Atari SDK lets you make programs for the Atari ST, STe, TT and Falcon
with clang from [clang-retro/llvm](https://github.com/clang-retro/llvm).
The programs operate on TOS 1.0 to 4.x, on EmuTOS and on all 68k CPUs.
The SDK has a C library, the C++ library (C++26, with exceptions), all of
the GEMDOS, BIOS and XBIOS calls, the Line-A calls, and the GEM AES and
VDI. We wrote all of its files, so you
can redistribute them.

Completeness: 100% of the Atari TOS API ([how we measure](docs/completeness.md)).

## Quick start

Install the compiler and the Atari sysroot with one command
(Linux x86_64):

```sh
curl -fsSL https://clang-retro.github.io/install.sh | sh -s -- atari
export PATH="$HOME/.local/opt/clang-retro/bin:$PATH"
clang --config=atari.cfg -O2 hello.c -o hello.tos
```

Or use the Docker image (any host that runs Docker):

```sh
docker run --rm -v "$PWD:/src" ghcr.io/clang-retro/atari clang -O2 hello.c -o hello.tos
```

Refer to [Installing](docs/install.md) for all of the options, and to
[Building](docs/building.md) to build the sysroot yourself.

To start a CMake project, use the [CMake template](https://github.com/clang-retro/cmake-template):

```sh
cmake -B build -DCLANG_RETRO_TARGET=atari
cmake --build build
```

Refer to [Start a CMake project](docs/cmake.md).

## Documentation

- [Installing](docs/install.md)
- [Using the SDK](docs/using.md)
- [C++](docs/cxx.md)
- [Running programs](docs/running.md)
- [Building the sysroot](docs/building.md)
- [Not there yet](docs/status.md)
- [Completeness](docs/completeness.md)
- [Documentation site](https://clang-retro.github.io/atari-sdk/)

## License

The SDK is under the Apache License v2.0 with LLVM Exceptions, the
license of the LLVM Project.
Refer to [LICENSE](LICENSE) and [docs/license.md](docs/license.md).
