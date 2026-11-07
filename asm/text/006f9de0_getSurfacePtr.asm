.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN17CPlantSurfPropMgr16m_SurfPropPtrTabE:byte
public _ZN17CPlantSurfPropMgr17GetSurfPropertiesEt
public loc_6f9df6
.text segment byte public use32 'CODE'
_ZN17CPlantSurfPropMgr17GetSurfPropertiesEt:
mov ax, word ptr [esp + 4]
cmp ax, 0B2h
jae short loc_6f9df6
movzx eax, ax
mov eax, dword ptr [eax*4 + _ZN17CPlantSurfPropMgr16m_SurfPropPtrTabE]
ret
loc_6f9df6:
xor eax, eax
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
