.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _sub_6A0590
.text segment byte public use32 'CODE'
_sub_6A0590:
mov al, byte ptr [ecx + 0Ah]
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
