.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPedGroups12GetPedsGroupEPK4CPed:near
extern _ZN11CEventGroup3AddER6CEventb:near
extern _ZN11CTheScripts31LocalVariablesForCurrentMissionE:byte
extern _ZN14CTaskSequences15ms_taskSequenceE:byte
extern _ZN19CEventScriptCommandC2EiP5CTaskb:near
extern _ZN19CEventScriptCommandD2Ev:near
extern _ZN20CTaskComplexSequence7AddTaskEP5CTask:near
extern _ZN22CPedScriptedTaskRecord16ms_scriptedTasksE:byte
extern _ZN23CScriptedBrainTaskStore7SetTaskEP4CPedP5CTask:near
extern _ZN26CPedScriptedTaskRecordData3SetEP4CPediPK19CEventScriptCommand:near
extern _ZN6CPools11ms_pPedPoolE:byte
extern _ZNK4CPed8IsPlayerEv:near
extern _ZN14CTaskSequences18ms_iActiveSequenceE:byte
extern _eh_handler_465c20:near
extern sub_5f8560:near
extern sub_5f8690:near
extern sub_608440:near
extern sub_6084a0:near
extern sub_608540:near
public _ZN14CRunningScript19GivePedScriptedTaskEiP5CTaski
public loc_465c69
public loc_465c6b
public loc_465c91
public loc_465ca3
public loc_465cc6
public loc_465cc8
public loc_465cfe
public loc_465d4c
public loc_465db4
public loc_465e04
public loc_465e29
public loc_465e42
.text segment byte public use32 'CODE'
_ZN14CRunningScript19GivePedScriptedTaskEiP5CTaski:
mov eax, dword ptr fs:[0]
push -1
push offset _eh_handler_465c20
push eax
mov eax, dword ptr [esp + 010h]
mov dword ptr fs:[0], esp
sub esp, 018h
cmp eax, -1
push ebx
push esi
push edi
mov ebx, ecx
je near ptr loc_465e29
mov ecx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
mov edx, dword ptr [ecx + 4]
mov esi, eax
sar esi, 8
cmp byte ptr [esi + edx*1], al
jne short loc_465c69
mov eax, dword ptr [ecx]
imul esi, esi, 07C4h
add esi, eax
jmp short loc_465c6b
loc_465c69:
xor esi, esi
loc_465c6b:
push esi
call near ptr _ZN10CPedGroups12GetPedsGroupEPK4CPed
mov cl, byte ptr [ebx + 0C9h]
mov edi, eax
add esp, 4
xor eax, eax
cmp cl, 5
je short loc_465c91
cmp cl, 2
je short loc_465c91
test cl, cl
je short loc_465c91
cmp cl, 3
jne short loc_465cc8
loc_465c91:
mov al, byte ptr [ebx + 0DCh]
test al, al
mov eax, offset _ZN11CTheScripts31LocalVariablesForCurrentMissionE
jne short loc_465ca3
lea eax, [ebx + 03Ch]
loc_465ca3:
mov edx, dword ptr [eax]
mov ebx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
push ebp
mov ebp, dword ptr [ebx + 4]
mov eax, edx
sar eax, 8
cmp byte ptr [eax + ebp*1], dl
pop ebp
jne short loc_465cc6
mov edx, dword ptr [ebx]
imul eax, eax, 07C4h
add eax, edx
jmp short loc_465cc8
loc_465cc6:
xor eax, eax
loc_465cc8:
test dword ptr [esi + 0474h], 0800000h
je short loc_465cfe
cmp eax, esi
je short loc_465cfe
mov ecx, dword ptr [esp + 038h]
test ecx, ecx
je near ptr loc_465e42
mov eax, dword ptr [ecx]
push 1
call dword ptr [eax]
pop edi
pop esi
pop ebx
mov ecx, dword ptr [esp + 018h]
mov dword ptr fs:[0], ecx
add esp, 024h
ret 0Ch
loc_465cfe:
test eax, eax
je short loc_465d4c
cmp cl, 5
jne short loc_465d4c
mov edi, dword ptr [esp + 038h]
push edi
push esi
call near ptr _ZN23CScriptedBrainTaskStore7SetTaskEP4CPedP5CTask
add esp, 8
test eax, eax
je near ptr loc_465e42
call near ptr sub_608540
mov ecx, dword ptr [esp + 03Ch]
push edi
push ecx
lea ecx, [eax + eax*4]
push esi
lea ecx, [ecx*4 + _ZN22CPedScriptedTaskRecord16ms_scriptedTasksE]
call near ptr sub_608440
pop edi
pop esi
pop ebx
mov ecx, dword ptr [esp + 018h]
mov dword ptr fs:[0], ecx
add esp, 024h
ret 0Ch
loc_465d4c:
test edi, edi
je short loc_465db4
mov ecx, esi
call near ptr _ZNK4CPed8IsPlayerEv
test al, al
jne short loc_465db4
mov ebx, dword ptr [esp + 038h]
push ebx
add edi, 030h
push esi
mov ecx, edi
call near ptr sub_5f8560
push esi
mov ecx, edi
call near ptr sub_5f8690
mov edi, eax
call near ptr sub_608540
mov edx, dword ptr [esp + 03Ch]
push edi
push edx
lea ecx, [eax + eax*4]
push esi
lea ecx, [ecx*4 + _ZN22CPedScriptedTaskRecord16ms_scriptedTasksE]
call near ptr sub_6084a0
test ebx, ebx
je near ptr loc_465e42
mov eax, dword ptr [ebx]
push 1
mov ecx, ebx
call dword ptr [eax]
pop edi
pop esi
pop ebx
mov ecx, dword ptr [esp + 018h]
mov dword ptr fs:[0], ecx
add esp, 024h
ret 0Ch
loc_465db4:
mov ecx, dword ptr [esp + 038h]
push 0
push ecx
push 3
lea ecx, [esp + 018h]
call near ptr _ZN19CEventScriptCommandC2EiP5CTaskb
mov eax, dword ptr [esi + 047Ch]
push 0
lea edx, [esp + 010h]
push edx
lea ecx, [eax + 068h]
mov dword ptr [esp + 034h], 0
call near ptr _ZN11CEventGroup3AddER6CEventb
mov edi, eax
test edi, edi
je short loc_465e04
call near ptr sub_608540
mov ecx, dword ptr [esp + 03Ch]
push edi
push ecx
lea ecx, [eax + eax*4]
push esi
lea ecx, [ecx*4 + _ZN22CPedScriptedTaskRecord16ms_scriptedTasksE]
call near ptr _ZN26CPedScriptedTaskRecordData3SetEP4CPediPK19CEventScriptCommand
loc_465e04:
lea ecx, [esp + 0Ch]
mov dword ptr [esp + 02Ch], 0FFFFFFFFh
call near ptr _ZN19CEventScriptCommandD2Ev
pop edi
pop esi
pop ebx
mov ecx, dword ptr [esp + 018h]
mov dword ptr fs:[0], ecx
add esp, 024h
ret 0Ch
loc_465e29:
mov ecx, dword ptr ds:[_ZN14CTaskSequences18ms_iActiveSequenceE]
mov edx, dword ptr [esp + 038h]
shl ecx, 6
push edx
add ecx, offset _ZN14CTaskSequences15ms_taskSequenceE
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
loc_465e42:
mov ecx, dword ptr [esp + 024h]
pop edi
pop esi
pop ebx
mov dword ptr fs:[0], ecx
add esp, 024h
ret 0Ch
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
