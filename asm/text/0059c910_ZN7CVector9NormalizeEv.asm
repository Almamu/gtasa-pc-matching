.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
extern fOne:byte
extern fZero:byte
public _ZN7CVector9NormaliseEv
public loc_59c944
.text segment byte public use32 'CODE'
_ZN7CVector9NormaliseEv:
fld dword ptr [ecx + 8]
fld dword ptr [ecx + 4]
fld dword ptr [ecx]
fld st(0)
fmul st(0), st(1)
fld st(2)
fmul st(0), st(3)
faddp st(1), st(0)
fld st(3)
fmul st(0), st(4)
faddp st(1), st(0)
fstp st(3)
fstp st(0)
fstp st(0)
fcom dword ptr ds:[fZero]
fnstsw ax
test ah, 041h
jp short loc_59c944
fstp st(0)
mov dword ptr [ecx], 03F800000h
ret
loc_59c944:
fsqrt
fdivr dword ptr ds:[fOne]
fld st(0)
fmul dword ptr [ecx]
fstp dword ptr [ecx]
fld st(0)
fmul dword ptr [ecx + 4]
fstp dword ptr [ecx + 4]
fmul dword ptr [ecx + 8]
fstp dword ptr [ecx + 8]
ret
db 090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
