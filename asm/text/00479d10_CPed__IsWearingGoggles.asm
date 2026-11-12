.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public CPed__IsWearingGoggles
.text segment byte public use32 'CODE'
CPed__IsWearingGoggles:
mov edx, dword ptr [ecx + 04FCh]
xor eax, eax
test edx, edx
setne al
ret
db 090h,090h
.text ends
end
