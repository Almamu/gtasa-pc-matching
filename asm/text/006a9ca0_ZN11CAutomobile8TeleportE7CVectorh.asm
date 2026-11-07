.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPlaceable14SetOrientationEfff:near
extern _ZN6CWorld3AddEP7CEntity:near
extern _ZN6CWorld6RemoveEP7CEntity:near
public _ZN11CAutomobile8TeleportE7CVectorh
public loc_6a9cd0
public loc_6a9ce5
public loc_6a9cfa
.text segment byte public use32 'CODE'
_ZN11CAutomobile8TeleportE7CVectorh:
push esi
mov esi, ecx
push esi
call near ptr _ZN6CWorld6RemoveEP7CEntity
mov eax, dword ptr [esi + 014h]
add esp, 4
test eax, eax
je short loc_6a9cd0
mov ecx, dword ptr [esp + 8]
mov dword ptr [eax + 030h], ecx
mov edx, dword ptr [esi + 014h]
mov eax, dword ptr [esp + 0Ch]
mov dword ptr [edx + 034h], eax
mov ecx, dword ptr [esi + 014h]
mov edx, dword ptr [esp + 010h]
mov dword ptr [ecx + 038h], edx
jmp short loc_6a9ce5
loc_6a9cd0:
mov eax, dword ptr [esp + 8]
mov ecx, dword ptr [esp + 0Ch]
mov edx, dword ptr [esp + 010h]
mov dword ptr [esi + 4], eax
mov dword ptr [esi + 8], ecx
mov dword ptr [esi + 0Ch], edx
loc_6a9ce5:
mov al, byte ptr [esp + 014h]
test al, al
je short loc_6a9cfa
push 0
push 0
push 0
mov ecx, esi
call near ptr _ZN10CPlaceable14SetOrientationEfff
loc_6a9cfa:
mov dword ptr [esp + 8], 0
mov ecx, dword ptr [esp + 8]
lea eax, [esi + 044h]
mov dword ptr [eax], ecx
mov dword ptr [esp + 0Ch], 0
mov edx, dword ptr [esp + 0Ch]
mov dword ptr [eax + 4], edx
mov dword ptr [esp + 010h], 0
mov ecx, dword ptr [esp + 010h]
mov dword ptr [eax + 8], ecx
mov dword ptr [esp + 8], 0
mov eax, dword ptr [esp + 8]
lea edx, [esi + 050h]
mov dword ptr [edx], eax
mov dword ptr [esp + 0Ch], 0
mov ecx, dword ptr [esp + 0Ch]
mov dword ptr [edx + 4], ecx
mov dword ptr [esp + 010h], 0
mov eax, dword ptr [esp + 010h]
mov dword ptr [edx + 8], eax
mov edx, dword ptr [esi]
mov ecx, esi
call dword ptr [edx + 010Ch]
push esi
call near ptr _ZN6CWorld3AddEP7CEntity
add esp, 4
pop esi
ret 010h
db 090h
.text ends
end
