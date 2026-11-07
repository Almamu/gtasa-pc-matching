.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_:near
extern _ZN7CEntity11GetColModelEv:near
public UserCallShit_plant
public loc_5dbea0
.text segment byte public use32 'CODE'
UserCallShit_plant:
sub esp, 010h
push edi
mov ecx, ebx
call near ptr _ZN7CEntity11GetColModelEv
mov edi, eax
lea eax, [edi + 018h]
push eax
lea ecx, [esp + 0Ch]
push ecx
mov ecx, ebx
call near ptr _ZNK10CPlaceable23TransformIntoWorldSpaceER5RwV3dRKS0_
fld dword ptr [esi]
fsub dword ptr [esp + 8]
mov edx, dword ptr [edi + 024h]
fld dword ptr [esi + 4]
mov dword ptr [esp + 4], edx
fsub dword ptr [esp + 0Ch]
pop edi
fld dword ptr [esi + 8]
fsub dword ptr [esp + 0Ch]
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
db 0D8h,054h,024h,00h ; fcom dword ptr [esp]
fnstsw ax
test ah, 041h
jne short loc_5dbea0
db 0D8h,064h,024h,00h ; fsub dword ptr [esp]
loc_5dbea0:
fld st(0)
fmulp st(1), st(0)
add esp, 010h
ret
db 090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
