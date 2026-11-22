# LIBCMT's pull order says which C runtime names the game spelled the old way, and that libcpmt came first

Family: tools

**Symptom:** under `tools/link7.py`, LIBCMT's members come in another order than the original's, with members the
original doesn't have (LIBCMT's `new.obj` and `lldiv.obj`) and some far earlier than the original's
(`strnicmp.obj`, `strlwr.obj`, `getcwd.obj`, `chdir.obj`, `strupr.obj`, `stricmp.obj`). LINK searches each library
for the names still unresolved in the order they were first referenced (objects in command-line order, each in its
symbol table's order), and searches OLDNAMES.lib after LIBCMT: a call spelled `strnicmp` asks for `_strnicmp`, which
only OLDNAMES's alias turns into LIBCMT's `__strnicmp`, so its member comes in LIBCMT's second pass, at the end. The
original's `strnicmp.obj`, `strlwr.obj`, `getcwd.obj`, `chdir.obj` and `strupr.obj` are all in that last run, so no
object of the original called `_strnicmp`, `_strlwr`, `_getcwd`, `_chdir` or `_strupr` directly; its `stricmp.obj`
comes after `_ctype.obj`, which VehicleModelInfo.cpp's `isdigit` (in AddVehicleRemapTxd, after SetAnimFile) pulls,
so nothing before it called `_stricmp` directly either, CGeneral::faststricmp (PedModelInfo.cpp, 174th) included.
And 821195-8212f0 is LIBCPMT's `newaop.obj`, `newop.obj`, `string.obj` and `nomemory.obj`, ahead of LIBCMT's first
member: libcpmt was searched before LIBCMT, so the first object's `/DEFAULTLIB` (Building.cpp's) named libcpmt
first, which cl writes for a C++ header's `#pragma comment(lib)` ahead of `/MT`'s LIBCMT.

**Try:** read `/VERBOSE`'s `Found`/`Loaded` lines for LIBCMT against the original's member order: a member the
original has late was asked for only through OLDNAMES, so use the old spelling (`stricmp`, `strnicmp`, `strlwr`,
`strupr`, `getcwd`, `chdir`) in every object before the original's first direct reference; a library's member coming
before LIBCMT's first says that library was the first default library. A 64-bit division that config/aliases joined
to `__aulldiv` (`__alldiv,_div64`) is an unsigned one in the source (AEWMADecoder.cpp's duration). LIBCMT went from
218 of 216 members, 195 in order, to 215 of 215, 210 in order (214 once D3DX's strings no longer pull its shader members early, #3843).
