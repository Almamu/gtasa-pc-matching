.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public sub_5a2e60
public loc_5a2e68
.text segment byte public use32 'CODE'
sub_5a2e60:
lea eax, [ecx + 8]
mov ecx, 3
loc_5a2e68:
fld dword ptr [esp + 4]
add eax, 010h
dec ecx
fmul dword ptr [eax - 018h]
fstp dword ptr [eax - 018h]
fld dword ptr [esp + 8]
fmul dword ptr [eax - 014h]
fstp dword ptr [eax - 014h]
fld dword ptr [esp + 0Ch]
fmul dword ptr [eax - 010h]
fstp dword ptr [eax - 010h]
jne short loc_5a2e68
ret 0Ch
db 090h
.text ends
end
