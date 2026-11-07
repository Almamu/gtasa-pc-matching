.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _max
public _ZN6CMaths3MinEff
public loc_404344
.text segment byte public use32 'CODE'
_max:
_ZN6CMaths3MinEff:
fld dword ptr [esp + 4]
fcomp dword ptr [esp + 8]
fnstsw ax
test ah, 5
jp short loc_404344
fld dword ptr [esp + 4]
ret
loc_404344:
fld dword ptr [esp + 8]
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
