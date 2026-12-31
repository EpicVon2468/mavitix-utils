# Mavitix C Standard Library

A mostly-compliant `libc` implementation.<br>
Aims to (mostly) follow POSIX.1-2024, C23, and any Linux-specific behaviour.

## Standards

- ELF: [ELF Object File Format](https://gabi.xinuos.com/)
- The C Standard: [ISO/IEC 9899:2024 (N3220)](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n3220.pdf)
- POSIX.1-2024: [IEEE Std 1003.1-2024 (The Open Group Standard Base Specifications, Issue 8)](https://pubs.opengroup.org/onlinepubs/9799919799.2024edition/)
- `x86-64` ABI: [System V ABI AMD64 Processor Supplement](https://gitlab.com/x86-psABIs/x86-64-ABI/)
- `aarch64` ABI: [Procedure Call Standard for the Arm® 64-bit Architecture (AArch64)](https://github.com/ARM-software/abi-aa/)
- `riscv64` ABI: [RISC-V ABIs Specification](https://github.com/riscv-non-isa/riscv-elf-psabi-doc/)
- `powerpc64` ABI: [64-Bit ELFv2 ABI Specification (Power Architecture)](https://openpowerfoundation.org/specifications/64bitelfabi/)
- `loongarch64` ABI: [ABI for the LoongArch™ Architecture](https://github.com/loongson/la-abi-specs/)
- `s390x` ABI: [ELF Application Binary Interface s390x Supplement](https://github.com/IBM/s390x-abi)

## Architecture Support

### Tier I

- `x86-64`

### Tier II

- `aarch64le`
- `riscv64le`

### Tier III

- `aarch64be`
- `powerpc64le-elfv2`
- `loongarch64`
- `s390x`

Only 64-bit processors are supported, and only under the `LP64` programming model.  Support for the `LLP128` programming model is intended in future.

## Operating System Support

### Tier I

- Linux; any distribution

### Tier II

- Android

## Notable Differences

- If `__MAVITIX_SOURCE` is defined, many function prototypes are changed to return or use `const` pointers instead of mutable pointers (especially where mutating said pointers is undefined behaviour).
- The `lconv` struct uses `const char *` instead of `char *` for its string fields.
- The `toascii` function is attributed with `unavailable` and/or `deprecated` if available.
- The `gets` function is attributed with `unavailable` and/or `deprecated` if available.
- The `ioctl` function accepts `int` (as musl-libc and others do) and not `unsigned long`, since the underlying syscall takes `unsigned int`.  gnu-libc compat is not possible in this case for ABI reasons.
- Mutation of the `environ` static variable by user programs or libraries is considered undefined behaviour under all circumstances, [as per spec](https://pubs.opengroup.org/onlinepubs/9799919799/basedefs/V1_chap08.html#tag_08:~:text=If%20the%20application%20modifies%20the%20pointers%20to%20which%20environ%20points%2C%20the%20behavior%20of%20all%20interfaces%20described%20in%20the%20System%20Interfaces%20volume%20of%20POSIX%2E1%2D2024%20is%20undefined).
- Functions in the `{__,}isCHARACTERISTIC_l` set are implemented as symbol aliases to `isCHARACTERISTIC`; the `locale_t` parameter is ignored.
- The buildscript aggressively optimises for the host machine.  Cross-compilation is a work-in-progress.
- POSIX IPv6 support is not likely to be added.
- `localedef` support will not be added unless the specification is changed to require it.
- The localisation categories `LC_PAPER`, `LC_MEASUREMENT`, and `LC_IDENTIFICATION` are not supported.
- Language codes can be arbitrarily used alongside territory codes without restriction.
- [N3322](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n3322.pdf) requires an explicit opt-in (`__MAVITIX_USE_N3322`) for pre-C2Y C editions.
- Macros such as `_GNU_SOURCE` are (generally) ignored, items which are feature gated behind them are declared regardless.
- Feature gates such as `__has_extension`, `__has_warning`, `__has_builtin` and the likes are used instead of checking compiler identity wherever possible.
