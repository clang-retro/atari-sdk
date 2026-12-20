# Building the sysroot

    BIN=/path/to/clang-retro/bin LLVM_SRC=llvm PICOLIBC_SRC=picolibc \
        ./build-sysroot.sh m68k-atari-tos

`tools/gen-osbind.py` writes `include/osbind.h` from its tables.

The script then runs `build-libcxx.sh`, which builds the C++ libraries
(libc++, libc++abi and libunwind) for the 68000 from `LLVM_SRC`. It needs
CMake 3.31 or later. It builds them two times: with exceptions into
`lib/eh`, and without exceptions into `lib`. It also installs the libc++
headers into `include/c++/v1`. Set `CXX=no` to skip this step. Refer to
[C++](cxx.md).
