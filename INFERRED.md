# What is inferred, not proven

A build with the original's bytes doesn't prove everything. This list names what the bytes can't show: the stand-ins (code or settings that are there only because they give the original's result) and the choices that fit but have no direct evidence. When new evidence settles an item, the source and this list change together.

The decomp may only be called identical WITH these stand-ins. Every one is marked in the source (`STAND-IN` or `INFERRED`), and `tools/standins.py` checks the made-up functions on every link.

The variables' starting values, the tables of virtual functions and the resources aren't decompiled: the build copies them from your own files ("The data" below says where each piece copied from `loco.exe` goes).

## loco.exe

### Source files
- **The number of files.** The Rich header (a record of its tools that the linker writes into the exe) counts 546 objects without a compiler stamp. The whole link (`tools/plain_link.py --whole`) has 460 such objects that are not the game's: 265 members of the Windows import libraries and 195 files of the C runtime. That leaves 86 for the game, and the build has 86 files (`config/files.tsv`). Only 64 of them come from evidence or from the class groups (the evidence column of `config/files.tsv`). The other 22 borders are STAND-INS (below): they are there because the count needs them, and with them the built exe is the original byte for byte. A border changes nothing else in the exe as long as the order of the functions stays the same. Not known: whether the original had exactly 86 game files (fewer, if its link loaded more library files that left no trace: each such file would stand in the place of one border), and where any of the 22 stood.
- **Where each file starts.** 1 start is proven (the first function), 4 are likely, 59 are guesses and 22 are stand-ins.
- **The 22 stand-in borders** (rows marked `stand-in` in `config/files.tsv`). Each cuts an existing file in two at a function border, and both parts hold game code. The rule: cut where a run of functions that belong to no class meets the functions of a class (or, once, where two classes meet), longest runs first, and only where every function of both parts still compiles to the original's bytes with no new name count.

  | New file starts at | In front of the border | Behind it |
  |---|---|---|
  | 00401f50 | 17 functions without a class | class 004773f0 |
  | 00403ba0 | class 004773f0 (its last function in the file, 004028b0) | 8 functions without a class |
  | 00405790 | 5 functions without a class | class 00477488 |
  | 00408aa0 | 19 functions without a class | class 004774d0 |
  | 0040b500 | 20 functions without a class | class 00477564 |
  | 0040f1c0 | 16 functions without a class | class 00477680 |
  | 00418340 | class 00477930 (its last function, 00418210) | 13 functions without a class |
  | 00426140 | class 00477c30 and 5 functions without a class | the functions of class 004779f8 in this file |
  | 0042cce0 | 8 functions without a class | class 00477d30 |
  | 0042fdf0 | class 00477d88 (its last function, 0042f8b0) | 10 functions without a class |
  | 00436b20 | 6 functions without a class | class 00478130 |
  | 00440c60 | 13 functions without a class | class 004781cc |
  | 00441b40 | class 004781d0 (its last functions, from 00441a00) | 7 functions without a class |
  | 00442850 | 4 functions without a class | class 00478264 |
  | 00445f70 | 25 functions without a class | class 00478270 |
  | 00448990 | 11 functions without a class | class 00478278 |
  | 0044e8d0 | 16 functions without a class | class 00478378 |
  | 00451180 | a function of class 00478428 (00450d60) | 16 functions without a class |
  | 00452e10 | 4 functions without a class | class 004784c0 |
  | 00454b50 | 9 functions without a class | class 0047851c |
  | 0045ce40 | 40 functions without a class (the file with the game's global variables) | the first function there that uses the table 00477798 |
  | 00461610 | 16 functions without a class | class 00479168 (the thread class) |

  Other sets work as well. 39 borders of this kind were tried. With 25 of them every function still matches as it is; all 25 together give the same exe with a count of 549, so any 22 of the 25 should do (2,300 sets; measured: all 25, and these 22). The three left out are the shortest runs (00412870 and 00438bc0 with 3 functions, 00448f30 with 2). At the other 14, one to four functions stop matching, because the compiler orders some operands by the number of names declared in the file (0040cfa0, 0040e130, 00413ab0, 0041d250, 004202f0, 0042a850, 004326f0, 0043d0a0, 00442ea0, 00447b20, 0044c150, 00454cf0, 004580a0, 0045b500); they would need new name counts. The 1,178 other function borders inside the 64 files were not tried. None of the 25 changes the list of functions the linker can merge, so the folding stand-ins stayed as they were.
- **The files' names** aren't known. Each file is named after its first function's address.
- **Two files set a compiler option in the source** (`#pragma optimize("w")`, `LOCO/funcs_obj05_00405a20.cpp` and `LOCO/funcs_obj07_00408aa0.cpp`). Their functions match only with it. Whether the original set it in the source or on the command line isn't known.

### Names
The exe keeps none of the game's own names, only those of the imports and of Microsoft's C and C++ runtime libraries. Every function, class, field and variable name was chosen for this decomp.
- **C runtime names picked between equals** (`config/library_names.tsv`): `memmove` (same code as `memcpy`), `stricmp` (the same entry as `strcmpi`), `vsprintf` (could be `_vsnprintf`), `exit` (another name of the same library file would do).
- **The game called `stricmp`, `strnicmp`, `strupr` and `fcloseall` by their old names.** Likely: the library's files stand in the exe in an order that only the old names explain.

### Source shapes inside matched functions
All 1,281 game functions compile to the original's bytes. For many of them the natural C++ didn't give the original's register choices or instruction order, and a shape that has no meaning was added until it did. The exe shows the bytes; the original's wording isn't known.
- **Marked lines** (`STAND-IN` marks 378 lines in 47 of the files in `LOCO/`, the name counts below included): empty tests such as `if (x == 0) { }`, a value read a second time, a `volatile`, a `goto` into another case, a store written twice.
- **Rows of empty blocks** (235 lines in 6 files): the compiler orders some operands by how many expressions came before them in the file. The blocks only raise that count.
- **Name counts** (`// DECOMP_SYMBOLS n` and `// DECOMP_FUNCS n`: 103 lines in `LOCO/`, and 5 file heads in `config/head_symbols.tsv`): the same compiler rule counts the names declared earlier in the file. The original's headers and neighbors declared names we don't have, so a marked line declares that many unused ones. Each line says which values work.

### Classes
- **The class layouts** are read from the code: field offsets and sizes are evidence, the fields' types and the split into classes are inferred.
- **The container classes** (an array, a list and a sorted list of pointers) were most likely three class templates: written that way, the ten tables of virtual functions in the exe fit exactly and the compiler-made functions at the end of three files come out in the original's order. Not known: whether they were templates or macros, their names, and the types they held. `LOCO/` has them as templates. Two shapes inside them are guesses that the bytes support: the constructor without a size stores the capacity and then tests the stored field (no local variable), and the sorted list's `Set` returns the stored item through a small inline accessor of the array (`Item(i)`). With the accessor the compiler orders the two registers of the last load by its name counts, so the same template text gives the original's `[ecx+edi]` for the first type of 00422ec0's file and `[edi+ecx]` for the other three types; written directly (`return items[i];` or as a sum) every type gets the same order. The accessor's name and whether the original had exactly this function are not known.
- **The picture class** (vtable 00477D28) is one class with two constructors (0042a110 and the copying 0042a1c0) and a virtual destructor, in one file (`LOCO/funcs_obj32_00429ef0.cpp`). The exe has the destructor's code three times: on its own at 0042a370, inside the deleting destructor 0042a140 and inside 0042a610, which destroys a local copy. Written inside the class, the compiler does the same. Not known: whether the original wrote it inside the class or marked it `inline`.

### Functions that the linker merged
The linker keeps one copy of functions with the same code. The container templates give the same function for every type they are used with, so the original had more functions than the exe shows: written as templates, the build has 78 such copies that the linker merges away, in 21 groups.

Which copy the linker keeps depends on the size, the number of references and the place of every function in the link, dropped ones included (a model of the linker's sort, written for this project, repeats its choice exactly). The original's choices need stand-ins for dropped functions. With the templates in `LOCO/` there are 25 groups to get right: 21 of the templates and 4 of the library (one of them the static `fix_grouping`, which the library's `initnum` and `initmon` files both have: the original keeps the second). A set of 13 stand-ins gives the original's copy in all of them (below), and the plain link then places all 1,281 functions and all 154 library files at their address (508 functions before the picture class 00477D28 was one class, 404 before the templates).

### Stand-ins for code that the linker dropped
The original linker left out functions that nothing used. Their instructions are lost, but they changed the order of the library's files, the order of the imports, and which copy of a merged function the linker kept. Small functions in the source take their place. The linker drops them again, and `tools/standins.py` checks on every link that each is marked and that none is in the exe.

**Where the exe shows that code stood** (`Dropped_...`, 6 functions): a library file or an import name stands in a place that no surviving code explains.

| Stand-in | What the exe shows | What isn't known |
|---|---|---|
| `Dropped_00401000` (before 00401000) | USER32's name list starts with IsRectEmpty, IntersectRect, SetRect, ahead of everything the first file's code uses | What the function did |
| `Dropped_00406ba0` | Two library files of the printf family stand ahead of their turn: a function between 004068d0 and 00409e70 called `vsprintf` or `_vsnprintf` | Which of the two, the exact place, what else it did (a debug print is likely) |
| `Dropped_00415440` | `GetMessageA` and `SetLastError` stand at this file's place in the lists; no code here calls them | That one function made both calls, and what it did |
| `Dropped_004363c0` | The library's `_purecall` file stands where this file's turn is; the file's class has two pure virtual slots | Nothing about code: it stands in for the class's table, which the build still copies as data. It goes when the table is compiled |
| `Dropped_0045caa0` | Two library files (`fflush`, and the one with `exit`) stand between `fclose` and `fread` with no caller in the game. And 40 bytes of the library's zero-filled data stand between two of its files (`mbctype`, `stdargv`) that no surviving code brings: the text buffer of `asctime` and the two buffer pointers of the print functions. Only a call of `ctime` plus a call of one of `printf`, `fprintf`, `vprintf`, `vfprintf`, `puts`, `fputs`, after the first use of `_splitpath` in link order, gives exactly that (every name of the three libraries was tried, alone) | Which name of the `exit` file, which of the six print functions (`fprintf` here), whether all the calls stood in one function, what it did (a log writer with a time stamp would look like this) |
| `Dropped_004616c0` | `WaitForSingleObject` comes before `SetThreadPriority` in the name list | What the function did |

**Made up by search** (`StandIn_...`): nothing in the exe points at these functions themselves. Each set is the simplest one found that gives the original's result, and other sets work as well.

| Stand-in | What the exe shows | What isn't known |
|---|---|---|
| `StandIn_00415440_imports` (one function, three imports: `IsWindow`, `GetTickCount`, `GetCurrentProcessId`) | The linker sorts the import slots of all DLLs together, over every import it loaded, dropped ones included. The original's order of the 236 slots comes out only if dropped code used two more KERNEL32 imports and one more USER32 import, first met between the files of 0040f6b0 and 00417d50. With the function: 236 of 236 slots, the import tables identical. Without: 154 | Which three imports (any unused ones do), whether it was one function or three, where exactly (28 places work for one function; three separate places work in 24,863 more ways), and the code. No set of one or two imports works |
| `StandIn_00463670_fold` (an empty function before the last game function) and twelve more `StandIn_<address>_fold` functions (before 00401820, 00409980, 0040d8e0, 0040ed20, 0040eeb0, 0040fe50, 00412940, 00426a90, 0044c150 (two), 0044d830, 0045ca10) | The linker keeps one particular copy in each of 25 groups of identical functions (21 of the container templates, 4 of the C runtime). With these thirteen the plain link keeps the same copy in all 25, and all 154 library files stand at the original's address. Without the twelve: 12 of 25 | All of it. The linker sorts its list of functions by size and number of references, starting from the function in the middle of the list. The second one before 0044c150 (48 bytes, 8 references) is put exactly there, so that the sort starts from its size; short searches from other starting sizes (32 to 96 bytes) gave no complete set. The other eleven only shift later steps of the sort: their sizes, references and places come from a search, and the search has to be run again whenever a function that the linker can merge is added or removed. This set is the third: the first held until the picture class 00477D28 became one class, the second until `Dropped_0045caa0` got its `ctime` and `fprintf` calls (they bring four library files with six more functions the linker can merge; no place of the second set survived). The file of 00422ec0 has two copies each of the list's and the array's `Size`, and the original's order of the two kept ones (00424000, 00424010) rules out one of the four pairings: ten searched functions gave all 25 groups by file but that pairing, and an eleventh (16 bytes, 2 references, before 00401820; 75 other places near the start of the link work as well) corrects it. For the first set 253 others differed from it in a single function, and no smaller set was found; neither was tried again for this set |

**Why an identical exe doesn't prove them:** the order of the import slots and the kept copy of a merged function both come from a sort inside the linker that depends on everything in the link. A set of stand-ins that gives the right result can still be wrong, and other sets that work are known to exist.

### The data
The whole exe needs every byte of the data sections at its original address. The compiler writes a few data items itself (58: the container templates' tables, one-slot tables of classes, a constant, three type descriptors for `throw`). Everything between them is copied from your `loco.exe` when the build runs (`tools/whole_data.py`; 21,159 bytes of starting values and tables, and 52 bytes of start-up table). What the copy doesn't show:
- **Which file each piece of data belongs to.** The linker lays data out file by file. Each run of copied bytes is put into the file of the compiler-made item in front of it (53 runs in 37 files; the uninitialized variables go into the first file as one block). That gives the right bytes, but it is a guess of the "file border without evidence" kind: only the order is known. Ten borders in the variables are proven and not used yet.
- **The tables of virtual functions are copied**, except the container templates'. A class in the source declares only the virtual functions it needs to compile; the rest of its table comes from the exe. The functions a copied table points at are kept in the link by name (`/INCLUDE`), because the linker can't see the copied pointers.
- **The start-up table** (13 entries, `.CRT$XCU`) is copied. In the original the compiler wrote it: the file of 0045c3c0 had 13 global objects with constructors, and 0045c530 to 0045c770 are their start-up stubs. The source writes those stubs as plain functions, so the compiler makes no table.
- **Two text literals are named for the C runtime** (`config/whole_data.tsv`): `"..."` at 0047f070 and the empty text at 004ff114. The runtime's own code uses the game's copies of them in the original, which happens only when the compiler pools equal literals under a name made from the text (`/Gf`) and the game's files come first. So the game was compiled with that option. The source doesn't use it yet (its texts are read from the copied data by address); the build defines the two names at their addresses instead. STAND-IN: the honest form is the literals in the source, compiled with `/Gf`.
- **Seven import slots the source reads by address** (`config/library_data.tsv`) get their import's name at the link step, like `filebuf::openprot` below.
- **The runs' alignment** is 4 bytes. More would move the start of the read-only data: the linker starts it at the largest alignment found in it, and the original's starts at an address that only fits 8 or less.
- **The resources come last on the linker's command line.** Only then does the linker list its tools in the Rich header in the original's order. Where the original's makefile had them isn't known beyond that.
- **Helper names** (`_WinMain@16` for the game's entry, nine names of calls the build makes by address) are written as aliases into the last file's object at the link step. The source calls every function by name; `tools/call_names.py` writes those calls as calls by address for Visual C++ 5.0, and nine of the callees have no name of their own in the compile. The aliases are name bindings only.

### Libraries
- **The Windows import libraries** are the Platform SDK's of December 1997 (every import hint is the original's). **DirectX:** the DirectX 6 SDK's `ddraw.lib`, `dsound.lib` and `dplayx.lib`.
- **`filebuf::openprot`** (`config/library_data.tsv`): the game reads this library variable in 14 places. The source still reads it by its address, and the link step gives the reference its real name. STAND-IN: the honest form is the library's class declaration in the source; it needs a retune of the files that use it.
- **The C runtime's code** comes from Visual C++ 5.0's own libraries; all 154 library files that the original has stand in the original's order.

## LEGO LOCO.scr (the screensaver)

- **Three game files, and where they meet.** The Rich header counts 204 objects without a compiler stamp; the link loads 201 library members (with the stand-in's two imports below), which leaves 3. The borders (`config/scr/functions.tsv`: the settings-file class; the window, dialog, folder and language code; the three functions SCRNSAVE.LIB calls) are chosen; any border that keeps the order of the functions gives the same exe.
- **`StandIn_RegSetString`** (STAND-IN, `SCR/locoscr.cpp`; `tools/scr_build.py` fails if it is in the output). The import slots come out in the original's order only if dropped code used two more ADVAPI32 imports (all 9 ways that two extra imports give every slot are ADVAPI32 pairs at the ADVAPI32 imports; no single import works). The function's size decides which copy of the C runtime's `_strncnt` LINK keeps (the original keeps `aw_cmp.obj`'s): sizes 37-63 and 128-144 bytes do, the old 88 did not; this one is 131. Not known: which two imports (any unused ones do), what the function did, and its place in the file.
- **The names of the variables** were chosen for this decomp. The uninitialized ones come out in the order of a hash of their names, so the names are picked to give the original's order.
- **SCRNSAVE.LIB** is Visual C++ 6.0's (every code section is the original's); the compiler, LINK and C runtime are Visual C++ 5.0's.
