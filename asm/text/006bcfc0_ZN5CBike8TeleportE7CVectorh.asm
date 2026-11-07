.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _ZN10CPlaceable14SetOrientationEfff:near
extern _ZN6CWorld3AddEP7CEntity:near
extern _ZN6CWorld6RemoveEP7CEntity:near
extern sub_6b6740:near
public _ZN5CBike8TeleportE7CVectorh
public loc_6bcff0
public loc_6bd005
public loc_6bd01a
.text segment byte public use32 'CODE'
_ZN5CBike8TeleportE7CVectorh:
push esi
mov esi, ecx
push esi
call near ptr _ZN6CWorld6RemoveEP7CEntity
mov eax, dword ptr [esi + 014h]
add esp, 4
test eax, eax
je short loc_6bcff0
mov ecx, dword ptr [esp + 8]
mov dword ptr [eax + 030h], ecx
mov edx, dword ptr [esi + 014h]
mov eax, dword ptr [esp + 0Ch]
mov dword ptr [edx + 034h], eax
mov ecx, dword ptr [esi + 014h]
mov edx, dword ptr [esp + 010h]
mov dword ptr [ecx + 038h], edx
jmp short loc_6bd005
loc_6bcff0:
mov eax, dword ptr [esp + 8]
mov ecx, dword ptr [esp + 0Ch]
mov edx, dword ptr [esp + 010h]
mov dword ptr [esi + 4], eax
mov dword ptr [esi + 8], ecx
mov dword ptr [esi + 0Ch], edx
loc_6bd005:
mov al, byte ptr [esp + 014h]
test al, al
je short loc_6bd01a
push 0
push 0
push 0
mov ecx, esi
call near ptr _ZN10CPlaceable14SetOrientationEfff
loc_6bd01a:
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
mov ecx, esi
mov dword ptr [edx + 8], eax
call near ptr sub_6b6740
push esi
call near ptr _ZN6CWorld3AddEP7CEntity
add esp, 4
pop esi
ret 010h
db 090h,090h,090h,090h
.text ends
end
