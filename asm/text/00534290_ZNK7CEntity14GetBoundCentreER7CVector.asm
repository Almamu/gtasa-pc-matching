.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
public _ZNK7CEntity14GetBoundCentreER7CVector
.text segment byte public use32 'CODE'
_ZNK7CEntity14GetBoundCentreER7CVector:
movsx eax, word ptr [ecx + 022h]
mov edx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [edx + 014h]
mov edx, dword ptr [esp + 4]
add eax, 018h
push eax
push edx
call near ptr _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_
ret 4
db 090h
.text ends
end
