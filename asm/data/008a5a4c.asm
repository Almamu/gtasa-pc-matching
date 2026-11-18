.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _ZN10CStreaming18ms_memoryAvailableE
public _ZN10CStreaming24desiredNumVehiclesLoadedE
public unk_8a5a88
public _copCarModelByTown
public _copBikeModel
public _copModelByTown
public _copBikerModel
public _ambulanceByTown
public unk_8a5ab8
public unk_8a5abc
public unk_8a5ac0
public _medicModelsByTown
public unk_8a5ac8
public unk_8a5acc
public unk_8a5ad0
public _firetruckModelsByTown
public unk_8a5ad8
public unk_8a5adc
public unk_8a5ae0
public _firemanModelsByTown
public unk_8a5ae8
public unk_8a5aec
public unk_8a5af0
public _taxiDriverModelsByTown
_DATA segment byte public use32 'DATA'
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
_ZN10CStreaming18ms_memoryAvailableE:
db 00h,0A0h,086h,01h
_ZN10CStreaming24desiredNumVehiclesLoadedE:
db 0Ch,00h,00h,00h
unk_8a5a88:
db 01h,00h,00h,00h
_copCarModelByTown:
db 057h,02h,00h,00h,054h,02h,00h,00h,055h,02h,00h,00h,056h,02h,00h,00h
_copBikeModel:
db 0Bh,02h,00h,00h
_copModelByTown:
db 01Bh,01h,00h,00h,018h,01h,00h,00h,019h,01h,00h,00h,01Ah,01h,00h,00h
_copBikerModel:
db 01Ch,01h,00h,00h
_ambulanceByTown:
db 0FFh,0FFh,0FFh,0FFh
unk_8a5ab8:
db 0A0h,01h,00h,00h
unk_8a5abc:
db 0A0h,01h,00h,00h
unk_8a5ac0:
db 0A0h,01h,00h,00h
_medicModelsByTown:
db 0FFh,0FFh,0FFh,0FFh
unk_8a5ac8:
db 012h,01h,00h,00h
unk_8a5acc:
db 014h,01h,00h,00h
unk_8a5ad0:
db 013h,01h,00h,00h
_firetruckModelsByTown:
db 0FFh,0FFh,0FFh,0FFh
unk_8a5ad8:
db 097h,01h,00h,00h
unk_8a5adc:
db 097h,01h,00h,00h
unk_8a5ae0:
db 097h,01h,00h,00h
_firemanModelsByTown:
db 0FFh,0FFh,0FFh,0FFh
unk_8a5ae8:
db 015h,01h,00h,00h
unk_8a5aec:
db 017h,01h,00h,00h
unk_8a5af0:
db 016h,01h,00h,00h
_taxiDriverModelsByTown:
db 06h,01h,00h,00h,05h,01h,00h,00h,0DCh,00h,00h,00h,0EAh,00h,00h,00h
db 0B6h,00h,00h,00h,0CEh,00h,00h,00h,0FFh,0FFh,0FFh,00h
_DATA ends
end
