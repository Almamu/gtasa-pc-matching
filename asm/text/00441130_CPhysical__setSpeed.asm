.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _ZN9CPhysical12SetMoveSpeedEfff
.text segment byte public use32 'CODE'
_ZN9CPhysical12SetMoveSpeedEfff:
sub esp, 0Ch
mov eax, dword ptr [esp + 010h]
mov edx, dword ptr [esp + 014h]
mov dword ptr [esp], eax
mov eax, dword ptr [esp + 018h]
mov dword ptr [esp + 4], edx
mov edx, dword ptr [esp]
add ecx, 044h
mov dword ptr [esp + 8], eax
mov eax, dword ptr [esp + 4]
mov dword ptr [ecx], edx
mov edx, dword ptr [esp + 8]
mov dword ptr [ecx + 4], eax
mov dword ptr [ecx + 8], edx
add esp, 0Ch
ret 0Ch
db 0FFh,03Eh,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
