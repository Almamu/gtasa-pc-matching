.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _ZNK10CPlaceable8GetRightEv
public loc_41cc92
.text segment byte public use32 'CODE'
_ZNK10CPlaceable8GetRightEv:
mov edx, dword ptr [ecx + 014h]
test edx, edx
mov eax, dword ptr [esp + 4]
je short loc_41cc92
push esi
mov esi, dword ptr [edx]
mov ecx, eax
mov dword ptr [ecx], esi
mov esi, dword ptr [edx + 4]
mov dword ptr [ecx + 4], esi
mov edx, dword ptr [edx + 8]
mov dword ptr [ecx + 8], edx
pop esi
ret 4
loc_41cc92:
fld dword ptr [ecx + 010h]
fsin
fld dword ptr [ecx + 010h]
fcos
mov dword ptr [eax + 8], 0
fstp dword ptr [eax]
fstp dword ptr [eax + 4]
ret 4
db 090h,090h,090h,090h,090h
.text ends
end
