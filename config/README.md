# config

What the build reads besides the source. Addresses, sizes and names only: no bytes of the game.
Each `.tsv` file has a header row, and each one-column list (`.txt`) starts with its column's name; addresses are hexadecimal.

## loco.exe

| File | What |
|---|---|
| `target.json` | the original file: size, SHA-1, header fields, sections, imports, resources, Rich header (`tools/pe_target.py --check` compares a file with it) |
| `toolfiles.sha1` | every compiler program, header and library the build uses, with its SHA-1 (`tools/toolfiles.py`) |
| `files.tsv` | the 86 source files (objects) of the game code in address order: first and last function, and for the start of each file how sure it is (`proven`, `likely`, `guess`, or `stand-in`: one of the 22 borders added for the Rich header's count of 86, see INFERRED.md) and the evidence |
| `functions.tsv` | every function of the original's code: first instruction, end, whether it is a catch block, the import slot of a thunk, the bytes its `RET n` pops, and the continuations a catch block returns to. The compare uses it to find each function's bytes |
| `iat.tsv` | the import address table: each slot's DLL and function |
| `head_symbols.tsv` | per source file, the number of unused names declared at its top, standing for the declarations of the original's headers in front of the file's code (they change the compiler's register choices; INFERRED.md) |
| `address_names.tsv` | functions whose constants stay plain numbers instead of named addresses (`fixed`) |
| `classes.tsv` | the classes rebuilt from the exe: destructor, constructors, whether the destructor is virtual |
| `call_names.txt`, `fn_names.txt` | functions the code calls by name with their own types (as plain functions, or as members of their class) |
| `call_members.tsv` | member functions that leave their object unused: the source writes them as members (`u32 self` first), the original declared them `__stdcall` or `__cdecl` without it; `tools/call_names.py` gives this build the original's form |
| `ctor_names.txt`, `dtor_names.txt` | constructors and destructors called by name |
| `call_rawptr.txt`, `call_rawref.txt`, `call_ret.tsv` | how some of those are declared: plain pointer parameters, parameters passed on unchanged, another result type |
| `library_names.tsv` | library functions the game calls, by their real names in Visual C++ 5.0's libraries, with the evidence |
| `library_data.tsv` | library variables the game reads, by their real names, with the evidence |
| `whole_data.tsv` | where the game's part of each data section starts and ends (rows named by section), and names the C runtime uses that the game's objects define first (rows `name`) |

## LEGO LOCO.scr (`scr/`)

| File | What |
|---|---|
| `target.json` | the original file (as above) |
| `toolfiles.sha1` | the compiler programs, headers and libraries the screensaver's build uses |
| `flags.txt` | the compiler options |
| `functions.tsv` | the screensaver's game functions in address order: size, symbol, source file |
