.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _ZN8CPedType12IsFemaleTypeEi
public loc_43a6b1
.text segment byte public use32 'CODE'
_ZN8CPedType12IsFemaleTypeEi:
mov eax, dword ptr [esp + 4]
cmp eax, 016h
je short loc_43a6b1
cmp eax, 5
je short loc_43a6b1
xor eax, eax
ret
loc_43a6b1:
mov eax, 1
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
