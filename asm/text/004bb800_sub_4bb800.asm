.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskComplexCarDriveMissionFleeScene@@QAE@PAVCVehicle@@@Z:near
extern ??0CTaskComplexUseClosestFreeScriptedAttractor@@QAE@XZ:near
extern ??0CTaskComplexUseClosestFreeScriptedAttractorRun@@QAE@XZ:near
extern ??0CTaskComplexUseClosestFreeScriptedAttractorSprint@@QAE@XZ:near
extern CTaskComplexLeaveCarAndFlee__ctor:near
extern CTaskComplexLeaveCarAndWander__ctor:near
extern CTaskComplexSmartFleeEntity__ctor:near
extern CTaskComplexSmartFleePoint__ctor:near
extern _ZN21CTaskComplexArrestPedC2EP4CPed:near
extern _Z13FindPlayerPedi:near
extern _ZN20CTaskComplexLeaveCarC2EP8CVehicleiibb:near
extern _ZN25CTaskComplexKillPedOnFootC2EP4CPedijjji:near
extern _ZN5CTasknwEj:near
extern _eh_handler_4bb800:near
extern unk_86f674:byte
extern unk_86f678:byte
extern unk_c18cec:byte
extern unk_c18cf0:byte
public sub_4bb800
public loc_4bb882
public loc_4bb8ae
public loc_4bb8d8
public loc_4bb92e
public loc_4bb931
public loc_4bb94d
public loc_4bb998
public loc_4bb9e1
public loc_4bba5e
public loc_4bba94
public loc_4bba97
public loc_4bbab0
public loc_4bbadc
public loc_4bbb16
public loc_4bbb22
public loc_4bbb3c
public loc_4bbb6c
public loc_4bbb6e
public loc_4bbb71
.text segment byte public use32 'CODE'
sub_4bb800:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_4bb800
push eax
mov eax, dword ptr [esp + 010h]
mov dword ptr fs:[0], esp
movsx eax, word ptr [eax + 0Eh]
cmp eax, 02C3h
push esi
push edi
mov edi, ecx
jg near ptr loc_4bb9e1
je near ptr loc_4bb998
cmp eax, 0106h
jg near ptr loc_4bb8d8
je short loc_4bb8ae
sub eax, 0C8h
je near ptr loc_4bbb22
sub eax, 03Ah
je short loc_4bb882
sub eax, 3
jne near ptr loc_4bbb71
push 010h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 010h], 8
je near ptr loc_4bbb6c
mov ecx, eax
call near ptr ??0CTaskComplexUseClosestFreeScriptedAttractorRun@@QAE@XZ
jmp near ptr loc_4bbb6e
loc_4bb882:
push 010h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 010h], 7
je near ptr loc_4bbb6c
push 0
mov ecx, eax
call near ptr ??0CTaskComplexUseClosestFreeScriptedAttractor@@QAE@XZ
jmp near ptr loc_4bbb6e
loc_4bb8ae:
push 010h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 010h], 9
je near ptr loc_4bbb6c
mov ecx, eax
call near ptr ??0CTaskComplexUseClosestFreeScriptedAttractorSprint@@QAE@XZ
jmp near ptr loc_4bbb6e
loc_4bb8d8:
sub eax, 02C0h
je short loc_4bb94d
sub eax, 2
jne near ptr loc_4bbb71
mov ecx, dword ptr [edi]
mov eax, dword ptr [ecx + 058Ch]
test eax, eax
je near ptr loc_4bbb71
push 028h
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 018h], esi
test esi, esi
mov dword ptr [esp + 010h], 4
je near ptr loc_4bbb6c
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 014h]
add esp, 4
test ecx, ecx
je short loc_4bb92e
lea eax, [ecx + 030h]
jmp short loc_4bb931
loc_4bb92e:
add eax, 4
loc_4bb931:
mov edx, dword ptr [edi]
push 0
push 0
push 0
push eax
mov eax, dword ptr [edx + 058Ch]
push eax
mov ecx, esi
call near ptr CTaskComplexLeaveCarAndFlee__ctor
jmp near ptr loc_4bbb6e
loc_4bb94d:
mov ecx, dword ptr [edi]
mov eax, dword ptr [ecx + 058Ch]
test eax, eax
je near ptr loc_4bbb71
push 034h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 010h], 3
je near ptr loc_4bbb6c
mov edx, dword ptr [edi]
mov ecx, dword ptr [edx + 058Ch]
push 0
push 1
push 0
push 0
push ecx
mov ecx, eax
call near ptr _ZN20CTaskComplexLeaveCarC2EP8CVehicleiibb
jmp near ptr loc_4bbb6e
loc_4bb998:
mov edx, dword ptr [edi]
mov eax, dword ptr [edx + 058Ch]
test eax, eax
je near ptr loc_4bbb71
push 01Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 010h], 5
je near ptr loc_4bbb6c
mov ecx, dword ptr [edi]
mov edx, dword ptr [ecx + 058Ch]
push 1
push 0
push 0
push edx
mov ecx, eax
call near ptr CTaskComplexLeaveCarAndWander__ctor
jmp near ptr loc_4bbb6e
loc_4bb9e1:
cmp eax, 03E8h
jg near ptr loc_4bbb16
je near ptr loc_4bbadc
sub eax, 02D6h
je near ptr loc_4bbab0
sub eax, 0B8h
je short loc_4bba5e
dec eax
jne near ptr loc_4bbb71
push 040h
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 018h], esi
test esi, esi
mov dword ptr [esp + 010h], 1
je near ptr loc_4bbb6c
mov eax, dword ptr ds:[unk_c18cf0]
mov ecx, dword ptr ds:[unk_86f678]
mov edx, dword ptr ds:[unk_86f674]
push eax
mov eax, dword ptr ds:[unk_c18cec]
push ecx
push edx
push eax
push 0
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
push eax
mov ecx, esi
call near ptr CTaskComplexSmartFleeEntity__ctor
jmp near ptr loc_4bbb6e
loc_4bba5e:
push 044h
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 018h], esi
test esi, esi
mov dword ptr [esp + 010h], 2
je near ptr loc_4bbb6c
push -1
call near ptr _Z13FindPlayerPedi
mov ecx, dword ptr [eax + 014h]
add esp, 4
test ecx, ecx
je short loc_4bba94
lea eax, [ecx + 030h]
jmp short loc_4bba97
loc_4bba94:
add eax, 4
loc_4bba97:
push 0186A0h
push 0447A0000h
push 0
push eax
mov ecx, esi
call near ptr CTaskComplexSmartFleePoint__ctor
jmp near ptr loc_4bbb6e
loc_4bbab0:
push 02Ch
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 018h], eax
test eax, eax
mov dword ptr [esp + 010h], 0Ah
je near ptr loc_4bbb6c
push 0
mov ecx, eax
call near ptr ??0CTaskComplexCarDriveMissionFleeScene@@QAE@PAVCVehicle@@@Z
jmp near ptr loc_4bbb6e
loc_4bbadc:
push 038h
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 018h], esi
test esi, esi
mov dword ptr [esp + 010h], 0
je short loc_4bbb6c
push 1
push 0
push 0
push 0
push -1
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
push eax
mov ecx, esi
call near ptr _ZN25CTaskComplexKillPedOnFootC2EP4CPedijjji
jmp short loc_4bbb6e
loc_4bbb16:
sub eax, 044Dh
je short loc_4bbb3c
sub eax, 4
jne short loc_4bbb71
loc_4bbb22:
mov dword ptr [edi + 024h], 0
mov ecx, dword ptr [esp + 8]
mov dword ptr fs:[0], ecx
pop edi
pop esi
add esp, 0Ch
ret 0Ch
loc_4bbb3c:
push 024h
call near ptr _ZN5CTasknwEj
mov esi, eax
add esp, 4
mov dword ptr [esp + 018h], esi
test esi, esi
mov dword ptr [esp + 010h], 6
je short loc_4bbb6c
push -1
call near ptr _Z13FindPlayerPedi
add esp, 4
push eax
mov ecx, esi
call near ptr _ZN21CTaskComplexArrestPedC2EP4CPed
jmp short loc_4bbb6e
loc_4bbb6c:
xor eax, eax
loc_4bbb6e:
mov dword ptr [edi + 024h], eax
loc_4bbb71:
mov ecx, dword ptr [esp + 8]
pop edi
mov dword ptr fs:[0], ecx
pop esi
add esp, 0Ch
ret 0Ch
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
