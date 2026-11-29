# bin2arr

[Русский](README.md)

`bin2arr` is a command-line utility for embedding binary data in source code. It converts one or more files into array declarations for C, C++, Pascal, Rust, or assembly. Array values are written in hexadecimal.

## Build

Run the build commands from the project directory.

### GNU Make

`Makefile` is for GNU Make and uses a C++ compiler available as `c++`. It builds `bin2arr`.

```sh
make
```

### Open Watcom C++

`makefile.mak` was tested with Open Watcom C++ 1.9. Other Open Watcom versions may work, though compatibility with them is unverified. From a configured Open Watcom environment, run the following command to build `bin2arr.exe`.

```text
wmake -f makefile.mak
```

## Usage

```text
bin2arr [options] input_file [input_file ...]
```

| Option | Description |
| --- | --- |
| `-l C\|P\|Pascal\|R\|Rust\|A\|Asm` | Output language. Defaults to C, which also works for C++. |
| `-t b\|byte\|w\|word\|d\|dword` | Element size of 8, 16, or 32 bits. Defaults to 8 bits. |
| `-w N` | Elements per line. Defaults to 16, 8, or 4 for 8-, 16-, or 32-bit elements, respectively. |
| `-n NAME` | Array name. Defaults to a name derived from the input path. With multiple input files, an explicit name gets suffixes `_1`, `_2`, and so on. |
| `-o FILE` | Write the result to a file. Defaults to standard output. |

For 16- and 32-bit elements, bytes are read in little-endian order. If the final element is incomplete, its high-order bytes are filled with zeros.

C and C++ output uses the types `BYTE`, `WORD`, and `DWORD`. Define the required type in your code or include a header that defines it before using the generated declaration.

## Examples

Print a C or C++ byte array declaration.

```sh
./bin2arr -n sample tests/test1.bin
```

Save a Rust array declaration with 16-bit elements.

```sh
./bin2arr -l Rust -t word -n SAMPLE -o sample.rs tests/test1.bin
```

Generate a data array in basic assembly syntax. The array name appears on the first data line. Each data line uses `DB`, `DW`, or `DD` for 8-, 16-, or 32-bit elements, respectively.

```sh
./bin2arr -l Asm -n sample_data -o sample.inc tests/test1.bin
```

## License

This project is licensed under the GNU General Public License, version 3 or any later version.

[GPL-3.0-or-later](LICENSE)

Copyright (c) 2020–2022 Jauhen Leskavetz
