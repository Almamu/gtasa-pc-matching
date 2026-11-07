.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_:near
extern _ZN10CModelInfo16ms_modelInfoPtrsE:byte
public _sub_5343F0
public loc_5344a3
.text segment byte public use32 'CODE'
_sub_5343F0:
sub esp, 018h
push esi
mov esi, ecx
movsx eax, word ptr [esi + 022h]
mov ecx, dword ptr [eax*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov edx, dword ptr [ecx + 014h]
push edi
add edx, 018h
push edx
lea eax, [esp + 0Ch]
push eax
mov ecx, esi
call near ptr _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_
mov edi, dword ptr [esp + 024h]
movsx ecx, word ptr [edi + 022h]
mov edx, dword ptr [ecx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
mov eax, dword ptr [edx + 014h]
add eax, 018h
push eax
lea ecx, [esp + 018h]
push ecx
mov ecx, edi
call near ptr _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_
movsx edx, word ptr [edi + 022h]
mov eax, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
movsx edx, word ptr [esi + 022h]
mov ecx, dword ptr [eax + 014h]
mov eax, dword ptr [edx*4 + _ZN10CModelInfo16ms_modelInfoPtrsE]
pop edi
fld dword ptr [ecx + 024h]
mov ecx, dword ptr [eax + 014h]
fadd dword ptr [ecx + 024h]
pop esi
db 0D9h,044h,024h,00h ; fld dword ptr [esp]
fsub dword ptr [esp + 0Ch]
fld dword ptr [esp + 4]
fsub dword ptr [esp + 010h]
fld dword ptr [esp + 8]
fsub dword ptr [esp + 014h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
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
jne short loc_5344a3
mov eax, 1
add esp, 018h
ret 4
loc_5344a3:
xor eax, eax
add esp, 018h
ret 4
db 090h,090h,090h,090h,090h
.text ends
end
