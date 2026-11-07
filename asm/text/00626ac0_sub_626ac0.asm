.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskSimpleFightCtrl@@QAE@PAVCEntity@@II@Z:near
extern ??0CTaskSimplePause@@QAE@H@Z:near
extern ??1CTaskSimpleStandStill@@UAE@XZ:near
extern _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed:near
extern CTaskComplexMoveSeekEntity__ctor:near
extern CTaskSimpleShakeFist__ctor:near
extern _ZN20CTaskComplexSequence7AddTaskEP5CTask:near
extern _ZN20CTaskComplexSequenceC2Ev:near
extern _ZN21CTaskSimpleStandStillC2Eibbf:near
extern _ZN35CTaskComplexTurnToFaceEntityOrCoordC2EP7CEntityff:near
extern _ZN5CTasknwEj:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _eh_handler_626ac0:near
extern unk_859e30:byte
extern unk_859e34:byte
extern unk_85bacc:byte
extern unk_86fc7c:byte
extern unk_86fc80:byte
public sub_626ac0
public loc_626b38
public loc_626b3a
public loc_626b73
public loc_626b75
public loc_626bc4
public loc_626be8
public loc_626c35
public loc_626c7c
public loc_626cb6
public loc_626d18
public loc_626d2d
public loc_626d42
.text segment byte public use32 'CODE'
sub_626ac0:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_626ac0
push eax
mov eax, dword ptr [esp + 010h]
mov dword ptr fs:[0], esp
sub esp, 020h
cmp eax, 038Bh
push ebx
push esi
mov esi, ecx
jg near ptr loc_626d18
je near ptr loc_626cb6
sub eax, 0CAh
je near ptr loc_626c35
dec eax
je near ptr loc_626be8
sub eax, 029h
jne near ptr loc_626d2d
push edi
or ebx, 0FFFFFFFFh
push 040h
mov dword ptr [esi + 034h], ebx
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 03Ch], eax
test eax, eax
mov dword ptr [esp + 034h], 4
je short loc_626b38
mov ecx, eax
call near ptr _ZN20CTaskComplexSequenceC2Ev
mov edi, eax
jmp short loc_626b3a
loc_626b38:
xor edi, edi
loc_626b3a:
push 028h
mov dword ptr [esp + 038h], ebx
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 03Ch], eax
test eax, eax
mov dword ptr [esp + 034h], 5
je short loc_626b73
mov ecx, dword ptr ds:[unk_86fc80]
mov edx, dword ptr ds:[unk_86fc7c]
push ecx
mov ecx, dword ptr [esi + 0Ch]
push edx
push ecx
mov ecx, eax
call near ptr _ZN35CTaskComplexTurnToFaceEntityOrCoordC2EP7CEntityff
jmp short loc_626b75
loc_626b73:
xor eax, eax
loc_626b75:
push eax
mov ecx, edi
mov dword ptr [esp + 038h], ebx
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
push 010h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 03Ch], eax
test eax, eax
mov dword ptr [esp + 034h], 6
je short loc_626bc4
mov ecx, eax
call near ptr CTaskSimpleShakeFist__ctor
push eax
mov ecx, edi
mov dword ptr [esp + 038h], ebx
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
mov eax, edi
pop edi
pop esi
pop ebx
mov ecx, dword ptr [esp + 020h]
mov dword ptr fs:[0], ecx
add esp, 02Ch
ret 8
loc_626bc4:
xor eax, eax
push eax
mov ecx, edi
mov dword ptr [esp + 038h], ebx
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
mov eax, edi
pop edi
pop esi
pop ebx
mov ecx, dword ptr [esp + 020h]
mov dword ptr fs:[0], ecx
add esp, 02Ch
ret 8
loc_626be8:
push 020h
mov dword ptr [esi + 034h], 0FFFFFFFFh
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 038h], eax
test eax, eax
mov dword ptr [esp + 030h], 7
je near ptr loc_626d2d
push 041000000h
push 0
push 0
push 07D0h
mov ecx, eax
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
pop esi
pop ebx
mov ecx, dword ptr [esp + 020h]
mov dword ptr fs:[0], ecx
add esp, 02Ch
ret 8
loc_626c35:
push 041000000h
push 0
push 0
push 0
lea ecx, [esp + 018h]
call near ptr _ZN21CTaskSimpleStandStillC2Eibbf
mov edx, dword ptr [esp + 03Ch]
push edx
lea ecx, [esp + 0Ch]
mov dword ptr [esp + 034h], 1
call near ptr _ZN21CTaskSimpleStandStill9ProcessPedEP4CPed
or ebx, 0FFFFFFFFh
lea ecx, [esp + 8]
mov dword ptr [esp + 030h], ebx
call near ptr ??1CTaskSimpleStandStill@@UAE@XZ
cmp dword ptr [esi + 034h], ebx
jne short loc_626c7c
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 034h], eax
loc_626c7c:
push 018h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 038h], eax
test eax, eax
mov dword ptr [esp + 030h], 2
je near ptr loc_626d2d
push 064h
mov ecx, eax
call near ptr ??0CTaskSimplePause@@QAE@H@Z
pop esi
pop ebx
mov ecx, dword ptr [esp + 020h]
mov dword ptr fs:[0], ecx
add esp, 02Ch
ret 8
loc_626cb6:
push 04Ch
mov dword ptr [esi + 034h], 0FFFFFFFFh
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 038h], eax
test eax, eax
mov dword ptr [esp + 030h], 3
je short loc_626d2d
mov ecx, dword ptr ds:[unk_859e34]
mov edx, dword ptr ds:[unk_859e30]
push 1
push 1
push ecx
mov ecx, dword ptr ds:[unk_85bacc]
push edx
mov edx, dword ptr [esi + 0Ch]
push ecx
push 03E8h
push 0C350h
push edx
mov ecx, eax
call near ptr CTaskComplexMoveSeekEntity__ctor
pop esi
pop ebx
mov ecx, dword ptr [esp + 020h]
mov dword ptr fs:[0], ecx
add esp, 02Ch
ret 8
loc_626d18:
cmp eax, 03FBh
je short loc_626d42
cmp eax, 0516h
jne short loc_626d2d
mov dword ptr [esi + 034h], 0FFFFFFFFh
loc_626d2d:
pop esi
xor eax, eax
pop ebx
mov ecx, dword ptr [esp + 020h]
mov dword ptr fs:[0], ecx
add esp, 02Ch
ret 8
loc_626d42:
push 024h
mov dword ptr [esi + 034h], 0FFFFFFFFh
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 038h], eax
test eax, eax
mov dword ptr [esp + 030h], 0
je short loc_626d2d
mov ecx, dword ptr [esi + 020h]
mov edx, dword ptr [esi + 024h]
push ecx
mov ecx, dword ptr [esi + 0Ch]
push edx
push ecx
mov ecx, eax
call near ptr ??0CTaskSimpleFightCtrl@@QAE@PAVCEntity@@II@Z
mov ecx, dword ptr [esp + 028h]
pop esi
pop ebx
mov dword ptr fs:[0], ecx
add esp, 02Ch
ret 8
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
