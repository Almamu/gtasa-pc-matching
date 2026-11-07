.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _ZN7CEntity11GetRwMatrixEv
public loc_46a2de
.text segment byte public use32 'CODE'
_ZN7CEntity11GetRwMatrixEv:
mov eax, dword ptr [ecx + 018h]
test eax, eax
je short loc_46a2de
mov eax, dword ptr [eax + 4]
add eax, 010h
ret
loc_46a2de:
xor eax, eax
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
