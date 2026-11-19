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
public AppClassName
public _memFuncs
public aUnknownvendr_0
public unk_8d623c
public unk_8d6240
public unk_8d6248
_DATA segment byte public use32 'DATA'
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
_DATA ends
end
