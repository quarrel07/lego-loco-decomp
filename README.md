# LEGO Loco (1998) decompilation

A matching decompilation of LEGO Loco (LEGO Media and Intelligent Games, 1998). It rebuilds the game and its screensaver byte for byte from source.

| File | What it is | Size | SHA-1 |
|---|---|---|---|
| loco.exe | the game (v1.18.003, built October 6, 1998) | 1,117,696 bytes | `00f9168f0382253259abc92dba0a5a5eb01e6c6f` |
| LEGO LOCO.scr | the screensaver | 173,568 bytes | `90dda946bcb5a7ac70b2d58523a1a4080f08ff58` |

These are the files of the retail release. The English, Dutch, Danish, Swedish, Italian and Spanish discs have the same loco.exe. The demo (v1.19.002) and the 1999 Taiwanese release (v1.12.008) aren't supported.

Both programs are written in C++ and built with Visual C++ 5.0. The screensaver also uses Visual C++ 6.0's screensaver library.

## About the decompilation

- **No game files.** The repository holds only source code, with no game files and no Microsoft files. The parts of the original files that aren't code, such as the variables' starting values, the tables of virtual functions and the resources, are copied from your own files when you build.
- **A few small pieces aren't original code.** The original linker threw away some unused code, and that left marks in the files that ordinary code can't reproduce. A few made-up pieces, called stand-ins, take its place. Where the original's source files began and ended is also only partly known. Each stand-in is labeled in the source, and [INFERRED.md](INFERRED.md) lists them with everything else that is inferred rather than proven.
- **Calls by name.** The source calls functions by name. Before compiling, `tools/call_names.py` turns those names into the addresses the matching build compiles against, so the text the compiler is given isn't exactly the text in the files.
- **Descriptive names.** The game's files keep none of their own names, only those of Windows and Microsoft's C and C++ runtime libraries. Each function, class and variable is named after what it does, or after its address where that isn't known yet.

## Installation

You need your own copies of:

- the LEGO Loco game disc
- the Visual C++ 5.0 disc (Visual Studio 97) and its Service Pack 3 (compiler 11.00.7022, linker 5.10.7303)
- the Visual C++ 6.0 disc, for its screensaver library only
- the DirectX 6.0 SDK
- the Platform SDK of December 1997, for its Windows import libraries

The path to the repository can't contain spaces.

### Windows

#### Step 1: Install dependencies

Install [Python](https://www.python.org/) 3.9 or later and [Git](https://git-scm.com/), then clone the repository.

#### Step 2: Copy the game, Visual C++ and the SDKs

| Copy | To |
|---|---|
| `loco.exe` and `LEGO LOCO.scr` from the game disc's `Exe` folder | `game\` |
| `BIN`, `INCLUDE`, `LIB` and `REDIST` from Visual C++ 5.0's `DEVSTUDIO\VC` folder | `reference\msvc50sp3\VC\` |
| Service Pack 3's `ALL\VC` and `ENU\VC` folders, over the last copy | `reference\msvc50sp3\VC\` |
| the files in Service Pack 3's `ALL\SHARED\BIN` folder | `reference\msvc50sp3\VC\BIN\` |
| `VC98\LIB\SCRNSAVE.LIB` from the Visual C++ 6.0 disc | `reference\msvc60\` |
| the DirectX 6.0 SDK's `LIB` folder | `reference\dx6sdk\lib\` |
| `ADVAPI32.LIB`, `COMDLG32.LIB`, `GDI32.LIB`, `KERNEL32.LIB`, `OLE32.LIB`, `SHELL32.LIB`, `USER32.LIB`, `VERSION.LIB`, `VFW32.LIB` and `WINMM.LIB` from the Platform SDK's `LIB\I386` folder | `reference\psdk1997\lib\` |

The `game` and `reference` folders aren't in the repository: create them, and every folder below them, as you copy.

#### Step 3: Build

```
py tools\check_all.py
```

### macOS

#### Step 1: Install dependencies

Install Python 3.9 or later, Git and [CrossOver](https://www.codeweavers.com/crossover), then clone the repository. Create a CrossOver bottle named "LegoLoco VC5":

```
/Applications/CrossOver.app/Contents/SharedSupport/CrossOver/bin/cxbottle --bottle "LegoLoco VC5" --create --template win10_64
```

If CrossOver is somewhere else, such as `/Applications/CrossOver/CrossOver.app`, set `LOCO_CROSSOVER` to its place, and use that place in the command above.

#### Step 2: Copy the game, Visual C++ and the SDKs

| Copy | To |
|---|---|
| `loco.exe` and `LEGO LOCO.scr` from the game disc's `Exe` folder | `game/` |
| `BIN`, `INCLUDE`, `LIB` and `REDIST` from Visual C++ 5.0's `DEVSTUDIO/VC` folder | `reference/msvc50sp3/VC/` |
| Service Pack 3's `ALL/VC` and `ENU/VC` folders, over the last copy | `reference/msvc50sp3/VC/` |
| the files in Service Pack 3's `ALL/SHARED/BIN` folder | `reference/msvc50sp3/VC/BIN/` |
| `VC98/LIB/SCRNSAVE.LIB` from the Visual C++ 6.0 disc | `reference/msvc60/` |
| the DirectX 6.0 SDK's `LIB` folder | `reference/dx6sdk/lib/` |
| `ADVAPI32.LIB`, `COMDLG32.LIB`, `GDI32.LIB`, `KERNEL32.LIB`, `OLE32.LIB`, `SHELL32.LIB`, `USER32.LIB`, `VERSION.LIB`, `VFW32.LIB` and `WINMM.LIB` from the Platform SDK's `LIB/I386` folder | `reference/psdk1997/lib/` |

The `game` and `reference` folders aren't in the repository: create them, and every folder below them, as you copy.

Files copied from a disc are read-only, so run `chmod -R u+w reference` before copying the service pack over them.

#### Step 3: Build

```
python3 tools/check_all.py
```

#### Optional: native tools on Apple Silicon

On an Apple Silicon Mac, `loco.exe` and the screensaver can be built with native copies of Visual C++ 5.0's compiler and linker instead of CrossOver. Setting them up takes about 20 minutes, once, and needs Xcode's command line tools, CMake, Ninja, Java (JDK 21 or later) and [Ghidra](https://ghidra-sre.org/) 12.1:

```
export GHIDRA_INSTALL_DIR=/path/to/ghidra
python3 tools/native/setup.py
```

The setup reads your own Visual C++ 5.0 files in `reference/` and writes the native programs to `build/native`. Then build with them:

```
python3 tools/check_all.py --tools native
```

The result is the same as through CrossOver, byte for byte.

### The result

`tools/check_all.py` builds both files and checks each one against yours. It prints one line per file, and a successful build ends with:

```
2 of 2 files match byte for byte, built with the stand-ins listed in INFERRED.md
```

To build only the game, add `--game-only` to the build command, alone or together with `--tools native`. Then you can leave out `LEGO LOCO.scr` and the Visual C++ 6.0 disc when you copy.

To build a single file, use `tools/whole_build.py` for the game or `tools/scr_build.py` for the screensaver.

## Project structure

```
LOCO/      loco.exe, one source file for each of the original's
SCR/       LEGO LOCO.scr
include/   the header both programs compile with
config/    function lists, file layout and symbols
tools/     the build and the checks
```

## Tools used

Ghidra, decomp-permuter, and Wine (run through CrossOver on macOS).

## Legal

This is a preservation and research project. It is not affiliated with or endorsed by any owner of LEGO Loco.

- The code was rebuilt from the game's own files. No original source code was used.
- The project claims no rights over the game or its code.
