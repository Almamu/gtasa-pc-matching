.686p
.xmm
option dotname
option casemap:none
assume cs:nothing, ds:nothing, es:nothing, ss:nothing, fs:nothing, gs:nothing
public _ZN4CPad18ResetAverageWeaponEv
public loc_5412a4
public loc_5412b7
public loc_5412cc
public loc_5412e1
public loc_5412f6
public loc_5412fa
public loc_54130c
.text segment byte public use32 'CODE'
_ZN4CPad18ResetAverageWeaponEv:
cmp word ptr [ecx + 010Eh], 0
jne short loc_5412a4
mov al, byte ptr [ecx + 011Bh]
test al, al
je short loc_5412b7
loc_5412a4:
xor eax, eax
mov dword ptr [ecx + 0124h], eax
mov dword ptr [ecx + 0128h], 1
ret
loc_5412b7:
movzx edx, word ptr [ecx + 010Ah]
xor eax, eax
cmp edx, 3
db 077h,035h ; ja 0x5412fa
db 0FFh,024h,095h ; jmp dword ptr [edx*4 + 0x54130c]
dd offset loc_54130c
loc_5412cc:
movsx eax, word ptr [ecx + 022h]
mov dword ptr [ecx + 0124h], eax
mov dword ptr [ecx + 0128h], 1
ret
loc_5412e1:
movsx eax, word ptr [ecx + 020h]
mov dword ptr [ecx + 0124h], eax
mov dword ptr [ecx + 0128h], 1
ret
loc_5412f6:
movsx eax, word ptr [ecx + 0Ch]
loc_5412fa:
mov dword ptr [ecx + 0124h], eax
mov dword ptr [ecx + 0128h], 1
ret
nop
loc_54130c:
dd offset loc_5412cc
dd offset loc_5412cc
dd offset loc_5412e1
dd offset loc_5412f6
nop
nop
nop
nop
.text ends
end
