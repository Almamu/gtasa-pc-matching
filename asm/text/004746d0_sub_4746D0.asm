.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _sub_4746D0
public loc_4746de
.text segment byte public use32 'CODE'
_sub_4746D0:
mov al, byte ptr [ecx + 02D0h]
ret
db 090h,090h,090h,090h,090h,090h,090h
loc_4746de:
db 090h,090h
.text ends
end
