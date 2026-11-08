.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _ZN7CObject15IsObjectDamagedEv
public loc_46a2ff
.text segment byte public use32 'CODE'
_ZN7CObject15IsObjectDamagedEv:
mov eax, dword ptr [ecx + 01Ch]
test ah, 2
jne short loc_46a2ff
test al, al
jns short loc_46a2ff
xor al, al
ret
loc_46a2ff:
mov al, 1
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
