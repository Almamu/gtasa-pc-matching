.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _sub_5E9F10
.text segment byte public use32 'CODE'
_sub_5E9F10:
push ecx
mov al, byte ptr [esp + 3]
pop ecx
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
