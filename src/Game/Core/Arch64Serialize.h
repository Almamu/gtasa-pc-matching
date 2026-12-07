// The ports' save-game structures (sa_modern#4421, GTA_PORT only; no matching build reads this header): what PC writes whole to a
// save, with each pointer stored as a 32-bit value, so that a port reads and writes PC's 32-bit format whatever its
// pointers' size and saves move between the PC exe and the ports (the user's decision on sa_modern#4421). Android's arm64 build
// does the same (its Arch64Serialize.h, the DWARF's); these are PC's layouts, whose sizes are checked below against
// what PC's own code writes (CPed::Save's 0x18c, the others' sizeof on cl 13).
#pragma once

