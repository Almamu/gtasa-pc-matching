.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
public _ZNK7CEntity14GetBoundCentreEv
.text segment byte public use32 'CODE'
_ZNK7CEntity14GetBoundCentreEv:
movsx eax, word ptr [ecx + 022h]
mov edx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [edx + 014h]
sub esp, 0Ch
add eax, 018h
push eax
lea edx, [esp + 4]
push edx
call near ptr _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_
mov eax, dword ptr [esp + 010h]
db 08Bh,054h,024h,00h ; mov edx, dword ptr [esp]
mov ecx, eax
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 4]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 8]
mov dword ptr [ecx + 8], edx
add esp, 0Ch
ret 4
db 090h
.text ends
end
