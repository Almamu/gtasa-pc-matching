.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _ZN4CPad17DPadRightJustDownEv
public loc_4410f4
.text segment byte public use32 'CODE'
_ZN4CPad17DPadRightJustDownEv:
cmp word ptr [ecx + 016h], 0
je short loc_4410f4
cmp word ptr [ecx + 046h], 0
jne short loc_4410f4
mov eax, 1
ret
loc_4410f4:
xor eax, eax
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
