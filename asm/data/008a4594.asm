.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CLodTimeModelInfo_init2:near
extern atomicModels_init:near
extern clumpModels_init:near
extern damageAtomicModels_init:near
extern lodAtomicModels_init:near
extern modelinfo_cpp:near
extern pedModels_init:near
extern sub_84bbd0:near
extern timeModels_init:near
extern vehicleModels_int:near
_DATA segment byte public use32 'DATA'
dd offset sub_84bbd0
dd offset atomicModels_init
dd offset damageAtomicModels_init
dd offset lodAtomicModels_init
dd offset timeModels_init
dd offset CLodTimeModelInfo_init2
dd offset modelinfo_cpp
dd offset clumpModels_init
dd offset vehicleModels_int
dd offset pedModels_init
_DATA ends
end
