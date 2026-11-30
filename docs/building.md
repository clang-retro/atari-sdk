# Building the sysroot

    BIN=/path/to/clang-retro/bin LLVM_SRC=llvm PICOLIBC_SRC=picolibc \
        ./build-sysroot.sh m68k-atari-tos

`tools/gen-osbind.py` writes `include/osbind.h` from its tables.
