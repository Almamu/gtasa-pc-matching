.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _ZN9CPhysical18GetHasCollidedWithEP7CEntity
public loc_54354f
public loc_543567
public loc_543573
public loc_543579
.text segment byte public use32 'CODE'
_ZN9CPhysical18GetHasCollidedWithEP7CEntity:
mov eax, dword ptr [ecx + 040h]
shr eax, 01Ch
test al, 1
jne short loc_54354f
xor al, al
ret 4
loc_54354f:
movzx edx, byte ptr [ecx + 0B9h]
push esi
xor eax, eax
test edx, edx
jle short loc_543573
mov esi, dword ptr [esp + 8]
add ecx, 0BCh
loc_543567:
cmp dword ptr [ecx], esi
je short loc_543579
inc eax
add ecx, 4
cmp eax, edx
jl short loc_543567
loc_543573:
xor al, al
pop esi
ret 4
loc_543579:
mov al, 1
pop esi
ret 4
db 090h
.text ends
end
