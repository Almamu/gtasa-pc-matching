# A dead flag block adds no code but still numbers C2's late temporaries

Folded into docs/decompiling.md#where-the-numbers-come-from on 2026-11-15.

Family: tools

**Symptom:** a draft's last differences are operand orders ranked by C2's late temporaries (`tvN`, rank
`(N mod 1024) * 64`), and you need to know whether a different count of them ahead of the line gives the original's
code, without changing any instruction. Brackets and casts move the count but change code, and unused locals don't
move `tv` numbers at all.

**Try:** a false local flag with statements under it, `bool bDebug = false; if (bDebug) { ... }`, ahead of the line.
The block is folded away (the function's bytes stay the same), but its IL is numbered first, so every later `tv` moves
up. In 436540 `CCarCtrl::UpdateCarOnRails` (logging compiler, commute lines) one dead
`pVehicle->SetMoveSpeed(CVector(0.0f, 0.0f, 0.0f));` moved the wobble's seed from tv1085 to tv1089, a dead bitfield
clear +5, two statements +37 (a pool opened), 8 +75, 30 +289, 95 +962; 1 to 4 statements left the function at its 13
masked instructions, 110 bytes. With 95 after the status test the seed is tv2047 and link2 tv2060, past the wrap, so
DirVec2's sums take the seed first as the original does (13 -> 2 masked). It only moves numbers up, and a block that
size is a measurement, not a form: it says how many temporaries the original's text had ahead of the line (here about
62 fewer than ours, mod 1024).
