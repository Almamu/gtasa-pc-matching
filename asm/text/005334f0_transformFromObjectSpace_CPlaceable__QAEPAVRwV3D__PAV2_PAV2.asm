.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z14TransformPointR5RwV3dRK16CSimpleTransformRKS_:near
extern _ZmlRK7CMatrixRK7CVector:near
public _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_
public loc_53353f
.text segment byte public use32 'CODE'
_ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_:
mov eax, dword ptr [ecx + 014h]
sub esp, 018h
test eax, eax
je short loc_53353f
mov ecx, dword ptr [esp + 020h]
mov edx, dword ptr [ecx]
db 089h,054h,024h,00h ; mov dword ptr [esp], edx
mov edx, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 4], edx
db 08Dh,054h,024h,00h ; lea edx, [esp]
push edx
push eax
lea eax, [esp + 014h]
push eax
mov dword ptr [esp + 014h], ecx
call near ptr _ZmlRK7CMatrixRK7CVector
mov edx, dword ptr [eax]
mov ecx, dword ptr [esp + 028h]
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
add esp, 0Ch
add esp, 018h
ret 8
loc_53353f:
mov edx, dword ptr [esp + 020h]
mov eax, dword ptr [esp + 01Ch]
push edx
add ecx, 4
push ecx
push eax
call near ptr _Z14TransformPointR5RwV3dRK16CSimpleTransformRKS_
add esp, 0Ch
add esp, 018h
ret 8
db 090h,090h,090h,090h,090h
.text ends
end
