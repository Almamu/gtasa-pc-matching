.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN20CPedGeometryAnalyser17ComputeEntityDirsERK7CEntityP7CVector:near
extern _ZN7CVector9NormaliseEv:near
extern fMinusOne:byte
public _ZN20CPedGeometryAnalyser17ComputePedHitSideERK4CPedRK7CVector
public loc_5f1ef5
public loc_5f1ef9
public loc_5f1f2d
public loc_5f1f61
public loc_5f1f8f
.text segment byte public use32 'CODE'
_ZN20CPedGeometryAnalyser17ComputePedHitSideERK4CPedRK7CVector:
sub esp, 03Ch
mov eax, dword ptr [esp + 044h]
fld dword ptr [eax]
db 08Dh,04Ch,024h,00h ; lea ecx, [esp]
fmul dword ptr ds:[fMinusOne]
db 0D9h,05Ch,024h,00h ; fstp dword ptr [esp]
fld dword ptr [eax + 4]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 4]
fld dword ptr [eax + 8]
fmul dword ptr ds:[fMinusOne]
fstp dword ptr [esp + 8]
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [esp + 040h]
lea eax, [esp + 0Ch]
push eax
push ecx
call near ptr _ZN20CPedGeometryAnalyser17ComputeEntityDirsERK7CEntityP7CVector
fld dword ptr ds:[fMinusOne]
fld dword ptr [esp + 01Ch]
add esp, 8
fmul dword ptr [esp + 8]
fld dword ptr [esp + 010h]
fmul dword ptr [esp + 4]
faddp st(1), st(0)
fld dword ptr [esp + 0Ch]
db 0D8h,04Ch,024h,00h ; fmul dword ptr [esp]
faddp st(1), st(0)
fst dword ptr [esp + 044h]
fcomp dword ptr ds:[fMinusOne]
fnstsw ax
test ah, 1
jne short loc_5f1ef5
fstp st(0)
xor ecx, ecx
fld dword ptr [esp + 044h]
jmp short loc_5f1ef9
loc_5f1ef5:
mov ecx, dword ptr [esp + 044h]
loc_5f1ef9:
fld dword ptr [esp + 020h]
fmul dword ptr [esp + 8]
fld dword ptr [esp + 01Ch]
fmul dword ptr [esp + 4]
faddp st(1), st(0)
fld dword ptr [esp + 018h]
db 0D8h,04Ch,024h,00h ; fmul dword ptr [esp]
faddp st(1), st(0)
fst dword ptr [esp + 044h]
fcomp st(1)
fnstsw ax
test ah, 1
jne short loc_5f1f2d
fstp st(0)
mov ecx, 1
fld dword ptr [esp + 044h]
loc_5f1f2d:
fld dword ptr [esp + 02Ch]
fmul dword ptr [esp + 8]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 4]
faddp st(1), st(0)
fld dword ptr [esp + 024h]
db 0D8h,04Ch,024h,00h ; fmul dword ptr [esp]
faddp st(1), st(0)
fst dword ptr [esp + 044h]
fcomp st(1)
fnstsw ax
test ah, 1
jne short loc_5f1f61
fstp st(0)
mov ecx, 2
fld dword ptr [esp + 044h]
loc_5f1f61:
fld dword ptr [esp + 038h]
fmul dword ptr [esp + 8]
fld dword ptr [esp + 034h]
fmul dword ptr [esp + 4]
faddp st(1), st(0)
fld dword ptr [esp + 030h]
db 0D8h,04Ch,024h,00h ; fmul dword ptr [esp]
faddp st(1), st(0)
fcomp st(1)
fnstsw ax
fstp st(0)
test ah, 1
mov eax, 3
je short loc_5f1f8f
mov eax, ecx
loc_5f1f8f:
add esp, 03Ch
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
