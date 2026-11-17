// FAKEMATCH (#3075): placeholder file name. This PC-only unit's real name isn't known: no Android or DWARF unit sits
// between Ped.o and PedAttractor.o, and neither exe has a file-name string. This name sorts between Ped.cpp and
// PedAttractor.cpp both case-sensitively and with case ignored, as the original's does in both exes' link orders.
// No code of this file survives. Its object includes Camera.h and handlingMgr.h, so it works out their constants at
// startup (850dd0-850e70, #383). Its three constants at 86c3d0 and its stores at c09828-c0983c are all it has in .rdata
// and .bss.
#include "../Core/Camera.h"
#include "../Vehicles/handlingMgr.h"
