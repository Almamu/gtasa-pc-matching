# cl puts a chain of ORs in its own order

Family: order

**Symptom:** a value packed from masked fields with `|` has the same instructions as the original's but ORs them in
another order, or folds a constant in at another point (`or ah, 0fh` before the shift in the original, `or eax, 0f000h`
after it from cl). Seen in d3d9convrt's `D3D9ConvR8G8B8A8ToR4G4B4` (`800a40`) and `D3D9ConvR8G8B8A8ToA8R3G3B2`
(`800a10`), #341, whose SDK object (48 build 9044) has the game's bytes.

**Try:** nothing found: four orders and groupings of each expression, the constant first, last or inside the shift,
compiled to the same bytes every time. Both stay drafts. The other converters of the file, with the same shape but no
constant, matched as written.
