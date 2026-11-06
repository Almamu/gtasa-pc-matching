.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _Z12CrossProductRK7CVectorS1_:near
extern _ZN11CWaterLevel31CalculateWavesOnlyForCoordinateEiiffPf:near
extern _ZN7CVector9NormaliseEv:near
extern __ftol2:near
extern _floor:near
extern fOne:byte
extern unk_858b8c:byte
public _ZN11CWaterLevel15AddWaveToResultEffPfffP7CVector
public loc_6e8369
public loc_6e845b
public loc_6e84b5
public loc_6e852e
.text segment byte public use32 'CODE'
_ZN11CWaterLevel15AddWaveToResultEffPfffP7CVector:
sub esp, 038h
fld dword ptr [esp + 03Ch]
push ebx
fmul dword ptr ds:[unk_858b8c]
push ebp
push esi
push edi
sub esp, 8
fst dword ptr [esp + 028h]
fstp qword ptr [esp]
mov dword ptr [esp + 018h], 0
mov dword ptr [esp + 020h], 0
mov dword ptr [esp + 01Ch], 0
call near ptr _floor
fsubr dword ptr [esp + 028h]
fstp dword ptr [esp + 024h]
fld dword ptr [esp + 058h]
fmul dword ptr ds:[unk_858b8c]
fst dword ptr [esp + 058h]
fstp qword ptr [esp]
call near ptr _floor
fsubr dword ptr [esp + 058h]
fstp dword ptr [esp + 054h]
fld dword ptr [esp + 028h]
fstp qword ptr [esp]
call near ptr _floor
db 0DCh,0C0h ; fadd st(0), st(0)
call near ptr __ftol2
fld dword ptr [esp + 058h]
fstp qword ptr [esp]
mov esi, eax
call near ptr _floor
db 0DCh,0C0h ; fadd st(0), st(0)
add esp, 8
call near ptr __ftol2
fld dword ptr [esp + 04Ch]
fadd dword ptr [esp + 01Ch]
mov ebx, dword ptr [esp + 060h]
test ebx, ebx
mov edi, eax
fcomp dword ptr ds:[fOne]
fnstsw ax
je near ptr loc_6e845b
test ah, 5
jp near ptr loc_6e8369
mov ebp, dword ptr [esp + 05Ch]
mov ecx, dword ptr [esp + 058h]
lea eax, [esp + 010h]
push eax
push ebp
push ecx
push edi
push esi
call near ptr _ZN11CWaterLevel31CalculateWavesOnlyForCoordinateEiiffPf
mov eax, dword ptr [esp + 06Ch]
lea edx, [esp + 02Ch]
push edx
push ebp
push eax
lea ecx, [esi + 2]
push edi
push ecx
call near ptr _ZN11CWaterLevel31CalculateWavesOnlyForCoordinateEiiffPf
mov eax, dword ptr [esp + 080h]
lea edx, [esp + 03Ch]
push edx
push ebp
push eax
add edi, 2
push edi
push esi
call near ptr _ZN11CWaterLevel31CalculateWavesOnlyForCoordinateEiiffPf
fld dword ptr [esp + 050h]
fsub dword ptr [esp + 04Ch]
mov eax, dword ptr [esp + 090h]
fld dword ptr [esp + 054h]
lea ecx, [esp + 060h]
fsub dword ptr [esp + 04Ch]
push ecx
fld dword ptr [esp + 05Ch]
lea edx, [esp + 070h]
push edx
fmul st(0), st(1)
mov dword ptr [esp + 068h], 0
fld st(2)
mov dword ptr [esp + 06Ch], 040000000h
fmul dword ptr [esp + 090h]
mov dword ptr [esp + 074h], 040000000h
mov dword ptr [esp + 078h], 0
faddp st(1), st(0)
fadd dword ptr [eax]
fadd dword ptr [esp + 054h]
fstp dword ptr [eax]
lea eax, [esp + 080h]
fxch st(1)
push eax
fstp dword ptr [esp + 074h]
fstp dword ptr [esp + 080h]
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov ecx, ebx
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
add esp, 048h
mov dword ptr [ecx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
pop edi
pop esi
pop ebp
pop ebx
add esp, 038h
ret
loc_6e8369:
mov edx, dword ptr [esp + 05Ch]
lea ecx, [esp + 010h]
push ecx
mov ecx, dword ptr [esp + 05Ch]
push edx
push ecx
lea ebp, [edi + 2]
lea eax, [esi + 2]
push ebp
push eax
mov dword ptr [esp + 064h], eax
call near ptr _ZN11CWaterLevel31CalculateWavesOnlyForCoordinateEiiffPf
mov eax, dword ptr [esp + 070h]
mov ecx, dword ptr [esp + 06Ch]
lea edx, [esp + 02Ch]
push edx
push eax
push ecx
push ebp
push esi
call near ptr _ZN11CWaterLevel31CalculateWavesOnlyForCoordinateEiiffPf
mov eax, dword ptr [esp + 084h]
mov ecx, dword ptr [esp + 080h]
lea edx, [esp + 03Ch]
push edx
mov edx, dword ptr [esp + 07Ch]
push eax
push ecx
push edi
push edx
call near ptr _ZN11CWaterLevel31CalculateWavesOnlyForCoordinateEiiffPf
fld dword ptr [esp + 050h]
fsub dword ptr [esp + 04Ch]
mov eax, dword ptr [esp + 090h]
fld dword ptr [esp + 054h]
lea ecx, [esp + 060h]
fsub dword ptr [esp + 04Ch]
lea edx, [esp + 078h]
fld dword ptr ds:[fOne]
mov dword ptr [esp + 06Ch], 0
fsub dword ptr [esp + 058h]
mov dword ptr [esp + 070h], 0C0000000h
mov dword ptr [esp + 060h], 0C0000000h
mov dword ptr [esp + 064h], 0
fmul st(0), st(1)
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 088h]
fmul st(0), st(3)
faddp st(1), st(0)
fadd dword ptr [eax]
fadd dword ptr [esp + 04Ch]
fstp dword ptr [eax]
lea eax, [esp + 06Ch]
push eax
fxch st(1)
fstp dword ptr [esp + 078h]
push ecx
push edx
fstp dword ptr [esp + 074h]
call near ptr _Z12CrossProductRK7CVectorS1_
mov edx, dword ptr [eax]
mov ecx, ebx
mov dword ptr [ecx], edx
mov edx, dword ptr [eax + 4]
mov dword ptr [ecx + 4], edx
mov eax, dword ptr [eax + 8]
add esp, 048h
mov dword ptr [ecx + 8], eax
call near ptr _ZN7CVector9NormaliseEv
pop edi
pop esi
pop ebp
pop ebx
add esp, 038h
ret
loc_6e845b:
test ah, 5
jp short loc_6e84b5
mov ebx, dword ptr [esp + 05Ch]
mov ebp, dword ptr [esp + 058h]
lea ecx, [esp + 010h]
push ecx
push ebx
push ebp
push edi
push esi
call near ptr _ZN11CWaterLevel31CalculateWavesOnlyForCoordinateEiiffPf
lea edx, [esp + 02Ch]
push edx
push ebx
push ebp
lea eax, [esi + 2]
push edi
push eax
call near ptr _ZN11CWaterLevel31CalculateWavesOnlyForCoordinateEiiffPf
lea ecx, [esp + 03Ch]
push ecx
push ebx
push ebp
add edi, 2
push edi
push esi
call near ptr _ZN11CWaterLevel31CalculateWavesOnlyForCoordinateEiiffPf
fld dword ptr [esp + 050h]
fsub dword ptr [esp + 04Ch]
fmul dword ptr [esp + 088h]
fld dword ptr [esp + 054h]
fsub dword ptr [esp + 04Ch]
fmul dword ptr [esp + 058h]
jmp short loc_6e852e
loc_6e84b5:
mov eax, dword ptr [esp + 05Ch]
mov ecx, dword ptr [esp + 058h]
lea edx, [esp + 010h]
push edx
push eax
push ecx
lea ebx, [edi + 2]
lea ebp, [esi + 2]
push ebx
push ebp
call near ptr _ZN11CWaterLevel31CalculateWavesOnlyForCoordinateEiiffPf
mov eax, dword ptr [esp + 070h]
mov ecx, dword ptr [esp + 06Ch]
lea edx, [esp + 02Ch]
push edx
push eax
push ecx
push ebx
push esi
call near ptr _ZN11CWaterLevel31CalculateWavesOnlyForCoordinateEiiffPf
mov eax, dword ptr [esp + 084h]
mov ecx, dword ptr [esp + 080h]
lea edx, [esp + 03Ch]
push edx
push eax
push ecx
push edi
push ebp
call near ptr _ZN11CWaterLevel31CalculateWavesOnlyForCoordinateEiiffPf
fld dword ptr [esp + 050h]
fsub dword ptr [esp + 04Ch]
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 088h]
fmulp st(1), st(0)
fld dword ptr [esp + 054h]
fsub dword ptr [esp + 04Ch]
fld dword ptr ds:[fOne]
fsub dword ptr [esp + 058h]
fmulp st(1), st(0)
loc_6e852e:
mov eax, dword ptr [esp + 090h]
faddp st(1), st(0)
add esp, 03Ch
pop edi
fadd dword ptr [eax]
pop esi
pop ebp
pop ebx
db 0D8h,044h,024h,00h ; fadd dword ptr [esp]
fstp dword ptr [eax]
add esp, 038h
ret
db 090h,090h,090h,090h,090h,090h
.text ends
end
