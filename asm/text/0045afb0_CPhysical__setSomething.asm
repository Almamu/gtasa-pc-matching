.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public CPhysical__setSomething
public _ZN9CPhysical12SetTurnSpeedEfff
.text segment byte public use32 'CODE'
CPhysical__setSomething:
_ZN9CPhysical12SetTurnSpeedEfff:
sub esp, 0Ch
mov eax, dword ptr [esp + 010h]
mov edx, dword ptr [esp + 014h]
mov dword ptr [esp], eax
mov eax, dword ptr [esp + 018h]
mov dword ptr [esp + 4], edx
mov edx, dword ptr [esp]
add ecx, 050h
mov dword ptr [esp + 8], eax
mov eax, dword ptr [esp + 4]
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 8]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
add esp, 0Ch
ret 0Ch
mov cl, 06Bh
nop
nop
nop
nop
nop
nop
nop
nop
.text ends
end
