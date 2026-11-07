.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
public _ZNK7CEntity13GetIsTouchingERK7CVectorf
public loc_534532
.text segment byte public use32 'CODE'
_ZNK7CEntity13GetIsTouchingERK7CVectorf:
sub esp, 0Ch
push esi
mov esi, ecx
movsx eax, word ptr [esi + 022h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [ecx + 014h]
add edx, 018h
push edx
lea eax, [esp + 8]
push eax
mov ecx, esi
call near ptr _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_
movsx ecx, word ptr [esi + 022h]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [edx + 014h]
pop esi
fld dword ptr [eax + 024h]
mov eax, dword ptr [esp + 010h]
fadd dword ptr [esp + 014h]
db 0D9h,044h,024h,00h ; fld dword ptr [esp]
fsub dword ptr [eax]
fld dword ptr [esp + 4]
fsub dword ptr [eax + 4]
fld dword ptr [esp + 8]
fsub dword ptr [eax + 8]
fld st(0)
fmul st(0), st(1)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(4)
fmul st(0), st(5)
fcompp
fstp st(0)
fstp st(0)
fnstsw ax
fstp st(0)
test ah, 041h
fstp st(0)
jne short loc_534532
mov eax, 1
add esp, 0Ch
ret 8
loc_534532:
xor eax, eax
add esp, 0Ch
ret 8
db 090h,090h,090h,090h,090h,090h
.text ends
end
