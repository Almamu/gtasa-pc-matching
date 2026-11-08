.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN12CTaskComplexC2Ev:near
extern _ZN7CEntity17RegisterReferenceEPPS_:near
extern __vt__CTask_86D918:byte
extern _eh_handler_621190:near
public _ZN30CTaskComplexKillPedOnFootArmedC2EP4CPedjjji
public loc_62122b
.text segment byte public use32 'CODE'
_ZN30CTaskComplexKillPedOnFootArmedC2EP4CPedjjji:
push -1
push offset _eh_handler_621190
mov eax, dword ptr fs:[0]
push eax
mov dword ptr fs:[0], esp
push ecx
push esi
mov esi, ecx
mov dword ptr [esp + 4], esi
call near ptr _ZN12CTaskComplexC2Ev
mov ecx, dword ptr [esp + 018h]
mov dword ptr [esi + 0Ch], ecx
mov ecx, dword ptr [esp + 01Ch]
mov dword ptr [esi + 01Ch], ecx
mov ecx, dword ptr [esp + 020h]
xor eax, eax
lea edx, [esi + 0Ch]
mov dword ptr [esi + 020h], ecx
mov ecx, dword ptr [esp + 024h]
mov dword ptr [esi + 024h], ecx
mov cl, byte ptr [esp + 028h]
mov byte ptr [esi + 030h], cl
mov dword ptr [esi], offset __vt__CTask_86D918
mov dword ptr [esi + 010h], eax
mov dword ptr [esi + 014h], eax
mov dword ptr [esi + 018h], eax
mov dword ptr [esi + 028h], eax
mov dword ptr [esi + 02Ch], eax
mov byte ptr [esi + 032h], al
mov byte ptr [esi + 033h], al
mov byte ptr [esi + 034h], al
mov byte ptr [esi + 035h], al
mov dword ptr [esi + 038h], eax
mov dword ptr [esi + 03Ch], eax
mov ecx, 0C61C3C00h
mov dword ptr [esi + 040h], ecx
mov dword ptr [esi + 044h], eax
mov dword ptr [esi + 048h], eax
mov dword ptr [esi + 04Ch], ecx
mov ecx, dword ptr [edx]
cmp ecx, eax
mov dword ptr [esp + 010h], eax
mov dword ptr [esi + 050h], eax
mov dword ptr [esi + 054h], eax
mov dword ptr [esi + 058h], eax
je short loc_62122b
push edx
call near ptr _ZN7CEntity17RegisterReferenceEPPS_
loc_62122b:
mov ecx, dword ptr [esp + 8]
mov eax, esi
pop esi
mov dword ptr fs:[0], ecx
add esp, 010h
ret 014h
db 090h
.text ends
end
