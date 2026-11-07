.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ?transformFromObjectSpace@CPlaceable@@QAEPAVRwV3D@@PAV2@PAV2@@Z:near
extern CPlaceable__GetMatrix:near
extern _Z22GetPedAttractorManagerv:near
extern _ZN7CMatrix8SetScaleEf:near
extern _ZN7CMatrixD2Ev:near
extern _ZN7CMatrixaSERKS_:near
extern _ZN8CWeather4RainE:byte
extern _eh_handler_5fffd0:near
extern fZero:byte
extern _ZN18CScripted2dEffects8ms_radiiE:byte
extern sub_5ea220:near
extern sub_5ebb00:near
extern sub_6f9f60:near
extern unk_858cc4:byte
public sub_5fffd0
public loc_600000
public loc_600024
public loc_60002d
public loc_600045
public loc_60005b
public loc_60006b
public loc_60006e
public loc_6000e7
public loc_6000e9
public loc_600120
public loc_60012e
public loc_600157
public loc_600168
public loc_600169
.text segment byte public use32 'CODE'
sub_5fffd0:
mov eax, dword ptr fs:[0]
fld dword ptr ds:[_ZN8CWeather4RainE]
fcomp dword ptr ds:[unk_858cc4]
push -1
push offset _eh_handler_5fffd0
push eax
mov dword ptr fs:[0], esp
sub esp, 054h
fnstsw ax
push ebp
test ah, 1
push esi
push edi
mov edi, dword ptr [esp + 070h]
loc_600000:
movzx esi, byte ptr [edi + 034h]
mov ebp, ecx
jne short loc_600024
cmp esi, 4
je short loc_60002d
fld dword ptr ds:[_ZN8CWeather4RainE]
fcomp dword ptr ds:[unk_858cc4]
fnstsw ax
test ah, 1
je near ptr loc_600169
loc_600024:
cmp esi, 4
je near ptr loc_600169
loc_60002d:
push ebx
mov ebx, dword ptr [esp + 078h]
test ebx, ebx
je short loc_600045
push edi
lea eax, [esp + 014h]
push eax
mov ecx, ebx
call near ptr ?transformFromObjectSpace@CPlaceable@@QAEPAVRwV3D@@PAV2@PAV2@@Z
jmp short loc_60005b
loc_600045:
mov ecx, edi
mov edx, dword ptr [ecx]
mov eax, dword ptr [ecx + 4]
mov ecx, dword ptr [ecx + 8]
mov dword ptr [esp + 010h], edx
mov dword ptr [esp + 014h], eax
mov dword ptr [esp + 018h], ecx
loc_60005b:
mov ecx, dword ptr [esp + 07Ch]
mov eax, dword ptr [ecx + 014h]
test eax, eax
je short loc_60006b
add eax, 030h
jmp short loc_60006e
loc_60006b:
lea eax, [ecx + 4]
loc_60006e:
fld dword ptr [eax]
fsub dword ptr [esp + 010h]
fld dword ptr [eax + 4]
fsub dword ptr [esp + 014h]
fld dword ptr [eax + 8]
fsub dword ptr [esp + 018h]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fst dword ptr [esp + 074h]
fstp st(3)
fstp st(0)
fstp st(0)
fcomp dword ptr [ebp + esi*4 + 068h]
fnstsw ax
test ah, 5
jp near ptr loc_600168
cmp byte ptr [edi + 034h], 7
jne short loc_6000e9
push edi
call near ptr sub_6f9f60
fld dword ptr [eax*4 + _ZN18CScripted2dEffects8ms_radiiE]
fcom dword ptr ds:[fZero]
add esp, 4
fnstsw ax
test ah, 5
jnp short loc_6000e7
fld st(0)
fmul st(0), st(1)
fld dword ptr [esp + 074h]
fcompp
fnstsw ax
fstp st(0)
test ah, 5
jp near ptr loc_600168
jmp short loc_6000e9
loc_6000e7:
fstp st(0)
loc_6000e9:
push ebx
push edi
call near ptr _Z22GetPedAttractorManagerv
mov ecx, eax
call near ptr sub_5ebb00
test al, al
je short loc_600168
xor eax, eax
mov dword ptr [esp + 05Ch], eax
mov dword ptr [esp + 060h], eax
cmp ebx, eax
mov dword ptr [esp + 06Ch], eax
je short loc_600120
mov ecx, ebx
call near ptr CPlaceable__GetMatrix
push eax
lea ecx, [esp + 020h]
call near ptr _ZN7CMatrixaSERKS_
jmp short loc_60012e
loc_600120:
push 03F800000h
lea ecx, [esp + 020h]
call near ptr _ZN7CMatrix8SetScaleEf
loc_60012e:
mov edx, dword ptr [esp + 07Ch]
push edx
push 0
lea eax, [esp + 024h]
push eax
push edi
call near ptr sub_5ea220
add esp, 010h
test al, al
je short loc_600157
fld dword ptr [esp + 074h]
mov dword ptr [ebp + esi*4 + 018h], ebx
fstp dword ptr [ebp + esi*4 + 068h]
mov dword ptr [ebp + esi*4 + 040h], edi
loc_600157:
lea ecx, [esp + 01Ch]
mov dword ptr [esp + 06Ch], 0FFFFFFFFh
call near ptr _ZN7CMatrixD2Ev
loc_600168:
pop ebx
loc_600169:
mov ecx, dword ptr [esp + 060h]
pop edi
pop esi
pop ebp
mov dword ptr fs:[0], ecx
add esp, 060h
ret 0Ch
db 090h,090h,090h
.text ends
end
