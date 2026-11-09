# A bit merged into a raw byte is (b & ~m) | (v & m)

Family: order

**Symptom:** with no class for a packet, a one-bit flag copied into a byte of it comes out with the registers the other way
round: the original has `xor dl, al; and dl, 1; xor al, dl` with the byte kept in `al`, where `b ^= (b ^ v) & 1` (and the
other XOR spellings) give `xor cl, al; and cl, 1; xor cl, al`. Seen in `sub_45c940` (`45c940`, three entity flags into the
ped update packet's byte at `0x31`).

**Try:** `b = (b & ~1) | (v & 1)`, and `(b & ~2) | ((v << 1) & 2)` for the next bit. cl turns it into the same XOR merge as a
bit field's assignment, with the original's registers, and the function matched. `RecordThisFrame`'s camera packet takes
`CSpecialFX::bVideoCam` and `bLiftCam` the same way.
