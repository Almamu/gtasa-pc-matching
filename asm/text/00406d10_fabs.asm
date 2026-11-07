.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public __fabs
public _ZN6CMaths3AbsEf
.text segment byte public use32 'CODE'
__fabs:
_ZN6CMaths3AbsEf:
fld dword ptr [esp + 4]
fabs
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
