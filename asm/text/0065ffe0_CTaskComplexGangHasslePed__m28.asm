.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern ??0CTaskComplexHandsignalAnim@@QAE@II@Z:near
extern _ZN10CStreaming12RequestModelEii:near
extern _ZN12CAnimManager14ms_aAnimBlocksE:byte
extern _ZN12CAnimManager15AddAnimBlockRefEi:near
extern _ZN12CAnimManager18RemoveAnimBlockRefEi:near
extern _ZN12CAnimManager22GetAnimationBlockIndexEPKc:near
extern _ZN12CTaskManager16SetTaskSecondaryEP5CTaski:near
extern _ZN18CTaskSimpleRunAnimC2E12AssocGroupId11AnimationIdfb:near
extern _ZN25CTaskComplexKillPedOnFootC2EP4CPedijjji:near
extern _ZN4CPed3SayEtjfhhh:near
extern _ZN5CTasknwEj:near
extern _ZN6CTimer22m_snTimeInMillisecondsE:byte
extern _ZNK12CTaskManager16GetTaskSecondaryEi:near
extern __ftol2:near
extern _eh_handler_65ffe0:near
extern _rand:near
extern aGangs:byte
extern random:near
extern sub_5e0460:near
extern sub_65e7f0:near
extern sub_65e860:near
extern unk_858b14:byte
extern unk_859000:byte
public _ZN18CTaskGangHasslePed14ControlSubTaskEP4CPed
public loc_660014
public loc_660034
public loc_6600a6
public loc_6600bc
public loc_6600c1
public loc_660100
public loc_66010f
public loc_66012c
public loc_66012f
public loc_6601d4
public loc_660203
public loc_660205
public loc_66021e
public loc_660239
public loc_660243
public loc_660250
.text segment byte public use32 'CODE'
_ZN18CTaskGangHasslePed14ControlSubTaskEP4CPed:
push -1
push offset _eh_handler_65ffe0
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push esi
mov esi, ecx
mov eax, dword ptr [esi + 0Ch]
test eax, eax
jne short loc_660014
xor eax, eax
pop esi
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
add esp, 010h
ret 4
loc_660014:
mov al, byte ptr [esi + 028h]
test al, al
push ebp
push edi
je near ptr loc_6600c1
mov al, byte ptr [esi + 029h]
test al, al
je short loc_660034
mov eax, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
mov dword ptr [esi + 020h], eax
mov byte ptr [esi + 029h], 0
loc_660034:
mov ecx, dword ptr [esi + 024h]
mov ebp, dword ptr [esi + 020h]
mov edi, dword ptr ds:[_ZN6CTimer22m_snTimeInMillisecondsE]
add ecx, ebp
cmp edi, ecx
sbb al, al
inc al
test al, al
je short loc_6600c1
mov eax, dword ptr [esi + 010h]
cmp eax, 2
jne short loc_6600bc
mov ecx, dword ptr [esi + 8]
mov edx, dword ptr [ecx]
call dword ptr [edx + 010h]
cmp eax, 03E8h
je short loc_6600c1
push 038h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 018h], 0
je short loc_6600a6
mov ecx, dword ptr [esi + 0Ch]
push 1
push 0
push 0
push 0
push -1
push ecx
mov ecx, eax
call near ptr _ZN25CTaskComplexKillPedOnFootC2EP4CPedijjji
pop edi
pop ebp
pop esi
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
add esp, 010h
ret 4
loc_6600a6:
pop edi
pop ebp
xor eax, eax
pop esi
mov ecx, dword ptr [esp + 4]
mov dword ptr fs:[0], ecx
add esp, 010h
ret 4
loc_6600bc:
cmp eax, 1
jne short loc_6600a6
loc_6600c1:
mov al, byte ptr [esi + 01Ch]
test al, al
jne short loc_66010f
call near ptr sub_65e7f0
test al, al
je short loc_66012f
push offset aGangs
call near ptr _ZN12CAnimManager22GetAnimationBlockIndexEPKc
mov ecx, eax
shl ecx, 5
add ecx, offset _ZN12CAnimManager14ms_aAnimBlocksE
mov dl, byte ptr [ecx + 010h]
add esp, 4
cmp dl, 1
je short loc_660100
add eax, 063E7h
push 8
push eax
call near ptr _ZN10CStreaming12RequestModelEii
jmp short loc_66012c
loc_660100:
push eax
call near ptr _ZN12CAnimManager15AddAnimBlockRefEi
add esp, 4
mov byte ptr [esi + 01Ch], 1
jmp short loc_66012f
loc_66010f:
call near ptr sub_65e7f0
test al, al
jne short loc_66012f
push offset aGangs
call near ptr _ZN12CAnimManager22GetAnimationBlockIndexEPKc
push eax
call near ptr _ZN12CAnimManager18RemoveAnimBlockRefEi
mov byte ptr [esi + 01Ch], 0
loc_66012c:
add esp, 8
loc_66012f:
mov al, byte ptr [esi + 01Ch]
test al, al
mov ebp, dword ptr [esp + 020h]
je near ptr loc_66021e
mov ecx, ebp
call near ptr sub_5e0460
test al, al
jne near ptr loc_66021e
mov eax, dword ptr [ebp + 047Ch]
push 4
lea ecx, [eax + 4]
call near ptr _ZNK12CTaskManager16GetTaskSecondaryEi
test eax, eax
jne near ptr loc_66021e
push 0C8h
push eax
call near ptr random
add esp, 8
cmp eax, 032h
jle short loc_6601d4
cmp eax, 038h
jge short loc_6601d4
push 020h
call near ptr _ZN5CTasknwEj
mov edi, eax
add esp, 4
mov dword ptr [esp + 0Ch], edi
test edi, edi
mov dword ptr [esp + 018h], 1
je short loc_660203
call near ptr _rand
and eax, 0FFFFh
mov dword ptr [esp + 020h], eax
fild dword ptr [esp + 020h]
fmul dword ptr ds:[unk_858b14]
fmul dword ptr ds:[unk_859000]
call near ptr __ftol2
push 0
push 040800000h
add eax, 0117h
push eax
push 034h
mov ecx, edi
call near ptr _ZN18CTaskSimpleRunAnimC2E12AssocGroupId11AnimationIdfb
jmp short loc_660205
loc_6601d4:
cmp eax, 064h
jne short loc_66021e
push 018h
call near ptr _ZN5CTasknwEj
add esp, 4
mov dword ptr [esp + 020h], eax
test eax, eax
mov dword ptr [esp + 018h], 2
je short loc_660203
push 040800000h
push -1
mov ecx, eax
call near ptr ??0CTaskComplexHandsignalAnim@@QAE@II@Z
jmp short loc_660205
loc_660203:
xor eax, eax
loc_660205:
mov ecx, dword ptr [ebp + 047Ch]
push 4
add ecx, 4
push eax
mov dword ptr [esp + 020h], 0FFFFFFFFh
call near ptr _ZN12CTaskManager16SetTaskSecondaryEP5CTaski
loc_66021e:
mov eax, dword ptr [esi + 010h]
test eax, eax
jne short loc_660239
push eax
push eax
push eax
push 03F800000h
push eax
push 056h
mov ecx, ebp
call near ptr _ZN4CPed3SayEtjfhhh
jmp short loc_660250
loc_660239:
cmp eax, 1
je short loc_660243
cmp eax, 2
jne short loc_660250
loc_660243:
mov edx, dword ptr [esi + 0Ch]
push edx
push ebp
call near ptr sub_65e860
add esp, 8
loc_660250:
mov eax, dword ptr [esi + 8]
mov ecx, dword ptr [esp + 010h]
pop edi
pop ebp
pop esi
mov dword ptr fs:[0], ecx
add esp, 010h
ret 4
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
