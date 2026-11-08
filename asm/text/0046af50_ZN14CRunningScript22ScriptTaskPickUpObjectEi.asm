.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern CTaskSimpleAffectSecondaryBehaviour__ctor:near
extern ScriptParams:byte
extern _ZN12CTaskManager16SetTaskSecondaryEP5CTaski:near
extern _ZN14CRunningScript17CollectParametersEs:near
extern _ZN14CRunningScript23ReadTextLabelFromScriptEPch:near
extern _ZN14CTaskSequences15ms_taskSequenceE:byte
extern _ZN20CTaskComplexSequence7AddTaskEP5CTask:near
extern _ZN21CTaskSimpleHoldEntityC2EP7CEntityPK7CVectorhh11AnimationId12AssocGroupIdb:near
extern _ZN21CTaskSimpleHoldEntityC2EP7CEntityPK7CVectorhhPKcS6_i:near
extern _ZN22CPedScriptedTaskRecord16ms_scriptedTasksE:byte
extern _ZN5CTasknwEj:near
extern _ZN6CPools11ms_pPedPoolE:byte
extern _ZN6CPools14ms_pObjectPoolE:byte
extern _ZN14CTaskSequences18ms_iActiveSequenceE:byte
extern _eh_handler_46af50:near
extern aNull_0:byte
extern sub_6083e0:near
extern sub_608540:near
extern unk_a43c7c:byte
extern unk_a43c80:byte
extern unk_a43c84:byte
extern unk_a43c88:byte
extern unk_a43c8c:byte
extern unk_a43c90:byte
public _ZN14CRunningScript22ScriptTaskPickUpObjectEi
public loc_46afa7
public loc_46afaf
public loc_46b032
public loc_46b034
public loc_46b050
public loc_46b097
public loc_46b0cb
public loc_46b0cd
public loc_46b0ff
public loc_46b101
public loc_46b11d
public loc_46b11f
public loc_46b13e
public loc_46b170
public loc_46b172
public loc_46b18b
.text segment byte public use32 'CODE'
_ZN14CRunningScript22ScriptTaskPickUpObjectEi:
push -1
push offset _eh_handler_46af50
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
sub esp, 054h
push ebx
push ebp
push esi
push edi
push 7
mov ebp, ecx
call near ptr _ZN14CRunningScript17CollectParametersEs
mov eax, dword ptr ds:[ScriptParams]
mov ecx, dword ptr ds:[unk_a43c7c]
mov edx, dword ptr ds:[_ZN6CPools14ms_pObjectPoolE]
mov esi, dword ptr [edx + 4]
mov dword ptr [esp + 01Ch], eax
mov eax, ecx
sar eax, 8
cmp byte ptr [esi + eax*1], cl
jne short loc_46afa7
mov ecx, dword ptr [edx]
imul eax, eax, 019Ch
add eax, ecx
mov dword ptr [esp + 010h], eax
jmp short loc_46afaf
loc_46afa7:
mov dword ptr [esp + 010h], 0
loc_46afaf:
mov ecx, dword ptr ds:[unk_a43c80]
mov eax, dword ptr ds:[unk_a43c88]
mov edx, dword ptr ds:[unk_a43c84]
mov dword ptr [esp + 024h], ecx
mov dword ptr [esp + 030h], ecx
mov cl, byte ptr ds:[unk_a43c8c]
mov dword ptr [esp + 02Ch], eax
mov dword ptr [esp + 038h], eax
mov dword ptr [esp + 028h], edx
mov dword ptr [esp + 034h], edx
mov dl, byte ptr ds:[unk_a43c90]
push 018h
lea eax, [esp + 050h]
mov byte ptr [esp + 01Ch], cl
push eax
mov ecx, ebp
mov byte ptr [esp + 01Ch], dl
call near ptr _ZN14CRunningScript23ReadTextLabelFromScriptEPch
push 010h
lea ecx, [esp + 040h]
push ecx
mov ecx, ebp
call near ptr _ZN14CRunningScript23ReadTextLabelFromScriptEPch
xor bl, bl
mov edi, offset aNull_0
lea esi, [esp + 04Ch]
mov ecx, 5
xor edx, edx
repe cmpsb
je short loc_46b032
mov edi, offset aNull_0
lea esi, [esp + 03Ch]
mov ecx, 5
xor eax, eax
repe cmpsb
jne short loc_46b034
loc_46b032:
mov bl, 1
loc_46b034:
push 1
mov ecx, ebp
call near ptr _ZN14CRunningScript17CollectParametersEs
mov eax, dword ptr ds:[ScriptParams]
test eax, eax
mov esi, 010h
jne short loc_46b050
mov esi, 018h
loc_46b050:
push 03Ch
call near ptr _ZN5CTasknwEj
add esp, 4
test bl, bl
mov dword ptr [esp + 020h], eax
je short loc_46b097
test eax, eax
mov dword ptr [esp + 06Ch], 0
je short loc_46b0cb
mov ecx, dword ptr [esp + 014h]
mov edx, dword ptr [esp + 018h]
db 068h,00h,00h,00h,00h ; push 0
push 0
push 0BFh
push ecx
push edx
mov edx, dword ptr [esp + 024h]
lea ecx, [esp + 044h]
push ecx
push edx
mov ecx, eax
call near ptr _ZN21CTaskSimpleHoldEntityC2EP7CEntityPK7CVectorhhPKcS6_i
jmp short loc_46b0cd
loc_46b097:
test eax, eax
mov dword ptr [esp + 06Ch], 1
je short loc_46b0cb
push esi
lea ecx, [esp + 040h]
push ecx
mov ecx, dword ptr [esp + 01Ch]
lea edx, [esp + 054h]
push edx
mov edx, dword ptr [esp + 024h]
push ecx
push edx
mov edx, dword ptr [esp + 024h]
lea ecx, [esp + 044h]
push ecx
push edx
mov ecx, eax
call near ptr _ZN21CTaskSimpleHoldEntityC2EP7CEntityPK7CVectorhh11AnimationId12AssocGroupIdb
jmp short loc_46b0cd
loc_46b0cb:
xor eax, eax
loc_46b0cd:
mov ecx, dword ptr [esp + 01Ch]
or esi, 0FFFFFFFFh
cmp ecx, esi
mov dword ptr [esp + 06Ch], esi
mov edi, eax
je short loc_46b13e
mov edx, dword ptr ds:[_ZN6CPools11ms_pPedPoolE]
mov esi, dword ptr [edx + 4]
mov eax, ecx
sar eax, 8
cmp byte ptr [esi + eax*1], cl
jne short loc_46b0ff
mov ecx, dword ptr [edx]
imul eax, eax, 07C4h
add eax, ecx
mov esi, eax
jmp short loc_46b101
loc_46b0ff:
xor esi, esi
loc_46b101:
mov ecx, dword ptr [esi + 047Ch]
mov ebx, dword ptr [esp + 074h]
add ecx, 4
cmp ebx, 070Ah
jne short loc_46b11d
db 068h,04h,00h,00h,00h ; push 4
jmp short loc_46b11f
loc_46b11d:
push 0
loc_46b11f:
push edi
call near ptr _ZN12CTaskManager16SetTaskSecondaryEP5CTaski
call near ptr sub_608540
push edi
push ebx
lea ecx, [eax + eax*4]
push esi
lea ecx, [ecx*4 + _ZN22CPedScriptedTaskRecord16ms_scriptedTasksE]
call near ptr sub_6083e0
jmp short loc_46b18b
loc_46b13e:
cmp dword ptr [esp + 074h], 070Ah
jne short loc_46b18b
push 014h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 074h], eax
test eax, eax
mov dword ptr [esp + 06Ch], 2
je short loc_46b170
push edi
push 4
push 1
mov ecx, eax
call near ptr CTaskSimpleAffectSecondaryBehaviour__ctor
jmp short loc_46b172
loc_46b170:
xor eax, eax
loc_46b172:
mov ecx, dword ptr ds:[_ZN14CTaskSequences18ms_iActiveSequenceE]
shl ecx, 6
push eax
add ecx, offset _ZN14CTaskSequences15ms_taskSequenceE
mov dword ptr [esp + 070h], esi
call near ptr _ZN20CTaskComplexSequence7AddTaskEP5CTask
loc_46b18b:
mov ecx, dword ptr [esp + 064h]
pop edi
pop esi
pop ebp
pop ebx
mov dword ptr fs:[0], ecx
add esp, 060h
ret 4
.text ends
end
