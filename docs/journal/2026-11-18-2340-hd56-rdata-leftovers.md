# 2026-11-18: hd56, `.rdata`'s leftovers placed (#2746)

**Done:**
- Five more RenderWare files have their RCS id, with their `.rdata` row moved back to the id's address (hd47's next):
  d3d9vertexdeclaration.c, D3D9pipe.c, d3d92drend.c, rwstring.c and nodeD3D9SubmitNoLight.c. Their labels of
  `config/labels/` now count from the id's row.
- `data-rows.py rdata` placed 21 more sections: the EH tables of eight dual functions (41c760, 444530, 445c30,
  45cea0, 4650f0, 46af50, 470150, 49ca50) and of 6513a0 (matched since), the section at 86f0ec, and eleven files' own
  sections it had refused as their source mentions NONMATCHING in a comment (Building.cpp, carai.cpp, script9.cpp,
  Interior.cpp, CustomCarEnvMapPipeline.cpp, specialfx.cpp, streaming.cpp, rpuvanim.c, batextur.c, d3d9convrt.c,
  baworobj.c).
- `data-rows.py` takes dual and equivalent functions' tables (they're placed in every build, `build.read_placed`), and
  a draft is a `#if`/`#ifdef` on NONMATCHING, not the word. `build.ready_object` skips a table's row in a link that
  leaves its function out (make-patch.py's trials), whose padding keeps the room.
- `git ls-files asm/` 575 to 553; `asm/rdata` 233,561 bytes of text to 219,253, 142 files
  to 120; data-coverage.py's `.rdata` in asm 0x8265 to 0x7d5b bytes.

**Learned:**
- Four of the RCS-id files don't match with the id first: rtquat.c, bamatrix.c, palquant.c and baresamp.c (their first
  constant isn't where the exe has it after the id: zeros come out there), and d3d9vertexshaderutils.c's
  `D3D9IdentityMatrix` lands at +0x58, where the exe has it 16-aligned at +0x60. They keep their rows and their ids
  stay asm; stdkey.c's four ids aren't next to its `.rdata` row (874e64), so moving that row can't reach them.
- What `.rdata` still has in asm: strings no object defines (0x419a: the animation names' and the like, most likely
  needing the `.data` tables that point at them defined first), the dump's IAT and the delay-load names (imports.py, #3304), the
  Windows Media Format SDK's GUIDs and `g_wszWM*` strings (85f440-86010c), rpmatfx.c's own section (a real draft) and
  CollisionPlugin.cpp's one EH table.

**Next:** the WMF data needs the Windows Media Format 9 Series SDK's `wmvcore.lib` and headers, which deps/ hasn't.
