# A chunk's placeholders can be another file's functions, already written

Family: tools

**Symptom:** `sub_` placeholders listed under one unit in `config/functions.csv`, with nothing in the asm calling them,
that are short getters and setters of a class from a neighbouring file. boat.cpp's `sub_6F2C00` group (6f2c00 to 6f2d30)
is cargen.h's `CSpecialPlateHandler::IsEmpty`, `CCarGenerator::GetRot`/`SetRot`/`GetX`...`SetZ`, and cargen.cpp's
`CSpecialPlateHandler::Init` and `Find`, which were in `src/Game/Vehicles/cargen.cpp` already and matched there.

**Try:** match the field offsets and constants against the neighbouring files' headers, then
`python3 tools/try-func.py src/<that file>` to list what it compiles: in-class inline functions a matching function uses
are listed and can be accepted from that file. The ones only drafts use (here `SetX`/`SetY`/`SetZ`, used by `Setup`'s
draft) and unused ones (`SetRot`) aren't emitted, and stay in asm.
