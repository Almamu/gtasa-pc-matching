.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern _floor:near
public _ZN6CMaths5FloorEf
.text segment byte public use32 'CODE'
_ZN6CMaths5FloorEf:
fld dword ptr [esp + 4]
sub esp, 8
fstp qword ptr [esp]
call near ptr _floor
add esp, 8
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
