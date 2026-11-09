# Identical case bodies merged although written apart, where the original keeps them with other registers

Family: flow

**Symptom:** a switch comes out shorter than the original by about one case body: the original has two copies of the same
case code (`MISSION_NONE` and `EMERGENCYVEHICLE_STOP`/`STOP_FOREVER`, and the straight-line cases and
`SLOWLY_DRIVE_TOWARDS_PLAYER_1`, in `CCarCtrl::SteerAICarWithPhysics_OnlyMission`, 436a90, #27), each loading its
arguments into a rotated set of registers (`mov ecx/edx/eax, [esp + N]` in one, `mov edx/eax/ecx` in the other), and cl
gives every case of ours that body one copy, written as separate cases or not. Writing `return` for `break`, reordering the
cases, or grouping their labels changed nothing (0x4f bytes short each time). Unlike
`2026-11-07-1804-identical-case-bodies-keep-their-own-epilogues`, separate cases weren't enough here; the rotated registers
say the original's bodies weren't the same to cl.

The jump table did show one grouping Android doesn't have: `GOTOCOORDINATES_STRAIGHTLINE` and `_ACCURATE` share a target,
so they're one case on PC. Mapping the byte index table to the enum's names (a short script over the asm's `dd offset` and
`db` tables) gives each case's labels and their order in the source.
