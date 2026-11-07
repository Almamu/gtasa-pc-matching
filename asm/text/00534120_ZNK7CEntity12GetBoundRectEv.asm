.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_:near
extern CRect__includePoint:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
public _ZNK7CEntity12GetBoundRectEv
.text segment byte public use32 'CODE'
_ZNK7CEntity12GetBoundRectEv:
sub esp, 034h
push esi
mov esi, ecx
movsx eax, word ptr [esi + 022h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [ecx + 014h]
mov edx, dword ptr [eax]
mov dword ptr [esp + 010h], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 014h], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [esp + 018h], eax
mov ecx, dword ptr [ecx + 014h]
add ecx, 0Ch
mov edx, dword ptr [ecx]
mov dword ptr [esp + 01Ch], edx
mov eax, dword ptr [ecx + 4]
mov dword ptr [esp + 020h], eax
mov ecx, dword ptr [ecx + 8]
lea edx, [esp + 010h]
push edx
lea eax, [esp + 8]
mov dword ptr [esp + 028h], ecx
push eax
mov ecx, esi
mov dword ptr [esp + 030h], 049742400h
mov dword ptr [esp + 03Ch], 049742400h
mov dword ptr [esp + 038h], 0C9742400h
mov dword ptr [esp + 034h], 0C9742400h
call near ptr _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_
mov ecx, dword ptr [esp + 8]
mov edx, dword ptr [esp + 4]
push ecx
push edx
lea ecx, [esp + 030h]
call near ptr CRect__includePoint
lea eax, [esp + 01Ch]
push eax
lea ecx, [esp + 8]
push ecx
mov ecx, esi
call near ptr _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_
mov edx, dword ptr [esp + 8]
mov eax, dword ptr [esp + 4]
push edx
push eax
lea ecx, [esp + 030h]
call near ptr CRect__includePoint
fld dword ptr [esp + 010h]
mov ecx, dword ptr [esp + 01Ch]
fstp dword ptr [esp + 01Ch]
lea edx, [esp + 010h]
push edx
lea eax, [esp + 8]
mov dword ptr [esp + 014h], ecx
push eax
mov ecx, esi
call near ptr _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_
mov ecx, dword ptr [esp + 8]
mov edx, dword ptr [esp + 4]
push ecx
push edx
lea ecx, [esp + 030h]
call near ptr CRect__includePoint
lea eax, [esp + 01Ch]
push eax
lea ecx, [esp + 8]
push ecx
mov ecx, esi
call near ptr _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_
mov edx, dword ptr [esp + 8]
mov eax, dword ptr [esp + 4]
push edx
push eax
lea ecx, [esp + 030h]
call near ptr CRect__includePoint
mov eax, dword ptr [esp + 03Ch]
mov edx, dword ptr [esp + 028h]
mov ecx, eax
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 02Ch]
mov dword ptr [ecx + 4], edx
mov edx, dword ptr [esp + 030h]
mov dword ptr [ecx + 8], edx
mov edx, dword ptr [esp + 034h]
mov dword ptr [ecx + 0Ch], edx
pop esi
add esp, 034h
ret 4
db 090h,090h,090h,090h,090h,090h
.text ends
end
