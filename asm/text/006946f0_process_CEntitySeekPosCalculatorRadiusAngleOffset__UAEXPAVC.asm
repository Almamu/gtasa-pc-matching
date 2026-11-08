.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN8CGeneral16LimitRadianAngleEf:near
extern _ZN8CGeneral27GetRadianAngleBetweenPointsEffff:near
extern fZero:byte
extern sub_5f5d80:near
public _ZNK41CEntitySeekPosCalculatorRadiusAngleOffset20ComputeEntitySeekPosERK4CPedRK7CEntityR7CVector
public loc_694715
public loc_694731
public loc_694799
public loc_69479c
.text segment byte public use32 'CODE'
_ZNK41CEntitySeekPosCalculatorRadiusAngleOffset20ComputeEntitySeekPosERK4CPedRK7CEntityR7CVector:
sub esp, 018h
push esi
mov esi, dword ptr [esp + 024h]
mov eax, dword ptr [esi + 014h]
test eax, eax
push edi
mov edi, ecx
je short loc_694715
add eax, 010h
mov edx, eax
mov ecx, dword ptr [edx]
mov eax, dword ptr [edx + 4]
mov edx, dword ptr [edx + 8]
mov dword ptr [esp + 010h], edx
jmp short loc_694731
loc_694715:
fld dword ptr [esi + 010h]
fsin
fchs
fstp dword ptr [esp + 8]
mov ecx, dword ptr [esp + 8]
fld dword ptr [esi + 010h]
fcos
fstp dword ptr [esp + 0Ch]
mov eax, dword ptr [esp + 0Ch]
loc_694731:
push 0
push 0
push eax
push ecx
call near ptr _ZN8CGeneral27GetRadianAngleBetweenPointsEffff
fstp dword ptr [esp + 038h]
mov eax, dword ptr [esp + 038h]
push eax
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fadd dword ptr [edi + 8]
fstp dword ptr [esp + 03Ch]
mov ecx, dword ptr [esp + 03Ch]
push ecx
call near ptr _ZN8CGeneral16LimitRadianAngleEf
fld st(0)
fsin
mov edx, dword ptr [edi + 4]
mov eax, dword ptr [esi + 014h]
mov dword ptr [esp + 040h], edx
add esp, 018h
test eax, eax
fchs
fxch st(1)
fcos
fstp dword ptr [esp + 0Ch]
fmul dword ptr [esp + 028h]
fld dword ptr [esp + 028h]
fmul dword ptr [esp + 0Ch]
fld dword ptr [esp + 028h]
fmul dword ptr ds:[fZero]
fstp dword ptr [esp + 010h]
je short loc_694799
add eax, 030h
jmp short loc_69479c
loc_694799:
lea eax, [esi + 4]
loc_69479c:
mov edx, dword ptr [esp + 024h]
fxch st(1)
fadd dword ptr [eax]
lea ecx, [esp + 014h]
fstp dword ptr [esp + 014h]
fadd dword ptr [eax + 4]
fstp dword ptr [esp + 018h]
fld dword ptr [esp + 010h]
fadd dword ptr [eax + 8]
mov eax, dword ptr [esp + 02Ch]
push eax
push ecx
push edx
fstp dword ptr [esp + 028h]
call near ptr sub_5f5d80
add esp, 0Ch
pop edi
pop esi
add esp, 018h
ret 0Ch
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
