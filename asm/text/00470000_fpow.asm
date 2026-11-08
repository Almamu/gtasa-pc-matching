.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern __CIpow:near
public _fpow
public _ZN6CMaths3PowEff
.text segment byte public use32 'CODE'
_fpow:
_ZN6CMaths3PowEff:
fld dword ptr [esp + 4]
fld dword ptr [esp + 8]
call near ptr __CIpow
ret
db 090h,090h
.text ends
end
