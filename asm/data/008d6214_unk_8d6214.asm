.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CMemoryMgr4FreeEPv:near
extern _ZN10CMemoryMgr6CallocEjj:near
extern _ZN10CMemoryMgr6MallocEj:near
extern _ZN10CMemoryMgr7ReallocEPvj:near
extern aGrandTheftAuto:byte
public unk_8d6214
public _videoModeNotSelected
public _ForegroundApp
public GcurSelVM
public AppClassName
public _memFuncs
public aUnknownvendr_0
public unk_8d623c
public unk_8d6240
public unk_8d6248
public _atomicTKList
public _clumpTKList
public __rpAtomicFreeListBlockSize
public __rpAtomicFreeListPreallocBlocks
public __rpClumpFreeListBlockSize
public __rpClumpFreeListPreallocBlocks
public _geometryTKList
public unk_8d629c
public _materialTKList
public _defaultSurfaceProperties
public unk_8d62c0
public unk_8d62c4
public __rpMaterialFreeListBlockSize
public __rpMaterialFreeListPreallocBlocks
public _worldTKList
public __rpTieFreeListBlockSize
public __rpTieFreeListPreallocBlocks
public __rpLightTieFreeListBlockSize
public __rpLightTieFreeListPreallocBlocks
public _lightTKList
_DATA segment byte public use32 'DATA'
unk_8d6214:
db 020h,00h,00h,00h
_videoModeNotSelected:
db 01h,00h,00h,00h
_ForegroundApp:
db 01h,00h,00h,00h
GcurSelVM:
db 0FFh,0FFh,0FFh,0FFh
AppClassName:
dd offset aGrandTheftAuto
_memFuncs:
dd offset _ZN10CMemoryMgr6MallocEj
dd offset _ZN10CMemoryMgr4FreeEPv
dd offset _ZN10CMemoryMgr7ReallocEPvj
dd offset _ZN10CMemoryMgr6CallocEjj
aUnknownvendr_0:
db 055h,06Eh,06Bh,06Eh
unk_8d623c:
db 06Fh,077h,06Eh,056h
unk_8d6240:
db 065h,06Eh,064h,072h,00h,00h,00h,00h
unk_8d6248:
db 0FFh,0FFh,0FFh,0FFh
_atomicTKList:
db 070h,00h,00h,00h,070h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
_clumpTKList:
db 02Ch,00h,00h,00h,02Ch,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
__rpAtomicFreeListBlockSize:
db 080h,00h,00h,00h
__rpAtomicFreeListPreallocBlocks:
db 01h,00h,00h,00h
__rpClumpFreeListBlockSize:
db 080h,00h,00h,00h
__rpClumpFreeListPreallocBlocks:
db 01h,00h,00h,00h
_geometryTKList:
db 060h,00h,00h,00h,060h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
unk_8d629c:
db 00h,00h,00h,00h,00h,00h,00h,00h
_materialTKList:
db 01Ch,00h,00h,00h,01Ch,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
_defaultSurfaceProperties:
db 00h,00h,080h,03Fh
unk_8d62c0:
db 00h,00h,080h,03Fh
unk_8d62c4:
db 00h,00h,080h,03Fh
__rpMaterialFreeListBlockSize:
db 00h,01h,00h,00h
__rpMaterialFreeListPreallocBlocks:
db 01h,00h,00h,00h
_worldTKList:
db 070h,00h,00h,00h,070h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
__rpTieFreeListBlockSize:
db 00h,01h,00h,00h
__rpTieFreeListPreallocBlocks:
db 01h,00h,00h,00h
__rpLightTieFreeListBlockSize:
db 020h,00h,00h,00h
__rpLightTieFreeListPreallocBlocks:
db 01h,00h,00h,00h
_lightTKList:
db 040h,00h,00h,00h,040h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
_DATA ends
end
