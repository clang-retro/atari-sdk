# C++

The SDK has the C++ library of LLVM: libc++, with libc++abi and libunwind.
You can use C++26 and all earlier standards.

## Compile a C++ program

Use `clang++`. Add `-std=c++26` for the newest standard:

```sh
clang++ --config=atari.cfg -std=c++26 -Os game.cpp -o game.tos
```

The default standard is C++17, the clang default.

## What the library has

- The containers, strings, algorithms and iterators.
- Ranges, with the C++26 views such as `views::concat` and
  `views::indices`.
- `<format>` and `<print>`.
- Coroutines (`<coroutine>`).
- iostreams, `<filesystem>` and `<charconv>`.
- `std::chrono::system_clock` and `std::chrono::steady_clock`.
- `std::random_device`. It gets its bits from `getentropy()` in the C
  library. These bits come from the clock and from timing jitter. They
  are not safe for cryptography.
- Many C++26 items, for example `std::function_ref`, saturation
  arithmetic and `std::span::at`. The `<version>` header tells which
  ones.

The library does not have these items:

- Threads (`<thread>`, `<mutex>`, `<atomic>` waits). A program has only
  one thread.
- The time zone database (`std::chrono::tzdb`). The system has no
  tzdata files.

## Exceptions and RTTI

C++ exceptions and RTTI are on by default. The driver links these
libraries:

| Options | Libraries |
|---|---|
| (default), `-fexceptions` | `lib/eh/libc++.a`, `lib/eh/libc++abi.a`, `lib/eh/libunwind.a` |
| `-fno-exceptions` | `lib/libc++.a`, `lib/libc++abi.a` |

Use `-fno-exceptions` to make a smaller program. Then the library calls
`abort()` where it would throw an exception.

The unwind tables (`.eh_frame`) and the exception tables
(`.gcc_except_table`) point to the code with PC-relative offsets, because
GEMDOS can relocate only 32-bit words at even offsets. The program loads
as one block, so these offsets are always correct. The linker script
`lib/tos.ld` puts the tables after the read-only data.

## CPUs

The libraries are for the 68000 and also run on the 68010, 68020, 68030
and 68040. The compiler does not use `MOVE from SR` for the 68000,
because this instruction is privileged on the 68010 and later CPUs.

## Program size

Sizes with `-Os -s`, for the 68000:

| Program | Exceptions | No exceptions |
|---|---|---|
| `std::vector` and `std::sort` | 87K | 28K |
| `examples/cxx26.cpp` | 499K | not tested |

A program that uses `std::format`, iostreams and exceptions has
approximately 400K to 600K of code. The linker removes the functions that
the program does not use (`--gc-sections`). Use `-Os`, and use
`-fno-exceptions` if you do not need exceptions. A 520ST has 512K of RAM:
use small parts of the library on such a machine.

## Test

`examples/cxx26.cpp` tests the library: ranges, `std::format`,
`std::print`, coroutines, exceptions, RTTI and C++26 items. It prints
one line for each check and then `PASS`. `tests/run-tests.sh` runs it in Hatari on an ST and on a Falcon.
