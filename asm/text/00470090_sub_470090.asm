.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _sub_470090
.text segment byte public use32 'CODE'
_sub_470090:
mov al, byte ptr [ecx + 0D1h]
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
