.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPedGroups8AddGroupEv:near
extern _ZN10CPedGroups9ms_groupsE:byte
extern _ZN10CPlayerPed15SetInitialStateEb:near
extern _ZN12CAnimManager22GetAnimationBlockIndexEPKc:near
extern _ZN14CPlayerPedData12AllocateDataEv:near
extern _ZN19CPedGroupMembership9SetLeaderEP4CPed:near
extern _ZN21CPedGroupIntelligence27SetDefaultTaskAllocatorTypeEi:near
extern _ZN23CAEPedSpeechAudioEntity10InitialiseEP7CEntity:near
extern _ZN4CPed11SetPedStateE9ePedState:near
extern _ZN4CPed13SetModelIndexEj:near
extern _ZN4CPedC2Ej:near
extern _ZN6CStats23GetFatAndMuscleModifierE17eStatModAbilities:near
extern _ZN7CEntity19CleanUpOldReferenceEPPS_:near
extern _ZN9CPedGroup7ProcessEv:near
extern _ZTV10CPlayerPed:byte
extern _eh_handler_60d5b0:near
extern aPlayidles:byte
extern unk_b7cd9c:byte
extern unk_c09928:byte
extern unk_c09950:byte
extern unk_c09bf0:byte
extern unk_c0bc10:byte
public _ZN10CPlayerPedC2Eib
public loc_60d62a
public loc_60d6ef
.text segment byte public use32 'CODE'
_ZN10CPlayerPedC2Eib:
push -1
push offset _eh_handler_60d5b0
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push ebx
push esi
push edi
mov esi, ecx
push 0
mov dword ptr [esp + 010h], esi
call near ptr _ZN4CPedC2Ej
mov ecx, dword ptr [esp + 020h]
imul ecx, ecx, 0190h
lea ecx, [ecx + unk_b7cd9c]
mov dword ptr [esp + 018h], 0
mov dword ptr [esi], offset _ZTV10CPlayerPed
mov dword ptr [esi + 0480h], ecx
call near ptr _ZN14CPlayerPedData12AllocateDataEv
push 0
mov ecx, esi
call near ptr _ZN4CPed13SetModelIndexEj
mov ebx, dword ptr [esp + 024h]
push ebx
mov ecx, esi
call near ptr _ZN10CPlayerPed15SetInitialStateEb
mov ecx, dword ptr [esi + 071Ch]
test ecx, ecx
lea edi, [esi + 071Ch]
je short loc_60d62a
push edi
call near ptr _ZN7CEntity19CleanUpOldReferenceEPPS_
loc_60d62a:
push 1
mov ecx, esi
mov dword ptr [edi], 0
call near ptr _ZN4CPed11SetPedStateE9ePedState
push offset aPlayidles
call near ptr _ZN12CAnimManager22GetAnimationBlockIndexEPKc
add esp, 4
test bl, bl
mov dword ptr ds:[unk_c0bc10], eax
jne near ptr loc_60d6ef
mov edi, dword ptr [esi + 0480h]
call near ptr _ZN10CPedGroups8AddGroupEv
mov dword ptr [edi + 038h], eax
mov eax, dword ptr [esi + 0480h]
mov ecx, dword ptr [eax + 038h]
imul ecx, ecx, 02D4h
push 5
add ecx, offset unk_c09950
call near ptr _ZN21CPedGroupIntelligence27SetDefaultTaskAllocatorTypeEi
mov ecx, dword ptr [esi + 0480h]
mov edx, dword ptr [ecx + 038h]
imul edx, edx, 02D4h
mov byte ptr [edx + unk_c09bf0], 1
mov eax, dword ptr [esi + 0480h]
mov ecx, dword ptr [eax + 038h]
imul ecx, ecx, 02D4h
push esi
add ecx, offset unk_c09928
call near ptr _ZN19CPedGroupMembership9SetLeaderEP4CPed
mov ecx, dword ptr [esi + 0480h]
mov ecx, dword ptr [ecx + 038h]
imul ecx, ecx, 02D4h
add ecx, offset _ZN10CPedGroups9ms_groupsE
call near ptr _ZN9CPedGroup7ProcessEv
mov eax, dword ptr [esi + 0480h]
and dword ptr [eax + 034h], 0FFFFFEFFh
mov eax, dword ptr [esi + 0480h]
and dword ptr [eax + 034h], 0FFFFFDFFh
mov eax, dword ptr [esi + 0480h]
and dword ptr [eax + 034h], 0FFFFFBFFh
loc_60d6ef:
push 9
call near ptr _ZN6CStats23GetFatAndMuscleModifierE17eStatModAbilities
fst dword ptr [esi + 0544h]
add esp, 4
fstp dword ptr [esi + 0540h]
mov al, 0Fh
push esi
lea ecx, [esi + 0294h]
mov byte ptr [esi + 072Dh], al
mov byte ptr [esi + 072Eh], al
mov dword ptr [esi + 079Ch], 0
mov dword ptr [esi + 07A0h], 0
call near ptr _ZN23CAEPedSpeechAudioEntity10InitialiseEP7CEntity
mov eax, dword ptr [esi + 047Ch]
mov ecx, dword ptr [esp + 010h]
mov dword ptr [eax + 0C8h], 041F00000h
mov dword ptr [eax + 0C4h], 2
mov edi, dword ptr [esi + 0478h]
movzx edx, bl
shl edx, 015h
xor edx, edi
mov eax, edi
and edx, 0200000h
xor eax, edx
mov dword ptr [esi + 0478h], eax
pop edi
mov eax, esi
pop esi
pop ebx
mov dword ptr fs:[0], ecx
add esp, 010h
ret 8
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
