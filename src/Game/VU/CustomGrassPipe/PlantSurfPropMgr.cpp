// No code of this file is compiled here: CPlantSurfPropMgr's functions are in PC_PlantsMgr_overlay.cpp, which also
// defines its statics, though the original's are this file's: in .bss, m_SurfPropPtrTab (c38070) to
// m_countSurfPropsAllocated (c39ed4) come right after train.cpp's data and right before this file's MIN_HORIZONTAL_ACCEL
// (c39ed8), as a file's plain globals come before its header constants. The original's object still includes
// Camera.h, so it works out that constant at startup (8544d0, #383): its initialiser sits between train.cpp's and
// 2dEffect.cpp's, and its 0.005 at 872510 between train.cpp's strings and 2dEffect.cpp's constants.
#include "../../Core/Camera.h"
