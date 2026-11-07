.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _max_0
public _ZN6CMaths3MaxEff
public loc_420814
.text segment byte public use32 'CODE'
_max_0:
_ZN6CMaths3MaxEff:
fld dword ptr [esp + 4]
fcomp dword ptr [esp + 8]
fnstsw ax
test ah, 041h
jne short loc_420814
fld dword ptr [esp + 4]
ret
loc_420814:
fld dword ptr [esp + 8]
ret
db 090h,090h,090h,090h,090h,090h,090h
.text ends
end
