.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _fsin
public _ZN6CMaths3SinEf
.text segment byte public use32 'CODE'
_fsin:
_ZN6CMaths3SinEf:
fld dword ptr [esp + 4]
fsin
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
