.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _ZN7CObject14CanBeTargettedEv
.text segment byte public use32 'CODE'
_ZN7CObject14CanBeTargettedEv:
mov eax, dword ptr [ecx + 0140h]
shr eax, 9
and al, 1
ret
db 090h,090h,090h,090h
.text ends
end
