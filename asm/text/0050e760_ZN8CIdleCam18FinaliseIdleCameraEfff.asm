.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z11Multiply3x3RK7CVectorRK7CMatrix:near
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN11CHandShaker7ProcessEf:near
extern _ZN7CVector9NormaliseEv:near
extern fZero:byte
extern gHandShaker:byte
extern unk_b6eca8:byte
extern unk_b6ecdc:byte
public _ZN8CIdleCam18FinaliseIdleCameraEfff
public loc_50e95b
public loc_50ea5a
.text segment byte public use32 'CODE'
_ZN8CIdleCam18FinaliseIdleCameraEfff:
sub esp, 024h
fld dword ptr [esp + 028h]
push esi
fcos
mov esi, ecx
mov eax, dword ptr [esi + 098h]
add eax, 0190h
push edi
fld dword ptr [esp + 034h]
fcos
fmul st(0), st(1)
fchs
fstp dword ptr [esp + 014h]
mov ecx, dword ptr [esp + 014h]
fld dword ptr [esp + 034h]
mov dword ptr [eax], ecx
fsin
fmul st(0), st(1)
fchs
fstp dword ptr [esp + 018h]
mov edx, dword ptr [esp + 018h]
mov dword ptr [eax + 4], edx
fstp st(0)
fld dword ptr [esp + 030h]
fsin
fstp dword ptr [esp + 01Ch]
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [eax + 8], ecx
mov ecx, dword ptr [esi + 098h]
add ecx, 0190h
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esi + 098h]
fld dword ptr [eax + 0190h]
lea edx, [esi + 018h]
fadd dword ptr [eax + 019Ch]
fstp dword ptr [esp + 014h]
fld dword ptr [eax + 01A0h]
fadd dword ptr [eax + 0194h]
fstp dword ptr [esp + 018h]
fld dword ptr [eax + 01A4h]
mov ecx, dword ptr [esp + 018h]
fadd dword ptr [eax + 0198h]
mov eax, dword ptr [esp + 014h]
mov dword ptr [edx], eax
mov dword ptr [edx + 4], ecx
fstp dword ptr [esp + 01Ch]
fld dword ptr [esp + 038h]
mov eax, dword ptr [esp + 01Ch]
fmul dword ptr [esi + 088h]
push ecx
mov ecx, offset gHandShaker
mov dword ptr [edx + 8], eax
fstp dword ptr [esp]
call near ptr _ZN11CHandShaker7ProcessEf
fld dword ptr ds:[unk_b6eca8]
mov ecx, dword ptr [esi + 098h]
fmul dword ptr [esi + 088h]
push offset unk_b6ecdc
add ecx, 0190h
push ecx
fmul dword ptr [esp + 040h]
lea edx, [esp + 028h]
push edx
fstp dword ptr [esp + 040h]
call near ptr _Z11Multiply3x3RK7CVectorRK7CMatrix
mov eax, dword ptr [esi + 098h]
fld dword ptr [esp + 040h]
mov ecx, dword ptr [esp + 02Ch]
add eax, 0190h
mov dword ptr [eax], ecx
mov edx, dword ptr [esp + 030h]
mov dword ptr [eax + 4], edx
mov ecx, dword ptr [esp + 034h]
mov dword ptr [eax + 8], ecx
fsin
mov edx, dword ptr [esi + 098h]
add edx, 01B4h
mov dword ptr [esp + 024h], 0
mov ecx, dword ptr [esp + 024h]
fstp dword ptr [esp + 020h]
fld dword ptr [esp + 040h]
mov eax, dword ptr [esp + 020h]
fcos
mov dword ptr [edx], eax
mov dword ptr [edx + 4], ecx
fstp dword ptr [esp + 028h]
mov eax, dword ptr [esp + 028h]
mov dword ptr [edx + 8], eax
mov eax, dword ptr [esi + 098h]
lea ecx, [eax + 01B4h]
push ecx
add eax, 0190h
push eax
lea edx, [esp + 01Ch]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
add esp, 018h
lea ecx, [esp + 8]
call near ptr _ZN7CVector9NormaliseEv
mov eax, dword ptr [esi + 098h]
add eax, 0190h
push eax
lea ecx, [esp + 0Ch]
push ecx
lea edx, [esp + 01Ch]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [esi + 098h]
mov edx, dword ptr [eax]
add ecx, 01B4h
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
mov ecx, dword ptr [esi + 098h]
fld dword ptr [ecx + 0190h]
add esp, 0Ch
fcomp dword ptr ds:[fZero]
mov edi, 038D1B717h
fnstsw ax
test ah, 044h
jp short loc_50e95b
fld dword ptr [ecx + 0194h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_50e95b
mov dword ptr [ecx + 0190h], edi
mov ecx, dword ptr [esi + 098h]
mov dword ptr [ecx + 0194h], edi
loc_50e95b:
mov eax, dword ptr [esi + 098h]
lea edx, [eax + 01B4h]
push edx
add eax, 0190h
push eax
lea eax, [esp + 01Ch]
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 014h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 018h], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 8]
mov dword ptr [esp + 010h], eax
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [esi + 098h]
add ecx, 0190h
push ecx
lea edx, [esp + 0Ch]
push edx
lea eax, [esp + 01Ch]
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov ecx, dword ptr [esi + 098h]
add ecx, 01B4h
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
mov dword ptr [ecx + 8], eax
mov ecx, dword ptr [esi + 098h]
add ecx, 01B4h
mov dword ptr [esp + 020h], 0
mov edx, dword ptr [esp + 020h]
mov dword ptr [ecx], edx
mov dword ptr [esp + 024h], 0
mov eax, dword ptr [esp + 024h]
mov dword ptr [ecx + 4], eax
mov dword ptr [esp + 028h], 03F800000h
mov edx, dword ptr [esp + 028h]
mov dword ptr [ecx + 8], edx
mov ecx, dword ptr [esi + 098h]
add esp, 0Ch
add ecx, 0190h
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [esi + 098h]
fld dword ptr [ecx + 0190h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_50ea5a
fld dword ptr [ecx + 0194h]
fcomp dword ptr ds:[fZero]
fnstsw ax
test ah, 044h
jp short loc_50ea5a
mov dword ptr [ecx + 0190h], edi
mov eax, dword ptr [esi + 098h]
mov dword ptr [eax + 0194h], edi
loc_50ea5a:
mov eax, dword ptr [esi + 098h]
lea ecx, [eax + 01B4h]
push ecx
add eax, 0190h
push eax
lea edx, [esp + 01Ch]
push edx
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [eax]
mov dword ptr [esp + 014h], ecx
mov edx, dword ptr [eax + 4]
mov dword ptr [esp + 018h], edx
mov eax, dword ptr [eax + 8]
add esp, 0Ch
lea ecx, [esp + 8]
mov dword ptr [esp + 010h], eax
call near ptr _ZN7CVector9NormaliseEv
mov ecx, dword ptr [esi + 098h]
add ecx, 0190h
push ecx
lea edx, [esp + 0Ch]
push edx
lea eax, [esp + 01Ch]
push eax
call near ptr _Z12CrossProductRK7CVectorS1_
mov ecx, dword ptr [esi + 098h]
mov edx, dword ptr [eax]
add esp, 0Ch
add ecx, 01B4h
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
pop edi
mov dword ptr [ecx + 8], eax
pop esi
add esp, 024h
ret 0Ch
db 090h,090h,090h,090h,090h,090h
.text ends
end
