.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _ZN15CTaskSimpleDuck16DeleteDuckAnimCBEP21CAnimBlendAssociationPv
public loc_69257c
public loc_69258e
public loc_692591
public loc_692599
public nullsub_102
public loc_6925a0
public loc_6925b0
.text segment byte public use32 'CODE'
_ZN15CTaskSimpleDuck16DeleteDuckAnimCBEP21CAnimBlendAssociationPv:
mov eax, dword ptr [esp + 8]
xor edx, edx
cmp eax, edx
db 074h,043h ; je 0x69259d
mov ecx, dword ptr [esp + 4]
cmp ecx, edx
db 074h,03Bh ; je 0x69259d
movsx ecx, word ptr [ecx + 02Ch]
add ecx, -037h
cmp ecx, 056h
db 077h,02Fh ; ja 0x69259d
db 0Fh,0B6h,089h ; movzx ecx, byte ptr [ecx + 0x6925b0]
dd offset loc_6925b0
db 0FFh,024h,08Dh ; jmp dword ptr [ecx*4 + 0x6925a0]
dd offset loc_6925a0
loc_69257c:
cmp dword ptr [eax + 014h], edx
mov dword ptr [eax + 010h], edx
je short loc_692599
cmp byte ptr [eax + 019h], dl
db 075h,014h ; jne 0x69259d
mov byte ptr [eax + 018h], 1
ret
loc_69258e:
mov dword ptr [eax + 01Ch], edx
loc_692591:
cmp byte ptr [eax + 019h], dl
mov dword ptr [eax + 014h], edx
db 074h,04h ; je 0x69259d
loc_692599:
mov byte ptr [eax + 018h], 1
nullsub_102:
ret
mov edi, edi
loc_6925a0:
dd offset loc_69257c
dd offset loc_692591
dd offset loc_69258e
dd offset nullsub_102
loc_6925b0:
db 00h,01h,02h,01h,02h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h
db 03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h
db 03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h
db 03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h
db 03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h,03h
db 03h,03h,03h,03h,03h,03h,00h,090h,090h,090h,090h,090h,090h,090h,090h,090h
.text ends
end
