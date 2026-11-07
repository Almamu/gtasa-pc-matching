.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_:near
extern _ZN7CEntity11GetColModelEv:near
extern fMinusOne:byte
extern fOne:byte
public sub_711160
public loc_7111d2
.text segment byte public use32 'CODE'
sub_711160:
sub esp, 014h
push edi
mov ecx, ebx
call near ptr _ZN7CEntity11GetColModelEv
mov edi, eax
lea eax, [edi + 018h]
push eax
lea ecx, [esp + 010h]
push ecx
mov ecx, ebx
call near ptr _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_
fld dword ptr [esi]
fsub dword ptr [esp + 0Ch]
mov edx, dword ptr [edi + 024h]
fld dword ptr [esi + 4]
mov dword ptr [esp + 8], edx
fsub dword ptr [esp + 010h]
pop edi
fld dword ptr [esi + 8]
fsub dword ptr [esp + 010h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fsqrt
fstp st(3)
fstp st(0)
fstp st(0)
db 0D9h,05Ch,024h,00h ; fstp dword ptr [esp]
fld dword ptr ds:[fOne]
db 0D9h,044h,024h,00h ; fld dword ptr [esp]
fcomp dword ptr [esp + 4]
fnstsw ax
test ah, 5
jp short loc_7111d2
fstp st(0)
fld dword ptr ds:[fMinusOne]
loc_7111d2:
db 0D9h,044h,024h,00h ; fld dword ptr [esp]
fsub dword ptr [esp + 4]
fxch st(1)
fmul st(0), st(1)
fmul st(0), st(1)
fxch st(1)
fstp st(0)
add esp, 014h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
