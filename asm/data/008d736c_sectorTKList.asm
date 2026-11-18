.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _sectorTKList
public _Id
public _D3D9Transform
public unk_8d7394
public unk_8d7398
public unk_8d73a0
public unk_8d73a4
public unk_8d73a8
public unk_8d73b0
public unk_8d73b4
public unk_8d73b8
public unk_8d73c0
public unk_8d73c4
public unk_8d73c8
public _D3D9InverseTransform
public unk_8d73dc
public unk_8d73ec
public unk_8d73fc
public unk_8d740c
public _D3D9InverseNormalizedTransform
public unk_8d741c
public unk_8d742c
public unk_8d743c
public unk_8d744c
public _D3D9NormalizedTransform
public unk_8d745c
public unk_8d746c
public unk_8d747c
public unk_8d748c
_DATA segment byte public use32 'DATA'
_sectorTKList:
db 088h,00h,00h,00h,088h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
db 00h,00h,00h,00h,00h,00h,00h,00h
_Id:
db 09h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
_D3D9Transform:
db 00h,00h,080h,03Fh
unk_8d7394:
db 00h,00h,00h,00h
unk_8d7398:
db 00h,00h,00h,00h,00h,00h,00h,00h
unk_8d73a0:
db 00h,00h,00h,00h
unk_8d73a4:
db 00h,00h,080h,03Fh
unk_8d73a8:
db 00h,00h,00h,00h,00h,00h,00h,00h
unk_8d73b0:
db 00h,00h,00h,00h
unk_8d73b4:
db 00h,00h,00h,00h
unk_8d73b8:
db 00h,00h,080h,03Fh,00h,00h,00h,00h
unk_8d73c0:
db 00h,00h,00h,00h
unk_8d73c4:
db 00h,00h,00h,00h
unk_8d73c8:
db 00h,00h,00h,00h,00h,00h,080h,03Fh
_D3D9InverseTransform:
db 00h,00h,080h,03Fh,00h,00h,00h,00h,00h,00h,00h,00h
unk_8d73dc:
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,080h,03Fh,00h,00h,00h,00h
unk_8d73ec:
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,080h,03Fh
unk_8d73fc:
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
unk_8d740c:
db 00h,00h,080h,03Fh
_D3D9InverseNormalizedTransform:
db 00h,00h,080h,03Fh,00h,00h,00h,00h,00h,00h,00h,00h
unk_8d741c:
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,080h,03Fh,00h,00h,00h,00h
unk_8d742c:
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,080h,03Fh
unk_8d743c:
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
unk_8d744c:
db 00h,00h,080h,03Fh
_D3D9NormalizedTransform:
db 00h,00h,080h,03Fh,00h,00h,00h,00h,00h,00h,00h,00h
unk_8d745c:
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,080h,03Fh,00h,00h,00h,00h
unk_8d746c:
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,080h,03Fh
unk_8d747c:
db 00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h,00h
unk_8d748c:
db 00h,00h,080h,03Fh
_DATA ends
end
